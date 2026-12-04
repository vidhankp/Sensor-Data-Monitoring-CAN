# Sensor Data Monitoring over CAN Bus using Arduino ATmega328P

A two-node embedded monitoring system that acquires temperature, humidity, gas/smoke, light and flame-sensor readings on a transmitter Arduino Uno, sends the readings over a CAN bus, and displays the received values on a receiver Arduino Uno using a 16×2 LCD. A buzzer is activated when the flame sensor reports a fire condition.

> **Reconstruction note:** The original source files and complete wiring details were not available when this repository was reconstructed. The implementation follows the supplied project demonstration and transcript. Details not unambiguously stated are marked as assumptions and must be checked against the physically completed prototype before claiming an exact pin-for-pin match.

## Project visuals

> The following are AI-generated illustrative renders, not photographs of the actual prototype. Replace them with real build photographs when available.

![Illustrative full system overview](Images/illustrative_full_system.jpg)

![Illustrative transmitter sensors and power section](Images/illustrative_transmitter_sensors.jpg)

![Illustrative receiver LCD and CAN section](Images/illustrative_receiver_lcd.jpg)

## System architecture

```text
TRANSMITTER NODE                                  RECEIVER NODE
+--------------------------+                     +--------------------------+
| Arduino Uno (ATmega328P) |                     | Arduino Uno (ATmega328P) |
| DHT11 -> A3              |                     | MCP2515 CAN controller   |
| MQ-2 -> A0               |                     |          |               |
| LDR -> A1                |                     |          v               |
| Flame -> A2              |                     | LCD 16x2 + buzzer        |
| MCP2515 CAN module       |                     |                          |
+-------------+------------+                     +--------------------------+
              +---------------- CAN_H / CAN_L -----------------+
```

The MCP2515 is the CAN controller and communicates with the ATmega328P over SPI. The CAN transceiver converts controller-level logic signals to and from the differential CAN bus.

## Circuit schematics

The [Circuit_Diagrams/](Circuit_Diagrams/README.md) folder contains five CAD-style schematic sheets in SVG format: transmitter, receiver, CAN bus, power supply and complete system.

![Complete system schematic](Circuit_Diagrams/05_complete_system_all_circuits.svg)

## Hardware

- 2 × Arduino Uno R3 (ATmega328P)
- 2 × MCP2515 CAN controller modules with CAN transceiver
- 1 × DHT11 temperature/humidity sensor
- 1 × MQ-2 gas/smoke sensor module
- 1 × LDR module or voltage divider
- 1 × flame sensor module
- 1 × 16×2 character LCD
- 1 × buzzer
- Regulated 5 V supply
- CAN twisted pair and two 120 Ω termination resistors

See [BOM.md](BOM.md) for the component list.

## Pin mapping

### Transmitter Arduino Uno

| Signal | Arduino pin | Notes |
|---|---:|---|
| MQ-2 analog output | A0 | ADC count 0–1023 |
| LDR analog output | A1 | ADC count 0–1023 |
| Flame sensor digital output | A2 | Verify module output polarity |
| DHT11 data | A3 | Used as a digital I/O pin |
| MCP2515 CS | D10 | SPI chip select |
| MCP2515 SO/MISO | D12 | SPI |
| MCP2515 SI/MOSI | D11 | SPI |
| MCP2515 SCK | D13 | SPI |
| MCP2515 INT | D2 | Interrupt input |

### Receiver Arduino Uno

| Signal | Arduino pin |
|---|---:|
| MCP2515 CS / MOSI / MISO / SCK / INT | D10 / D11 / D12 / D13 / D2 |
| LCD RS / E | D7 / D6 |
| LCD D4 / D5 / D6 / D7 | D5 / D4 / D3 / A0 |
| Buzzer control | D8 |

**Important:** The transcript identifies the transmitter sensor pins but does not provide a reliable full receiver LCD pin map. The receiver mapping above is a reconstructed implementation choice. Change it to match the actual prototype if required.

## CAN configuration

The sketches use these defaults, which must be checked against the original hardware:

- CAN bitrate: 500 kbps
- MCP2515 oscillator: 8 MHz
- Standard 11-bit CAN identifiers
- One frame per sensor category
- Transmitter sends a sensor cycle every 2 seconds
- 120 Ω termination at each physical end of the bus

Both nodes must use the same CAN bitrate, and the oscillator setting must match the crystal fitted to each MCP2515 module.

## CAN message protocol

| CAN ID | Signal | Payload |
|---:|---|---|
| `0x100` | Temperature + humidity | Bytes 0–1 temperature °C; bytes 2–3 humidity %RH |
| `0x101` | MQ-2 | Bytes 0–1 raw ADC count |
| `0x102` | LDR | Bytes 0–1 raw ADC count |
| `0x103` | Flame | Byte 0: 1 = flame, 0 = no flame |

Values are unsigned 16-bit little-endian where applicable. MQ-2 data is a raw ADC count, not calibrated ppm.

## Software requirements

- Arduino IDE 2.x
- Arduino AVR Boards package
- MCP_CAN_lib (`mcp_can.h`)
- Adafruit DHT sensor library
- Adafruit Unified Sensor (if required)
- Built-in SPI and LiquidCrystal libraries

## Upload steps

1. Install required libraries.
2. Select Arduino Uno as the target board.
3. Upload `Transmitter/Transmitter.ino` to the transmitter.
4. Upload `Receiver/Receiver.ino` to the receiver.
5. Connect CAN_H to CAN_H and CAN_L to CAN_L.
6. Ensure 120 Ω termination at both physical ends of the CAN bus.
7. Power both nodes using a suitable regulated supply.
8. Test each sensor and verify LCD/alarm behaviour.

## Safety and accuracy

- This is an educational prototype, not a certified fire or gas safety device.
- MQ-2 requires warm-up and calibration; its raw ADC value is not ppm.
- Verify flame sensor output polarity.
- Verify MCP2515 module voltage compatibility, oscillator frequency and CAN bitrate.
- Do not connect an unknown adapter directly to the Arduino.
- Use a suitable driver transistor if the buzzer current exceeds the GPIO rating.
- The original adapter type and complete receiver wiring were not clear from the available transcript. Check all connections against the actual hardware.

## Repository status

This is a reconstructed code and documentation package based on the described physical project. Compile, wire and test the reconstructed sketches against the original hardware before presenting them as the original tested source. Add actual prototype photographs when available; the generated project visuals are illustrative only.
