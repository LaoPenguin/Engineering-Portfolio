#pragma once
#include <stdint.h>
#include "hlk_2450_parser.h"

enum DisplayMode {
    DISPLAY_LINE = 0,
    DISPLAY_RADAR = 1
};

void radar_display_init();
void radar_task(void *arg);
void display_task(void *arg);
void display_set_mode(DisplayMode mode);
DisplayMode display_get_mode();
HLK2450Data radar_get_latest();
