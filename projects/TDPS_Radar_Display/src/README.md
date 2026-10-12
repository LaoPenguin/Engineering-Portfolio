# Selected radar and display implementation

These files are copied without functional changes from the supplied `esp32s3-final/main` archive. They document the radar, OLED, and display-data work described in the [project page](../README.md).

| Files | What to inspect |
| --- | --- |
| [hlk_2450_parser.cpp](hlk_2450_parser.cpp) / [.h](hlk_2450_parser.h) | Byte framing, coordinate decoding, nearest-target selection, distance/angle conversion |
| [radar_display.cpp](radar_display.cpp) / [.h](radar_display.h) | Radar reception task, decision sampling, UART direction output, display modes and freshness |
| [ssd1309.cpp](ssd1309.cpp) / [.h](ssd1309.h) | Software I²C, page buffers, radar background, target overlay, and text/bit display |
| [line_input.cpp](line_input.cpp) / [.h](line_input.h) | GPIO sensor states formatted for the eight-bit status display; not the STM32 steering controller |

## Integration context

This subset is not a standalone build. It depends on ESP-IDF and FreeRTOS, application task startup, board pin/UART settings from `config.h`, and the `stm32_encoder` interface used to retrieve encoder display data. Those integration files are not bundled. No build or flashing command is claimed to work for this subset.

The original board configuration includes private network settings and is deliberately excluded. Relevant non-secret settings used to interpret the code are:

| Setting | Archived value |
| --- | --- |
| Radar UART baud | 256000 |
| Display-only / settling delay | 0 ms / 0 ms |
| Decision sampling window | 3000 ms |
| Decision distance limits | 30–120 cm |
| Decision deadband | ±500 centidegrees (±5°) |
| Minimum OLED update interval | 100 ms |
| Display target timeout | 500 ms |

Some comments in `radar_display.cpp` still describe an older 5 s / 2 s / 5 s sequence; the configuration values above describe the supplied archive. Likewise, fallback macros in that file do not override definitions already provided by `config.h`.

`HLK2450Parser::feed()` returns true when a complete frame boundary is consumed, including rejected frames. The included `radar_task` zero-initialises its output structure before each call; decision accumulation also checks the data's `valid` flag. `feed()` itself does not clear previously populated output on rejected frames, so a reused output object must not be treated as fresh merely because the function returned true. The header comment is less precise than the implementation on this point. Frame-marker checks are not a checksum or CRC.

The report photographs and historical test counts are separate evidence. The supplied source uses UART direction messages, while the report documents a GPIO interface; no claim of exact firmware equivalence is made.
