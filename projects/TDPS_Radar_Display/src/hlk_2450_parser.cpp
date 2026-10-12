#include "hlk_2450_parser.h"

#include <math.h>
#include <string.h>

#include "esp_timer.h"

/* ------------------------------------------------------------------
 * LD2450 coordinate signed encoding (not two's complement):
 *   High-byte MSB=1 -> positive value (raw - 0x8000)
 *   High-byte MSB=0 -> negative value (-raw)
 * ------------------------------------------------------------------ */

static int64_t now_ms()
{
    return esp_timer_get_time() / 1000;
}

HLK2450Parser::HLK2450Parser()
{
    reset();
}

void HLK2450Parser::reset()
{
    memset(buf_, 0, sizeof(buf_));
    len_ = 0;
    ok_count_ = 0;
    fmt_err_count_ = 0;
    drop_count_ = 0;
}

int16_t HLK2450Parser::decodeSigned16(uint16_t raw)
{
    return (raw & 0x8000) ? (int16_t)(raw & 0x7FFF) : -(int16_t)raw;
}

bool HLK2450Parser::decodeTargetSlot(const uint8_t *t, int16_t *x_mm, int16_t *y_mm)
{
    uint16_t rx = (uint16_t)t[0] | ((uint16_t)t[1] << 8);
    uint16_t ry = (uint16_t)t[2] | ((uint16_t)t[3] << 8);
    uint16_t rv = (uint16_t)t[4] | ((uint16_t)t[5] << 8);
    uint16_t rr = (uint16_t)t[6] | ((uint16_t)t[7] << 8);

    if ((rx | ry | rv | rr) == 0) {
        return false;
    }

    *x_mm = decodeSigned16(rx);
    *y_mm = decodeSigned16(ry);
    return true;
}

bool HLK2450Parser::updateFromPayload(const uint8_t *payload, HLK2450Data &out)
{
    int     best_slot   = -1;
    int32_t best_d2_mm2 = 0;
    int16_t best_x = 0, best_y = 0;

    for (int i = 0; i < TARGETS; ++i) {
        int16_t x_mm, y_mm;
        if (!decodeTargetSlot(payload + i * TARGET_BYTES, &x_mm, &y_mm)) {
            continue;
        }
        int32_t d2 = (int32_t)x_mm * x_mm + (int32_t)y_mm * y_mm;
        if (best_slot < 0 || d2 < best_d2_mm2) {
            best_slot   = i;
            best_d2_mm2 = d2;
            best_x = x_mm;
            best_y = y_mm;
        }
    }

    if (best_slot < 0) {
        return false;
    }

    float dist_mm   = sqrtf((float)best_d2_mm2);
    float angle_deg = atan2f((float)best_x, (float)best_y) * 180.0f / (float)M_PI;

    out.distance_cm = (uint16_t)(dist_mm / 10.0f);
    out.angle_cdeg  = (int16_t)(angle_deg * 100.0f);
    out.valid       = 1;
    out.tick_ms     = (uint32_t)now_ms();

    return true;
}

bool HLK2450Parser::feed(uint8_t byte, HLK2450Data &out)
{
    /* Frame: [AA FF 03 00] [24-byte payload] [55 CC] = 30 bytes total */
    static const uint8_t hdr[4] = { HEADER0, HEADER1, HEADER2, HEADER3 };

    if (len_ < 4) {
        /* Still collecting header */
        if (byte == hdr[len_]) {
            buf_[len_++] = byte;
        } else {
            /* Reset; check if this byte could be the start of a new header */
            len_ = (byte == HEADER0) ? 1 : 0;
            if (len_ == 1) buf_[0] = byte;
        }
        return false;
    }

    /* Already have 4 header bytes; fill the rest of the frame */
    buf_[len_++] = byte;

    if (len_ < FRAME_LEN) {
        return false;
    }

    /* Full frame received – validate tail */
    bool frame_valid = (buf_[FRAME_LEN - 2] == TAIL0 &&
                        buf_[FRAME_LEN - 1] == TAIL1);

    if (frame_valid) {
        bool parsed = updateFromPayload(buf_ + 4, out);
        if (parsed) {
            ok_count_++;
        } else {
            fmt_err_count_++;
        }
    } else {
        fmt_err_count_++;
    }

    len_ = 0;   /* ready for next frame */
    return true; /* a full frame boundary was consumed */
}
