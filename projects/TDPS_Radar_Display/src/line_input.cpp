#include "line_input.h"
#include "config.h"

#include "driver/gpio.h"

void line_input_init()
{
    gpio_config_t read_io_conf = {};
    read_io_conf.intr_type = GPIO_INTR_DISABLE;
    read_io_conf.mode = GPIO_MODE_INPUT;
#if LINE_INPUT_USE_PULLUP
    read_io_conf.pull_down_en = GPIO_PULLDOWN_DISABLE;
    read_io_conf.pull_up_en = GPIO_PULLUP_ENABLE;
#else
    read_io_conf.pull_down_en = GPIO_PULLDOWN_ENABLE;
    read_io_conf.pull_up_en = GPIO_PULLUP_DISABLE;
#endif

    uint64_t pin_mask = 0;
    for (int i = 0; i < 8; ++i) {
        pin_mask |= (1ULL << READ_PINS[i]);
    }
    read_io_conf.pin_bit_mask = pin_mask;
    gpio_config(&read_io_conf);
}

void line_input_read_bits(char bits[9])
{
    if (bits == nullptr) {
        return;
    }
    for (int i = 0; i < 8; ++i) {
        int level = gpio_get_level(READ_PINS[i]);
#if LINE_INPUT_INVERT
        level = !level;
#endif
        bits[i] = level ? '0' : '1';  // '1' means line detected, '0' means no line
    }
    bits[8] = '\0';
}
