# Sensor Data Monitoring over CAN Bus using Arduino ATmega328P

A two-node embedded monitoring system for collecting environmental sensor data and transferring it between Arduino Uno boards over a CAN bus. The transmitter reads temperature, humidity, gas/smoke, light and flame sensors. The receiver displays the received readings on a 16×2 LCD and activates a buzzer when a flame is detected.

## Project overview

The system is divided into two nodes:

- **Transmitter:** DHT11, MQ-2, LDR and flame sensor connected to an Arduino Uno.
- **Receiver:** Arduino Uno with an MCP2515 CAN module, 16×2 LCD and buzzer.

The MCP2515 CAN controller communicates with the ATmega328P through SPI. Its CAN transceiver interfaces with the differential CAN_H and CAN_L bus.

## Project visuals

The repository includes illustrative project renders showing the intended component arrangement. They are concept visuals, not photographs of the physical prototype.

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

## Hardware components

| Component | Quantity | Function |
|---|---:|---|
| Arduino Uno R3 (ATmega328P) | 2 | Transmitter and receiver controllers |
| MCP2515 CAN modules | 2 | CAN communication interface |
| DHT11 | 1 | Temperature and humidity sensing |
| MQ-2 | 1 | Gas and smoke sensing |
| LDR module | 1 | Light sensing |
| Flame sensor | 1 | Flame detection |
| 16×2 LCD | 1 | Receiver-side display |
| Buzzer | 1 | Fire alert |
| 120 Ω resistors | 2 | CAN bus termination |

See [BOM.md](BOM.md) for the complete component list.

## Circuit schematics

Five schematic sheets are provided in [Circuit_Diagrams/](Circuit_Diagrams/README.md), in SVG format:

1. Transmitter sensor circuit
2. Receiver LCD and buzzer circuit
3. CAN bus connection and termination
4. Regulated 5 V power supply
5. Complete integrated system

![Complete system schematic](Circuit_Diagrams/05_complete_system_all_circuits.svg)

## Pin connections

### Transmitter Arduino Uno

| Signal | Arduino pin | Function |
|---|---:|---|
| MQ-2 analog output | A0 | Gas/smoke ADC input |
| LDR analog output | A1 | Light ADC input |
| Flame sensor digital output | A2 | Flame status input |
| DHT11 data | A3 | Digital sensor data |
| MCP2515 CS | D10 | SPI chip select |
| MCP2515 MOSI | D11 | SPI data to module |
| MCP2515 MISO | D12 | SPI data from module |
| MCP2515 SCK | D13 | SPI clock |
| MCP2515 INT | D2 | CAN interrupt |

### Receiver Arduino Uno

| Signal | Arduino pin |
|---|---:|
| MCP2515 CS / MOSI / MISO / SCK / INT | D10 / D11 / D12 / D13 / D2 |
| LCD RS / E | D7 / D6 |
| LCD D4 / D5 / D6 / D7 | D5 / D4 / D3 / A0 |
| Buzzer control | D8 |

## CAN communication settings

The firmware currently uses these settings:

- CAN bitrate: 500 kbps
- MCP2515 oscillator: 8 MHz
- Standard 11-bit CAN identifiers
- One CAN frame for each sensor data group
- Sensor transmission cycle: 2 seconds
- 120 Ω termination at each physical end of the bus

Both nodes must use the same bitrate. The oscillator setting in the firmware must match the crystal fitted to the MCP2515 modules.

## CAN message format

| CAN ID | Sensor data | Payload |
|---:|---|---|
| `0x100` | Temperature and humidity | Bytes 0–1: temperature °C; bytes 2–3: humidity %RH |
| `0x101` | MQ-2 gas/smoke | Bytes 0–1: raw ADC count |
| `0x102` | LDR light level | Bytes 0–1: raw ADC count |
| `0x103` | Flame status | Byte 0: 1 = flame detected, 0 = no flame |

Multi-byte values use unsigned 16-bit little-endian encoding. MQ-2 readings are raw ADC counts, not calibrated gas concentrations in ppm.

More details are available in [Documentation/CAN_PROTOCOL.md](Documentation/CAN_PROTOCOL.md).

## Software and libraries

- Arduino IDE 2.x
- Arduino AVR Boards package
- MCP_CAN_lib (`mcp_can.h`)
- Adafruit DHT sensor library
- Adafruit Unified Sensor library (if required by the installed DHT library)
- Arduino SPI and LiquidCrystal libraries

## Upload procedure

1. Install the required Arduino libraries.
2. Select **Arduino Uno** as the board.
3. Upload `Transmitter/Transmitter.ino` to the transmitter board.
4. Upload `Receiver/Receiver.ino` to the receiver board.
5. Connect CAN_H to CAN_H and CAN_L to CAN_L.
6. Install 120 Ω termination at both physical ends of the CAN bus.
7. Power the nodes using a suitable regulated supply.
8. Test each sensor and confirm the LCD and buzzer responses.

## Safety notes

- This is an educational monitoring project, not a certified fire alarm or gas safety device.
- Allow the MQ-2 sensor to warm up and calibrate it for meaningful gas measurements.
- Confirm the flame sensor's digital output polarity.
- Check MCP2515 module voltage compatibility, crystal frequency and CAN bitrate.
- Use a properly regulated supply with correct polarity.
- Use a suitable transistor driver if the buzzer current is above the Arduino GPIO rating.
- The power-supply schematic shows an AC-input bridge-rectifier and 7805 arrangement. Use that circuit only with an appropriate AC adapter; a DC adapter requires a different input arrangement.

## Repository contents

- `Transmitter/` — transmitter Arduino firmware
- `Receiver/` — receiver Arduino firmware
- `Circuit_Diagrams/` — five circuit schematics
- `Documentation/` — CAN protocol, wiring and test plan
- `Images/` — project concept visuals
- `BOM.md` — bill of materials
