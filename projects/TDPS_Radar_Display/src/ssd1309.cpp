#include "ssd1309.h"

#include <stdio.h>
#include <string.h>
#include "driver/gpio.h"
#include "esp_rom_sys.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

SSD1309Display::SSD1309Display(uint8_t sclPin, uint8_t sdaPin, uint8_t delayUs)
    : sclPin_(sclPin),
      sdaPin_(sdaPin),
      delayUs_(delayUs),
      radarReady_(false),
      lastPointValid_(false),
      lastPointPage_(0)
{
    memset(bg_, 0, sizeof(bg_));
    memset(pageBuf_, 0, sizeof(pageBuf_));
}

void SSD1309Display::delayI2C()
{
    if (delayUs_ > 0) {
        esp_rom_delay_us(delayUs_);
    }
}

void SSD1309Display::gpioInit()
{
    gpio_config_t io_conf = {};
    io_conf.intr_type = GPIO_INTR_DISABLE;
    io_conf.mode = GPIO_MODE_INPUT_OUTPUT_OD;
    io_conf.pin_bit_mask = (1ULL << sclPin_) | (1ULL << sdaPin_);
    io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
    gpio_config(&io_conf);

    gpio_set_level(static_cast<gpio_num_t>(sclPin_), 1);
    gpio_set_level(static_cast<gpio_num_t>(sdaPin_), 1);
}

void SSD1309Display::sclHigh()
{
    gpio_set_level(static_cast<gpio_num_t>(sclPin_), 1);
    delayI2C();
}

void SSD1309Display::sclLow()
{
    gpio_set_level(static_cast<gpio_num_t>(sclPin_), 0);
    delayI2C();
}

void SSD1309Display::sdaHigh()
{
    gpio_set_level(static_cast<gpio_num_t>(sdaPin_), 1);
    delayI2C();
}

void SSD1309Display::sdaLow()
{
    gpio_set_level(static_cast<gpio_num_t>(sdaPin_), 0);
    delayI2C();
}

void SSD1309Display::i2cStart()
{
    sdaHigh();
    sclHigh();
    sdaLow();
    sclLow();

    i2cWriteByte(I2C_ADDR_BYTE);
    i2cAckClock();
}

void SSD1309Display::i2cStop()
{
    sdaLow();
    sclHigh();
    sdaHigh();
}

void SSD1309Display::i2cWriteByte(uint8_t data)
{
    for (uint8_t i = 0; i < 8; ++i) {
        if ((data & 0x80U) != 0U) {
            sdaHigh();
        } else {
            sdaLow();
        }

        sclHigh();
        sclLow();

        data <<= 1;
    }
}

void SSD1309Display::i2cAckClock()
{
    sdaHigh();
    sclHigh();
    sclLow();
}

void SSD1309Display::writeCommand(uint8_t cmd)
{
    i2cStart();

    i2cWriteByte(CTRL_CMD);
    i2cAckClock();

    i2cWriteByte(cmd);
    i2cAckClock();

    i2cStop();
}

void SSD1309Display::writeDataBurst(const uint8_t *data, uint16_t len)
{
    if ((data == nullptr) || (len == 0)) {
        return;
    }

    i2cStart();

    i2cWriteByte(CTRL_DATA);
    i2cAckClock();

    for (uint16_t i = 0; i < len; ++i) {
        i2cWriteByte(data[i]);
        i2cAckClock();
    }

    i2cStop();
}

void SSD1309Display::setPageCol(uint8_t page, uint8_t column)
{
    writeCommand(static_cast<uint8_t>(0xB0U | (page & 0x07U)));
    writeCommand(static_cast<uint8_t>(0x00U | (column & 0x0FU)));
    writeCommand(static_cast<uint8_t>(0x10U | ((column >> 4U) & 0x0FU)));
}

void SSD1309Display::writePageBuffer(uint8_t page, const uint8_t *pageData)
{
    if ((page >= PAGE_COUNT) || (pageData == nullptr)) {
        return;
    }

    setPageCol(page, 0U);
    writeDataBurst(pageData, WIDTH);
}

void SSD1309Display::safeOff()
{
    gpioInit();
    vTaskDelay(pdMS_TO_TICKS(5));

    writeCommand(0xFD);
    writeCommand(0x12);

    writeCommand(0xAE);
    setContrast(0x00);

    vTaskDelay(pdMS_TO_TICKS(5));
}

void SSD1309Display::initKeepOff()
{
    gpioInit();
    vTaskDelay(pdMS_TO_TICKS(5));

    writeCommand(0xFD);
    writeCommand(0x12);

    writeCommand(0xAE);

    writeCommand(0x20);
    writeCommand(0x02);

    writeCommand(0x40);

    setContrast(0x00);

    writeCommand(0xA1);
    writeCommand(0xC8);

    writeCommand(0xA4);
    writeCommand(0xA6);

    writeCommand(0xA8);
    writeCommand(0x3F);

    writeCommand(0xD3);
    writeCommand(0x00);

    writeCommand(0xD5);
    writeCommand(0x80);

    writeCommand(0xD9);
    writeCommand(0x1F);

    writeCommand(0xDA);
    writeCommand(0x12);

    writeCommand(0xDB);
    writeCommand(0x40);

    writeCommand(0xAE);

    vTaskDelay(pdMS_TO_TICKS(5));
}

void SSD1309Display::displayOn()
{
    writeCommand(0xAF);
}

void SSD1309Display::setContrast(uint8_t contrast)
{
    writeCommand(0x81);
    writeCommand(contrast);
}

bool SSD1309Display::begin(bool clearDisplay)
{
    safeOff();
    initKeepOff();
    displayOn();

    if (clearDisplay) {
        clear(0);
    }

    return true;
}

// 在 ssd1309.cpp 中
void SSD1309Display::updatePage0Text(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid, const char* gpio_bits) {
    (void)gpio_bits;
    char str[32];
    if (valid) {
        int angle_deg = angle_cdeg / 100;
        snprintf(str, sizeof(str), "D:%3dcm A:%+4d",
                 (int)distance_cm, angle_deg);
    } else {
        snprintf(str, sizeof(str), "D:---cm A:----");
    }

    memset(pageBuf_, 0, WIDTH);
    buildBackgroundPage(0, pageBuf_);
    drawText6x8(pageBuf_, 2, str);
    writePageBuffer(0, pageBuf_);
}


void SSD1309Display::showTopRight(const char* text)
{
    memset(pageBuf_, 0, WIDTH);
    if (text != nullptr) {
        uint8_t textW = static_cast<uint8_t>(strlen(text) * 6);
        uint8_t x = (textW < WIDTH) ? static_cast<uint8_t>(WIDTH - textW) : 0;
        drawText6x8(pageBuf_, x, text);
    }
    writePageBuffer(0, pageBuf_);
}

void SSD1309Display::displayStatus(const char* text)
{
    memset(pageBuf_, 0, WIDTH);
    if (text != nullptr) {
        drawText6x8(pageBuf_, 2, text);
    }
    writePageBuffer(0, pageBuf_);
}

void SSD1309Display::showLineBits(const char* gpio_bits)
{
    // Line-display mode: show only the 8 tracking digits, large and across the screen.
    // Each digit uses a 16 px cell, so 8 digits fill the 128 px OLED width.
    const int16_t digitY = 16;
    const int16_t digitW = 12;
    const int16_t digitH = 32;
    const int16_t thick = 3;

    for (uint8_t page = 0; page < PAGE_COUNT; ++page) {
        memset(pageBuf_, 0, WIDTH);

        if (gpio_bits != nullptr) {
            for (uint8_t i = 0; i < 8; ++i) {
                const char c = gpio_bits[i];
                const int16_t x = static_cast<int16_t>(i * 16 + 2);
                const int16_t y = digitY;

                auto fillRect = [&](int16_t rx, int16_t ry, int16_t rw, int16_t rh) {
                    for (int16_t yy = ry; yy < static_cast<int16_t>(ry + rh); ++yy) {
                        for (int16_t xx = rx; xx < static_cast<int16_t>(rx + rw); ++xx) {
                            setPixelOnPage(pageBuf_, page, xx, yy);
                        }
                    }
                };

                auto segA = [&]() { fillRect(static_cast<int16_t>(x + thick), y, static_cast<int16_t>(digitW - 2 * thick), thick); };
                auto segB = [&]() { fillRect(static_cast<int16_t>(x + digitW - thick), static_cast<int16_t>(y + thick), thick, static_cast<int16_t>(digitH / 2 - thick)); };
                auto segC = [&]() { fillRect(static_cast<int16_t>(x + digitW - thick), static_cast<int16_t>(y + digitH / 2), thick, static_cast<int16_t>(digitH / 2 - thick)); };
                auto segD = [&]() { fillRect(static_cast<int16_t>(x + thick), static_cast<int16_t>(y + digitH - thick), static_cast<int16_t>(digitW - 2 * thick), thick); };
                auto segE = [&]() { fillRect(x, static_cast<int16_t>(y + digitH / 2), thick, static_cast<int16_t>(digitH / 2 - thick)); };
                auto segF = [&]() { fillRect(x, static_cast<int16_t>(y + thick), thick, static_cast<int16_t>(digitH / 2 - thick)); };

                if (c == '0') {
                    segA(); segB(); segC(); segD(); segE(); segF();
                } else if (c == '1') {
                    segB(); segC();
                }
            }
        }

        writePageBuffer(page, pageBuf_);
    }
}

void SSD1309Display::clear(uint8_t color)
{
    memset(pageBuf_, color ? 0xFF : 0x00, sizeof(pageBuf_));

    for (uint8_t page = 0; page < PAGE_COUNT; ++page) {
        writePageBuffer(page, pageBuf_);
    }
}

void SSD1309Display::buildRadarBackground()
{
    for (uint8_t page = 0; page < PAGE_COUNT; ++page) {
        buildBackgroundPage(page, &bg_[page * WIDTH]);
    }

    radarReady_ = true;
    lastPointValid_ = false;
    lastPointPage_ = 0;
}

void SSD1309Display::flushBackgroundPage(uint8_t page)
{
    if ((page == 0U) || (page >= PAGE_COUNT)) {
        return;
    }

    writePageBuffer(page, &bg_[page * WIDTH]);
}

void SSD1309Display::radarInit()
{
    buildRadarBackground();
}

void SSD1309Display::radarUpdate(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid, const char* gpio_bits) {
    // 1. 调用你之前的雷达点位更新逻辑（如果有的话）
    updateTargetDotOverlay(distance_cm, angle_cdeg, valid);

    // 2. 更新顶部的文字（包含 GPIO 状态）
    updatePage0Text(distance_cm, angle_cdeg, valid, gpio_bits);
}

void SSD1309Display::setPixel(uint8_t *buf, int16_t x, int16_t y, uint8_t color)
{
    if (buf == nullptr) {
        return;
    }

    if ((x < 0) || (x >= WIDTH) || (y < 0) || (y >= HEIGHT)) {
        return;
    }

    const uint16_t index = static_cast<uint16_t>((y / 8) * WIDTH + x);
    const uint8_t mask = static_cast<uint8_t>(1U << (y & 0x07));

    if (color) {
        buf[index] |= mask;
    } else {
        buf[index] &= static_cast<uint8_t>(~mask);
    }
}

uint8_t SSD1309Display::getPixel(const uint8_t *buf, int16_t x, int16_t y) const
{
    if (buf == nullptr) {
        return 0;
    }

    if ((x < 0) || (x >= WIDTH) || (y < 0) || (y >= HEIGHT)) {
        return 0;
    }

    const uint16_t index = static_cast<uint16_t>((y / 8) * WIDTH + x);
    const uint8_t mask = static_cast<uint8_t>(1U << (y & 0x07));

    return ((buf[index] & mask) != 0U) ? 1U : 0U;
}

void SSD1309Display::setPixelOnPage(uint8_t *pageBuf, uint8_t page, int16_t x, int16_t y)
{
    if (pageBuf == nullptr) {
        return;
    }

    if ((x < 0) || (x >= WIDTH) || (y < 0) || (y >= HEIGHT)) {
        return;
    }

    if (static_cast<uint8_t>(y / 8) != page) {
        return;
    }

    pageBuf[x] |= static_cast<uint8_t>(1U << (y & 0x07));
}

void SSD1309Display::drawHLineOnPage(uint8_t *pageBuf, uint8_t page, int16_t x0, int16_t x1, int16_t y)
{
    if (x0 > x1) {
        const int16_t tmp = x0;
        x0 = x1;
        x1 = tmp;
    }

    if (x0 < 0) {
        x0 = 0;
    }

    if (x1 >= WIDTH) {
        x1 = WIDTH - 1;
    }

    for (int16_t x = x0; x <= x1; ++x) {
        setPixelOnPage(pageBuf, page, x, y);
    }
}

void SSD1309Display::drawVLineOnPage(uint8_t *pageBuf, uint8_t page, int16_t x, int16_t y0, int16_t y1)
{
    if (y0 > y1) {
        const int16_t tmp = y0;
        y0 = y1;
        y1 = tmp;
    }

    for (int16_t y = y0; y <= y1; ++y) {
        setPixelOnPage(pageBuf, page, x, y);
    }
}

const uint8_t *SSD1309Display::font5x7(char c) const
{
    static const uint8_t blank[5] = {0x00, 0x00, 0x00, 0x00, 0x00};
    static const uint8_t c0[5] = {0x3E, 0x51, 0x49, 0x45, 0x3E};
    static const uint8_t c1[5] = {0x00, 0x42, 0x7F, 0x40, 0x00};
    static const uint8_t c2[5] = {0x42, 0x61, 0x51, 0x49, 0x46};
    static const uint8_t c3[5] = {0x21, 0x41, 0x45, 0x4B, 0x31};
    static const uint8_t c4[5] = {0x18, 0x14, 0x12, 0x7F, 0x10};
    static const uint8_t c5[5] = {0x27, 0x45, 0x45, 0x45, 0x39};
    static const uint8_t c6[5] = {0x3C, 0x4A, 0x49, 0x49, 0x30};
    static const uint8_t c7[5] = {0x01, 0x71, 0x09, 0x05, 0x03};
    static const uint8_t c8[5] = {0x36, 0x49, 0x49, 0x49, 0x36};
    static const uint8_t c9[5] = {0x06, 0x49, 0x49, 0x29, 0x1E};
    static const uint8_t d[5]  = {0x7F, 0x41, 0x41, 0x22, 0x1C};
    static const uint8_t v[5]  = {0x1F, 0x20, 0x40, 0x20, 0x1F};
    static const uint8_t cc[5] = {0x38, 0x44, 0x44, 0x44, 0x20};
    static const uint8_t m[5]  = {0x7C, 0x04, 0x18, 0x04, 0x78};
    static const uint8_t colon[5] = {0x00, 0x36, 0x36, 0x00, 0x00};
    static const uint8_t dash[5]  = {0x08, 0x08, 0x08, 0x08, 0x08};

    switch (c) {
        case '0': return c0;
        case '1': return c1;
        case '2': return c2;
        case '3': return c3;
        case '4': return c4;
        case '5': return c5;
        case '6': return c6;
        case '7': return c7;
        case '8': return c8;
        case '9': return c9;
        case 'D': return d;
        case 'V': return v;
        case 'c': return cc;
        case 'm': return m;
        case ':': return colon;
        case '-': return dash;
        case ' ':
        default:  return blank;
    }
}

void SSD1309Display::drawChar6x8(uint8_t *pageBuf, uint8_t x, char c)
{
    if (pageBuf == nullptr) {
        return;
    }

    const uint8_t *glyph = font5x7(c);

    for (uint8_t i = 0; i < 5; ++i) {
        if (static_cast<uint16_t>(x + i) < WIDTH) {
            pageBuf[x + i] = glyph[i];
        }
    }

    if (static_cast<uint16_t>(x + 5) < WIDTH) {
        pageBuf[x + 5] = 0x00;
    }
}

void SSD1309Display::drawText6x8(uint8_t *pageBuf, uint8_t x, const char *s)
{
    if ((pageBuf == nullptr) || (s == nullptr)) {
        return;
    }

    while ((*s != '\0') && (x < WIDTH)) {
        drawChar6x8(pageBuf, x, *s);
        x = static_cast<uint8_t>(x + 6U);
        ++s;
    }
}

void SSD1309Display::buildBackgroundPage(uint8_t page, uint8_t *pageBuf)
{
    if (pageBuf == nullptr) {
        return;
    }

    memset(pageBuf, 0x00, WIDTH);

    if (page == 0U) {
        return;
    }

    drawHLineOnPage(pageBuf, page, 0, 127, RADAR_SEPARATOR_Y);

    for (int16_t angle = -RADAR_MAX_ANGLE_CDEG; angle <= RADAR_MAX_ANGLE_CDEG; angle = static_cast<int16_t>(angle + 150)) {
        const int32_t abs_angle = (angle < 0) ? -angle : angle;

        int16_t r = RADAR_MIN_R_PX;
        int16_t x = static_cast<int16_t>(RADAR_ORIGIN_X + (angle * r) / RADAR_MAX_ANGLE_CDEG);
        int16_t curve = static_cast<int16_t>((abs_angle * abs_angle * r) /
                                             (RADAR_MAX_ANGLE_CDEG * RADAR_MAX_ANGLE_CDEG * 3));
        int16_t y = static_cast<int16_t>(RADAR_ORIGIN_Y - r + curve);
        setPixelOnPage(pageBuf, page, x, y);

        r = RADAR_MID_R_PX;
        x = static_cast<int16_t>(RADAR_ORIGIN_X + (angle * r) / RADAR_MAX_ANGLE_CDEG);
        curve = static_cast<int16_t>((abs_angle * abs_angle * r) /
                                     (RADAR_MAX_ANGLE_CDEG * RADAR_MAX_ANGLE_CDEG * 3));
        y = static_cast<int16_t>(RADAR_ORIGIN_Y - r + curve);
        setPixelOnPage(pageBuf, page, x, y);

        r = RADAR_MAX_R_PX;
        x = static_cast<int16_t>(RADAR_ORIGIN_X + (angle * r) / RADAR_MAX_ANGLE_CDEG);
        curve = static_cast<int16_t>((abs_angle * abs_angle * r) /
                                     (RADAR_MAX_ANGLE_CDEG * RADAR_MAX_ANGLE_CDEG * 3));
        y = static_cast<int16_t>(RADAR_ORIGIN_Y - r + curve);
        setPixelOnPage(pageBuf, page, x, y);
    }

    for (int16_t r = 6; r <= RADAR_MAX_R_PX; ++r) {
        int16_t x = static_cast<int16_t>(RADAR_ORIGIN_X - r);
        int16_t y = static_cast<int16_t>(RADAR_ORIGIN_Y - r + (r / 3));
        setPixelOnPage(pageBuf, page, x, y);

        x = static_cast<int16_t>(RADAR_ORIGIN_X + r);
        y = static_cast<int16_t>(RADAR_ORIGIN_Y - r + (r / 3));
        setPixelOnPage(pageBuf, page, x, y);
    }

    drawVLineOnPage(pageBuf,
                    page,
                    RADAR_ORIGIN_X,
                    static_cast<int16_t>(RADAR_ORIGIN_Y - RADAR_MAX_R_PX),
                    RADAR_ORIGIN_Y);

    drawHLineOnPage(pageBuf,
                    page,
                    static_cast<int16_t>(RADAR_ORIGIN_X - 7),
                    static_cast<int16_t>(RADAR_ORIGIN_X + 7),
                    41);

    drawHLineOnPage(pageBuf,
                    page,
                    static_cast<int16_t>(RADAR_ORIGIN_X - 5),
                    static_cast<int16_t>(RADAR_ORIGIN_X + 5),
                    RADAR_ORIGIN_Y);

    drawVLineOnPage(pageBuf,
                    page,
                    RADAR_ORIGIN_X,
                    static_cast<int16_t>(RADAR_ORIGIN_Y - 4),
                    RADAR_ORIGIN_Y);

    setPixelOnPage(pageBuf, page, 39, 31);
    setPixelOnPage(pageBuf, page, 40, 31);
    setPixelOnPage(pageBuf, page, 88, 31);
    setPixelOnPage(pageBuf, page, 89, 31);
    setPixelOnPage(pageBuf, page, 50, 48);
    setPixelOnPage(pageBuf, page, 78, 48);
}

bool SSD1309Display::mapTargetToDot(uint16_t distance_cm,
                                    int16_t angle_cdeg,
                                    uint8_t valid,
                                    uint8_t *page,
                                    uint8_t *x,
                                    uint8_t *bit) const
{
    if ((page == nullptr) || (x == nullptr) || (bit == nullptr)) {
        return false;
    }

    if (!valid) {
        return false;
    }

    int32_t dist = distance_cm;
    if (dist > RADAR_MAX_DIST_CM) {
        dist = RADAR_MAX_DIST_CM;
    }

    int32_t angle = angle_cdeg;
    if (angle < -RADAR_MAX_ANGLE_CDEG) {
        angle = -RADAR_MAX_ANGLE_CDEG;
    }
    if (angle > RADAR_MAX_ANGLE_CDEG) {
        angle = RADAR_MAX_ANGLE_CDEG;
    }

    const int32_t abs_angle = (angle < 0) ? -angle : angle;
    const int32_t r = (dist * RADAR_MAX_R_PX) / RADAR_MAX_DIST_CM;

    int32_t px = RADAR_ORIGIN_X + (angle * r) / RADAR_MAX_ANGLE_CDEG;
    const int32_t curve = (abs_angle * abs_angle * r) /
                          (RADAR_MAX_ANGLE_CDEG * RADAR_MAX_ANGLE_CDEG * 4);
    int32_t py = RADAR_ORIGIN_Y - r + curve;

    if (px < 2) {
        px = 2;
    }
    if (px > 125) {
        px = 125;
    }
    if (py < 14) {
        py = 14;
    }
    if (py > 62) {
        py = 62;
    }

    uint8_t dot_page = static_cast<uint8_t>(py / 8);
    uint8_t dot_bit = static_cast<uint8_t>(py % 8);

    if (dot_page == 0U) {
        dot_page = 1U;
        dot_bit = 2U;
    }
    if (dot_bit == 0U) {
        dot_bit = 1U;
    }
    if (dot_bit >= 7U) {
        dot_bit = 6U;
    }

    *page = dot_page;
    *x = static_cast<uint8_t>(px);
    *bit = dot_bit;

    return true;
}

void SSD1309Display::drawDotOnPageBuffer(uint8_t *pageBuf, uint8_t x, uint8_t bit)
{
    if (pageBuf == nullptr) {
        return;
    }

    if (x < 1U) {
        x = 1U;
    }
    if (x > 126U) {
        x = 126U;
    }
    if (bit == 0U) {
        bit = 1U;
    }
    if (bit >= 7U) {
        bit = 6U;
    }

    const uint8_t mask = static_cast<uint8_t>((1U << (bit - 1U)) |
                                              (1U << bit) |
                                              (1U << (bit + 1U)));

    pageBuf[x - 1U] |= mask;
    pageBuf[x]      |= mask;
    pageBuf[x + 1U] |= mask;
}

void SSD1309Display::updateTargetDotOverlay(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid)
{
    uint8_t new_page;
    uint8_t new_x;
    uint8_t new_bit;

    if (!mapTargetToDot(distance_cm, angle_cdeg, valid, &new_page, &new_x, &new_bit)) {
        // No valid target — erase old dot if one was shown
        if (lastPointValid_) {
            flushBackgroundPage(lastPointPage_);
            lastPointValid_ = false;
        }
        return;
    }

    if ((new_page == 0U) || (new_page >= PAGE_COUNT)) {
        return;
    }

    // Erase old dot only if it's on a different page
    if (lastPointValid_ && lastPointPage_ != new_page) {
        flushBackgroundPage(lastPointPage_);
    }

    // Single write: copy background into buffer, draw new dot, send to OLED
    // On the same page, writePageBuffer overwrites everything so the old dot is erased
    memcpy(pageBuf_, &bg_[new_page * WIDTH], WIDTH);
    drawDotOnPageBuffer(pageBuf_, new_x, new_bit);
    writePageBuffer(new_page, pageBuf_);

    lastPointValid_ = true;
    lastPointPage_ = new_page;
}
