#pragma once

#include <stdint.h>

struct HLK2450Data {
    uint16_t distance_cm;
    int16_t  angle_cdeg;
    uint8_t  valid;
    uint32_t tick_ms;
};

class HLK2450Parser {
public:
    HLK2450Parser();

    void reset();

    /* Feed one byte. Return true only when a full valid HLK-LD2450 frame is parsed. */
    bool feed(uint8_t byte, HLK2450Data &out);

    uint32_t okCount() const { return ok_count_; }
    uint32_t fmtErrCount() const { return fmt_err_count_; }
    uint32_t dropCount() const { return drop_count_; }

private:
    static constexpr uint8_t  HEADER0      = 0xAA;
    static constexpr uint8_t  HEADER1      = 0xFF;
    static constexpr uint8_t  HEADER2      = 0x03;
    static constexpr uint8_t  HEADER3      = 0x00;
    static constexpr uint8_t  TAIL0        = 0x55;
    static constexpr uint8_t  TAIL1        = 0xCC;
    static constexpr uint16_t FRAME_LEN    = 30;
    static constexpr uint16_t TARGETS      = 3;
    static constexpr uint16_t TARGET_BYTES = 8;

    uint8_t  buf_[FRAME_LEN];
    uint16_t len_;
    uint32_t ok_count_;
    uint32_t fmt_err_count_;
    uint32_t drop_count_;

    static int16_t decodeSigned16(uint16_t raw);
    static bool    decodeTargetSlot(const uint8_t *t, int16_t *x_mm, int16_t *y_mm);
    bool           updateFromPayload(const uint8_t *payload, HLK2450Data &out);
};
