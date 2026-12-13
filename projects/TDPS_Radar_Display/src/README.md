[← Portfolio](../../../README.md) · [Vehicle radar](../README.md) / Source guide

# Radar and display source guide

These eight C++ files come from the project’s ESP32-S3 firmware. They cover the route from UART input to the display and the direction command.

| Implementation | What to inspect |
| --- | --- |
| [Radar parser](hlk_2450_parser.cpp) · [Header](hlk_2450_parser.h) | Frame boundaries, signed coordinates and nearest-target selection |
| [Radar and display tasks](radar_display.cpp) · [Header](radar_display.h) | Decision window, UART output, mode changes and target expiry |
| [SSD1309 driver](ssd1309.cpp) · [Header](ssd1309.h) | Software I²C, page buffers, cached background and target overlay |
| [Line status](line_input.cpp) · [Header](line_input.h) | GPIO readings formatted for the eight-bit display |

## Configuration used with this source

| Setting | Value |
| --- | ---: |
| Radar UART | 256,000 baud |
| Display-only delay / settling delay | 0 ms / 0 ms |
| Decision window | 3,000 ms |
| Accepted distance | 30–120 cm |
| Angular deadband | ±500 centidegrees (±5°) |
| Minimum OLED update interval | 100 ms |
| Target timeout | 500 ms |

The board configuration overrides the fallback macros in `radar_display.cpp`. Some comments still describe an earlier sequence with five seconds for display, two for settling and five for sampling. The [prototype tests](../README.md#prototype-tests) used a GPIO interface, while this version sends a direction over UART.

## How to interpret a parsed frame

`HLK2450Parser::feed()` returns true when it consumes a complete frame, including a rejected frame. The task zero-initializes the output structure before each call and checks `valid` before including a reading in a decision.

The parser leaves an existing output unchanged on rejection. A caller that reuses an output object must clear it first to avoid mistaking stale data for a new target. Frame checks cover the header and tail only.

## Integration requirements

A full build needs ESP-IDF, FreeRTOS, application startup code, board configuration and the `stm32_encoder` interface for encoder readings. The public files omit those dependencies and private network settings. The selection is intended for source review.

[← Return to the vehicle project](../README.md)
