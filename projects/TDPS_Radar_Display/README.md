[← Portfolio](../../README.md) · 05 / Embedded systems

# Vehicle radar and OLED display

**Team Design Project and Skills** · Cyber Racers, Team 70 · Five students · 2026

`C++` · `ESP32-S3` · `ESP-IDF / FreeRTOS` · `UART / I²C`

I built the radar and display subsystem for a vehicle that followed a marked course and steered around obstacles. It turns a stream of target coordinates into a direction request for the vehicle and a live view of the nearest target. The team recorded **20 correct decisions in 20 static trials** and **19 successful display switches in 20 integration trials**.

[Frame parser](src/hlk_2450_parser.cpp) · [Decision logic](src/radar_display.cpp) · [OLED driver](src/ssd1309.cpp) · [Prototype tests](#prototype-tests)

<p align="center">
  <a href="assets/oled-radar-display.jpg"><img src="assets/oled-radar-display.jpg" width="560" alt="OLED showing a target on a radar fan, 100 cm away at an angle of minus 21 degrees"></a>
</p>

*The vehicle’s 128 × 64 SSD1309 OLED shows distance, angle and direction on a single screen. Team report, page 8, Figure 11.*

## From radar frame to turn request

The STM32F103 handled motion control. My ESP32-S3 subsystem processed radar readings and updated the screen while the rest of the team worked on line following, route execution, motor control and LoRa communication.

1. **Decode the frame.** The HLK-LD2450 sends 30-byte UART frames at 256,000 baud. I checked the header and tail, decoded the module’s signed coordinate format and skipped empty target slots.
2. **Select a target.** I compared squared distances for up to three slots, then computed distance and angle for the nearest target. Only that target went to the display and decision logic.
3. **Decide on a direction.** The saved configuration accepts readings from 30 to 120 cm and averages angles over three seconds. A mean angle above +5° requests a left turn. Below −5° it requests a right turn. Inside the deadband or without usable readings, the window ends without a command.

The sampling window reduces reliance on any single reading but leaves the vehicle less time to turn. The report also notes lower accuracy below approximately 30 cm.

## Keeping the screen responsive

Radar reception and display refresh run in separate FreeRTOS tasks. I cached the radar background, then restored and redrew only the display pages affected by a moving target. The driver uses software I²C, with at least 100 ms between updates. A target expires after 500 ms without a fresh reading.

The second mode displays [eight line-sensor bits](src/line_input.cpp) in large type, alongside encoder data provided by another module. This let the team inspect sensor states directly on the vehicle.

## Prototype tests

[![Prototype log identifying an obstacle on the right and issuing a left-turn request](assets/radar-decision-log.png)](assets/radar-decision-log.png)

*Obstacle on the right, turn request to the left. Team report, page 8, Figure 10.*

| Team report | Result | Location |
| --- | --- | --- |
| Static obstacle-side classification | 20/20 correct | p. 8, §IV-C |
| Radar UART endurance | 1 hour without reported overflow or watchdog reset | p. 8, Table IX |
| OLED mode switching | 19/20 successful | p. 9, Table X |
| Decision transfer over GPIO | 19/20 detected | p. 9, Table X |
| Final vehicle demonstration | Track completed in 2 min 35 s, including obstacle avoidance | p. 9, Table XI |

The prototype log includes readings below 30 cm, and the report describes a GPIO link. The [available firmware](src/radar_display.cpp) uses a 30 cm lower limit and sends `left` or `right` over UART. The test counts describe the prototype in the report.

## Selected source

[Browse the eight C++ source and header files](src/README.md) for parsing, decision logic, display updates and line status. The selection omits board configuration, application startup and other vehicle modules, so it requires the original project to build and flash.

---

[← Bragg grating filters](../EC-4PS-SBG_Photonic%20Filter/README.md) · [All projects](../../README.md) · [Graphene FET study →](../GFET_Device_Modelling/README.md)
