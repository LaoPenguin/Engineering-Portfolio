#pragma once
#include <stdint.h>
#include <cstdio>
#include <cstring>

class SSD1309Display {
public:
    SSD1309Display(uint8_t sclPin, uint8_t sdaPin, uint8_t delayUs = 2);

    /* Legacy-compatible API. begin() is available, but main.cpp uses staged init. */
    bool begin(bool clearDisplay = false);
    void clear(uint8_t color = 0);

    /* Stable staged API, ported from the verified STM32 Step 5 flow. */
    void safeOff();
    void initKeepOff();
    void displayOn();
    void setContrast(uint8_t contrast);

    void buildRadarBackground();
    void flushBackgroundPage(uint8_t page);
    void radarInit();
    void radarUpdate(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid, const char* gpio_bits);
    void displayStatus(const char* text);
    void showLineBits(const char* gpio_bits);
    void showTopRight(const char* text);
    void drawText6x8(uint8_t *pageBuf, uint8_t x, const char *s);
    static constexpr uint8_t width() { return WIDTH; }
    static constexpr uint8_t pageCount() { return PAGE_COUNT; }

private:
    static constexpr uint8_t WIDTH = 128;
    static constexpr uint8_t HEIGHT = 64;
    static constexpr uint8_t PAGE_COUNT = 8;
    static constexpr uint8_t PAGE0 = 0;

    static constexpr uint8_t I2C_ADDR_BYTE = 0x78;
    static constexpr uint8_t CTRL_CMD = 0x00;
    static constexpr uint8_t CTRL_DATA = 0x40;

    static constexpr int16_t RADAR_ORIGIN_X = 64;
    static constexpr int16_t RADAR_ORIGIN_Y = 60;
    static constexpr int16_t RADAR_MAX_R_PX = 40;
    static constexpr int16_t RADAR_MID_R_PX = 27;
    static constexpr int16_t RADAR_MIN_R_PX = 14;
    static constexpr int16_t RADAR_MAX_DIST_CM = 200;
    static constexpr int16_t RADAR_MAX_ANGLE_CDEG = 6000;
    static constexpr int16_t RADAR_SEPARATOR_Y = 12;

    uint8_t sclPin_;
    uint8_t sdaPin_;
    uint8_t delayUs_;

    uint8_t bg_[WIDTH * PAGE_COUNT];
    uint8_t pageBuf_[WIDTH];

    bool radarReady_;
    bool lastPointValid_;
    uint8_t lastPointPage_;

    void delayI2C();
    void gpioInit();
    void sclHigh();
    void sclLow();
    void sdaHigh();
    void sdaLow();
    void i2cStart();
    void i2cStop();
    void i2cWriteByte(uint8_t data);
    void i2cAckClock();

    void writeCommand(uint8_t cmd);
    void writeDataBurst(const uint8_t *data, uint16_t len);
    void setPageCol(uint8_t page, uint8_t column);
    void writePageBuffer(uint8_t page, const uint8_t *pageData);

    void setPixel(uint8_t *buf, int16_t x, int16_t y, uint8_t color);
    uint8_t getPixel(const uint8_t *buf, int16_t x, int16_t y) const;
    void setPixelOnPage(uint8_t *pageBuf, uint8_t page, int16_t x, int16_t y);
    void drawHLineOnPage(uint8_t *pageBuf, uint8_t page, int16_t x0, int16_t x1, int16_t y);
    void drawVLineOnPage(uint8_t *pageBuf, uint8_t page, int16_t x, int16_t y0, int16_t y1);

    const uint8_t *font5x7(char c) const;
    void drawChar6x8(uint8_t *pageBuf, uint8_t x, char c);
    void updatePage0Text(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid, const char* gpio_bits);
    void buildBackgroundPage(uint8_t page, uint8_t *pageBuf);
    bool mapTargetToDot(uint16_t distance_cm,
                        int16_t angle_cdeg,
                        uint8_t valid,
                        uint8_t *page,
                        uint8_t *x,
                        uint8_t *bit) const;
    void drawDotOnPageBuffer(uint8_t *pageBuf, uint8_t x, uint8_t bit);
    void updateTargetDotOverlay(uint16_t distance_cm, int16_t angle_cdeg, uint8_t valid);
};
