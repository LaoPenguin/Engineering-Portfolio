# Radar Sensing and OLED Visualisation for an Autonomous Vehicle

**Context:** Team Design Project and Skills (TDPS), 2026

**Team:** Cyber Racers, Team 70 · five students

**My responsibility:** radar subsystem, OLED display, and display-data processing

**Tools:** C++, ESP32-S3, ESP-IDF, FreeRTOS, UART, software I²C

## Overview

Our team developed an autonomous vehicle that followed a marked track, sent LoRa messages at arch markers, and selected a path around an obstacle. The system divided motion control on an STM32F103 from sensing, communication, and visualisation on an ESP32-S3.

I was responsible for the radar and display work: turning radar data into usable target information and an obstacle-side decision, and making sensor state visible on an onboard OLED. This project complemented my digital IC work with experience in embedded interfaces, data representation, and hardware/software integration.

[![OLED showing a fan-shaped radar view and distance and angle readout](assets/oled-radar-display.jpg)](assets/oled-radar-display.jpg)

*Onboard OLED radar view, reproduced from the team report, page 8, Figure 11. The display shows a target marker with distance and angle information. This is a photograph of the course prototype, not a rendered mockup.*

## My contribution

- **Radar processing:** integrated HLK-LD2450 frame parsing, decoded target coordinates, and derived distance and angle for display and obstacle-side decisions.
- **Display implementation:** implemented the SSD1309 OLED interface and rendering logic for a radar view and a large, readable line-sensor status view.
- **Data handling:** selected a target from the radar payload, managed target freshness for display, and connected display modes to the vehicle's operating stage.
- **Subsystem integration:** provided a compact radar decision to the STM32 side while keeping display and radar processing on the ESP32-S3.

The line-following controller, motor control, route execution, LoRa subsystem, and overall vehicle outcome were team work. They provide context for my subsystem rather than additional claims of individual authorship. The screen is an **OLED**, specifically an SSD1309-based 128 × 64 display.

## Technical work

### 1. From a UART byte stream to target information

The archived implementation consumes the HLK-LD2450 stream at a configured **256,000 baud**. Its parser collects fixed **30-byte frames**, checks header and tail markers, and decodes the coordinate fields using the module's signed representation.

Each frame contains up to three target slots. The parser skips empty slots, selects the nearest target using squared distance, and converts X/Y coordinates into distance in centimetres and angle in hundredths of a degree. It exposes one selected target; this is not a multi-target tracking system.

[Read the parser →](src/hlk_2450_parser.cpp)

### 2. Turning target data into a vehicle decision

The retained ESP32-S3 code collects usable target angles over a sampling window and compares their average with an angular deadband. A right-side obstacle requests a left turn, and vice versa. Within the deadband, or with no usable samples, that window produces no direction command.

In the supplied configuration, the sampling window is **3 seconds**, the accepted distance interval is **30–120 cm**, and the deadband is **±5°**. These are implementation settings, not measured response-time guarantees or sensor accuracy specifications. This trades an immediate response for a decision based on multiple samples, so vehicle speed and available decision time remain integration constraints.

The report describes an earlier GPIO decision interface, whereas the supplied implementation sends `left`/`right` over the STM32 UART link. The source and report are therefore presented as separate development artifacts, not as a confirmed identical firmware revision.

[Read the radar task and decision logic →](src/radar_display.cpp)

### 3. Making sensor state visible on a small display

The OLED driver uses software I²C and page-based drawing on a **128 × 64** screen. A cached radar background is combined with a target-point overlay; when the point moves, the affected display pages are restored and redrawn. The display also has a line-status mode showing eight sensor bits, with encoder information supplied by another module.

Radar reception and display refresh run in separate FreeRTOS tasks. The configuration limits display updates to intervals of at least **100 ms** and expires a target after **500 ms** without a fresh update. This is a freshness policy for the display, not a claim that every malformed or missing frame is concealed. The OLED supports debugging and observation; it is not itself a motion-control sensor.

[Read the OLED driver →](src/ssd1309.cpp) · [Read line-status input handling →](src/line_input.cpp)

## Results and evidence

[![Archived radar log reporting a right-side obstacle and a left-turn command](assets/radar-decision-log.png)](assets/radar-decision-log.png)

*Radar decision printout from the team report, page 8, Figure 10. It illustrates obstacle-side interpretation and a corresponding direction command. The screenshot belongs to the reported prototype; its individual readings are not a calibration or accuracy test.*

The following are **results recorded in the team report**, not tests rerun for this portfolio:

| Test | Reported result | Source |
| --- | --- | --- |
| Static obstacle-side classification | 20 correct decisions in 20 trials | Page 8, Section IV-C |
| Radar UART endurance | One hour with no reported overflow or watchdog reset | Page 8, Table IX |
| Integrated OLED mode switching | 19 correct switches in 20 trials | Page 9, Table X |
| Integrated decision transfer | 19 detections in 20 trials for the reported GPIO interface | Page 9, Table X |
| Team final demonstration | Completed the autonomous task sequence, including obstacle avoidance; recorded track time 2 min 35 s | Page 9, Table XI |

The report notes reduced radar accuracy below approximately 30 cm and sensitivity to the time available for a decision. Successful static classification did not imply perfect integrated operation, as the mode-switch and decision-transfer results show. These small tests describe the tested course conditions rather than a general reliability guarantee.

## Selected source

[Browse the radar and display source →](src/README.md)

The public selection contains eight original C++ source/header files for the parser, radar/display tasks, OLED driver, and line-status input. It is an **implementation excerpt for technical review**, not a complete flashable vehicle project. Board configuration, credentials, unrelated team modules, SDK files, and generated build artifacts are excluded.

The source was inspected to document its behaviour. It has not been rebuilt or rerun on hardware for this portfolio, and its exact correspondence to the firmware used for the report's measurements has not been established. Selected report figures are included above; the full team report remains in the local reference archive.

[← Back to the portfolio](../../README.md)
