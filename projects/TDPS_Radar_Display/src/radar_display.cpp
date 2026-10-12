#include "radar_display.h"

#include <stdio.h>
#include <string.h>

#include "config.h"
#include "driver/uart.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "hlk_2450_parser.h"
#include "line_input.h"
#include "ssd1309.h"
#include "stm32_encoder.h"

static HLK2450Parser parser;
static SSD1309Display oled(OLED_SCL_PIN, OLED_SDA_PIN, OLED_I2C_DELAY_US);
static HLK2450Data latestData = {0, 0, 0, 0};

static uint32_t lastDisplayMs = 0;

static DisplayMode currentMode = DISPLAY_LINE;
static DisplayMode lastMode = DISPLAY_RADAR;

// Radar collection state machine:
//   1. DISPLAY_ONLY: first 5s after switching to radar — display only, no decision
//   2. SETTLING:     2s settling
//   3. SAMPLING:     5s sample accumulation
//   4. DECIDED:      make decision from average, then loop back to SETTLING
enum RadarCollectionState {
    RADAR_COLLECTION_IDLE = 0,
    RADAR_COLLECTION_DISPLAY_ONLY,
    RADAR_COLLECTION_SETTLING,
    RADAR_COLLECTION_SAMPLING,
    RADAR_COLLECTION_DECIDED,
};
static RadarCollectionState radarCollectionState = RADAR_COLLECTION_IDLE;
static int64_t radarStateEnteredMs = 0;
static int32_t radarAngleSum = 0;
static int radarSampleCount = 0;

#ifndef RADAR_DECISION_ANGLE_CDEG
#define RADAR_DECISION_ANGLE_CDEG 500
#endif

#ifndef RADAR_DECISION_MIN_CM
#define RADAR_DECISION_MIN_CM 5U
#endif

#ifndef RADAR_DECISION_MAX_CM
#define RADAR_DECISION_MAX_CM 200U
#endif

static uint32_t millis32()
{
    return static_cast<uint32_t>(esp_timer_get_time() / 1000);
}

static int64_t millis64()
{
    return esp_timer_get_time() / 1000;
}

// ------------------------------------------------------------
// HLK-LD2450 UART
// ------------------------------------------------------------

static void init_radar_uart()
{
    const uart_config_t uart_config = {
        .baud_rate = RADAR_BAUD,
        .data_bits = UART_DATA_8_BITS,
        .parity = UART_PARITY_DISABLE,
        .stop_bits = UART_STOP_BITS_1,
        .flow_ctrl = UART_HW_FLOWCTRL_DISABLE,
        .rx_flow_ctrl_thresh = 0,
        .source_clk = UART_SCLK_DEFAULT,
        .flags = 0
    };

    ESP_ERROR_CHECK(uart_driver_install(RADAR_UART_NUM,
                                        RADAR_UART_RX_BUFFER_SIZE,
                                        0,
                                        0,
                                        nullptr,
                                        0));

    ESP_ERROR_CHECK(uart_param_config(RADAR_UART_NUM, &uart_config));

    ESP_ERROR_CHECK(uart_set_pin(RADAR_UART_NUM,
                                 RADAR_UART_TX_PIN,
                                 RADAR_UART_RX_PIN,
                                 UART_PIN_NO_CHANGE,
                                 UART_PIN_NO_CHANGE));

    uart_flush_input(RADAR_UART_NUM);
}

static void radar_send_direction_to_stm32(const char *direction)
{
    uart_write_bytes(STM32_ENCODER_UART_NUM, direction, strlen(direction));
    uart_wait_tx_done(STM32_ENCODER_UART_NUM, pdMS_TO_TICKS(10));
}

static void radar_signal_turn_right()
{
    radar_send_direction_to_stm32("right");
}

static void radar_signal_turn_left()
{
    radar_send_direction_to_stm32("left");
}

// ------------------------------------------------------------
// Radar avoidance decision — 2s settling, 5s sampling, average
// ------------------------------------------------------------

static bool radar_sample_usable(const HLK2450Data &d)
{
    if (!d.valid) {
        return false;
    }

    if (d.distance_cm < RADAR_DECISION_MIN_CM ||
        d.distance_cm > RADAR_DECISION_MAX_CM) {
        return false;
    }

    return true;
}

// Accumulate radar samples during the 5s sampling window.
static void radar_accumulate_sample(const HLK2450Data &d)
{
    if (radarCollectionState != RADAR_COLLECTION_SAMPLING) {
        return;
    }

    if (!radar_sample_usable(d)) {
        return;
    }

    radarAngleSum += d.angle_cdeg;
    radarSampleCount++;
}

// Time-driven state machine: called every radar_task() iteration (~10ms).
static void radar_collection_tick()
{
    int64_t nowMs = millis64();

    // Left radar mode → reset immediately
    if (currentMode != DISPLAY_RADAR) {
        if (radarCollectionState != RADAR_COLLECTION_IDLE) {
            radarCollectionState = RADAR_COLLECTION_IDLE;
        }
        return;
    }

    switch (radarCollectionState) {

    case RADAR_COLLECTION_IDLE:
        // GPIO14 just went high — begin 5s display-only period (no decision)
        radarCollectionState = RADAR_COLLECTION_DISPLAY_ONLY;
        radarStateEnteredMs = nowMs;
        radarAngleSum = 0;
        radarSampleCount = 0;
        break;

    case RADAR_COLLECTION_DISPLAY_ONLY:
        if (nowMs - radarStateEnteredMs >= RADAR_DISPLAY_ONLY_MS) {
            // Display-only period elapsed — now start actual sampling cycle
            radarCollectionState = RADAR_COLLECTION_SETTLING;
            radarStateEnteredMs = nowMs;
            radarAngleSum = 0;
            radarSampleCount = 0;
        }
        break;

    case RADAR_COLLECTION_SETTLING:
        if (nowMs - radarStateEnteredMs >= RADAR_SETTLE_MS) {
            radarCollectionState = RADAR_COLLECTION_SAMPLING;
            radarStateEnteredMs = nowMs;
            radarAngleSum = 0;
            radarSampleCount = 0;
        }
        break;

    case RADAR_COLLECTION_SAMPLING:
        if (nowMs - radarStateEnteredMs >= RADAR_SAMPLE_MS) {
            // Sampling window closed — make decision from average
            if (radarSampleCount > 0) {
                int32_t avgAngle = radarAngleSum / radarSampleCount;

                /*
                   Convention:
                   angle_cdeg > 0  => obstacle is on the RIGHT side of radar view
                                      so the car should turn LEFT.
                   angle_cdeg < 0  => obstacle is on the LEFT side of radar view
                                      so the car should turn RIGHT.
                   If your physical radar mounting is reversed, swap the two calls below.
                */
                if (avgAngle > static_cast<int32_t>(RADAR_DECISION_ANGLE_CDEG)) {
                    radar_signal_turn_left();
                } else if (avgAngle < -static_cast<int32_t>(RADAR_DECISION_ANGLE_CDEG)) {
                    radar_signal_turn_right();
                }
            }

            radarCollectionState = RADAR_COLLECTION_DECIDED;
            radarStateEnteredMs = nowMs;
        }
        break;

    case RADAR_COLLECTION_DECIDED:
        // Immediately restart settling for next cycle.
        // While GPIO14 stays high, this loops: SETTLING→SAMPLING→DECIDED→SETTLING→...
        radarCollectionState = RADAR_COLLECTION_SETTLING;
        radarStateEnteredMs = nowMs;
        radarAngleSum = 0;
        radarSampleCount = 0;
        break;
    }
}

// ------------------------------------------------------------
// Public API
// ------------------------------------------------------------

void radar_display_init()
{
    init_radar_uart();
    parser.reset();

    oled.safeOff();
    oled.initKeepOff();
    oled.displayOn();
    oled.setContrast(SSD1309_CONTRAST);
    oled.clear(0);
    oled.buildRadarBackground();
}

void radar_task(void *arg)
{
    (void)arg;

    uint8_t rxBuf[RADAR_UART_READ_CHUNK];

    while (true) {
        const int len = uart_read_bytes(RADAR_UART_NUM,
                                        rxBuf,
                                        sizeof(rxBuf),
                                        pdMS_TO_TICKS(10));

        if (len > 0) {
            for (int i = 0; i < len; ++i) {
                HLK2450Data parsed = {};

                if (parser.feed(rxBuf[i], parsed)) {
                    latestData = parsed;

                    radar_accumulate_sample(parsed);
                }
            }
        }

        radar_collection_tick();

        vTaskDelay(pdMS_TO_TICKS(1));
    }
}

void display_task(void *arg)
{
    (void)arg;

    while (true) {
        const uint32_t now = millis32();

        if ((now - lastDisplayMs) < OLED_UPDATE_MIN_INTERVAL_MS) {
            vTaskDelay(pdMS_TO_TICKS(10));
            continue;
        }

        lastDisplayMs = now;

        char bits[9] = {};
        line_input_read_bits(bits);

        if (currentMode != lastMode) {
            oled.clear(0);

            if (currentMode == DISPLAY_RADAR) {
                oled.buildRadarBackground();

                for (uint8_t page = 1; page < SSD1309Display::pageCount(); ++page) {
                    oled.flushBackgroundPage(page);
                    vTaskDelay(pdMS_TO_TICKS(5));
                }
            }

            lastMode = currentMode;
        }

        if (currentMode == DISPLAY_RADAR) {
            // Copy and apply hold-over: if no fresh frame within TARGET_HOLD_MS, clear valid
            HLK2450Data disp = latestData;
            int64_t now_ms = esp_timer_get_time() / 1000;
            if (disp.valid && ((uint32_t)now_ms - disp.tick_ms) > TARGET_HOLD_MS) {
                disp.valid = 0;
            }

            oled.radarUpdate(disp.distance_cm,
                             disp.angle_cdeg,
                             disp.valid,
                             bits);
        } else {
            // Show encoder value top-right; string updated at 1 Hz, display every cycle
            static char encStr[20] = "";
            static uint32_t lastEncDisplayMs = 0;
            if (now - lastEncDisplayMs >= 1000) {
                lastEncDisplayMs = now;
                float encR = stm32_encoder_get_enc_r();
                snprintf(encStr, sizeof(encStr), "encR=%.1f", encR);
            }
            oled.showLineBits(bits);
            oled.showTopRight(encStr);
        }
    }
}

void display_set_mode(DisplayMode mode)
{
    currentMode = mode;
}

DisplayMode display_get_mode()
{
    return currentMode;
}

HLK2450Data radar_get_latest()
{
    return latestData;
}