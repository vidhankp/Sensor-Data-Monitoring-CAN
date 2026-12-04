# Sensor Data Monitoring over CAN Bus using Arduino ATmega328P

A two-node embedded monitoring system that acquires temperature, humidity, gas/smoke, light and flame-sensor readings on a transmitter Arduino Uno, sends the readings over a CAN bus, and displays the received values on a receiver Arduino Uno using a 16×2 LCD. A buzzer is activated when the flame sensor reports a fire condition.

> **Reconstruction note:** The original source files and complete wiring details were not available when this repository was reconstructed. The implementation follows the supplied project demonstration and transcript. Details not unambiguously stated are marked as assumptions and must be checked against the physically completed prototype before claiming an exact pin-for-pin match.

## Project visuals

> The following are AI-generated illustrative renders, not photographs of the actual prototype. Replace them with real build photographs when available.

![Illustrative full system overview](Images/illustrative_full_system.png)

![Illustrative transmitter sensors and power section](Images/illustrative_transmitter_sensors.png)

![Illustrative receiver LCD and CAN section](Images/illustrative_receiver_lcd.png)

## System architecture

```text
TRANSMITTER NODE                                  RECEIVER NODE
+--------------------------+                     +--------------------------+
| Arduino Uno (ATmega328P) |                     | Arduino Uno (ATmega328P) |
|                          |                     |                          |
| DHT11  -> A3 (digital)   |                     | MCP2515 CAN controller   |
| MQ-2   -> A0 (analog)    |                     |          |               |
| LDR    -> A1 (analog)    |                     |          v               |
| Flame  -> A2 (digital)   |                     | LCD 16x2 + buzzer        |
|                          |                     |                          |
| MCP2515 + transceiver    |                     +--------------------------+
+------------+-------------+                                ^
             |                                              |
             +------------- CAN_H / CAN_L ------------------+
```

The MCP2515 is the CAN controller and communicates with the ATmega328P over SPI. The CAN transceiver converts controller-level logic signals to/from the differential CAN bus.

## Circuit schematics

CAD-style schematic sheets are available in [Circuit_Diagrams/](Circuit_Diagrams/): transmitter, receiver, CAN bus termination, regulated 5 V supply and the integrated system. Each sheet is supplied as PNG and SVG.

![Complete system schematic](Circuit_Diagrams/05_complete_system_all_circuits.png)

## Hardware

- 2 × Arduino Uno R3 (ATmega328P)
- 2 × MCP2515 CAN controller modules with CAN transceiver
- 1 × DHT11 temperature/humidity sensor
- 1 × MQ-2 gas/smoke sensor module
- 1 × LDR (with voltage-divider/module output)
- 1 × flame/fire sensor module
- 1 × 16×2 character LCD (receiver)
- 1 × buzzer (receiver)
- Regulated 5 V supply suitable for the modules
- CAN twisted-pair wiring and two 120 Ω termination resistors (one at each physical end of the bus)

See [BOM.md](BOM.md) for details.

## Pin mapping

### Transmitter Arduino Uno

| Signal | Arduino pin | Notes |
|---|---:|---|
| MQ-2 analog output | A0 | Analog reading, 0–1023 |
| LDR analog output | A1 | Analog reading, 0–1023 |
| Flame sensor digital output | A2 | Assumed DO output; verify module polarity |
| DHT11 data | A3 | A3 can be used as a digital I/O pin on Uno |
| MCP2515 CS | D10 | SPI chip select |
| MCP2515 SO/MISO | D12 | SPI |
| MCP2515 SI/MOSI | D11 | SPI |
| MCP2515 SCK | D13 | SPI |
| MCP2515 INT | D2 | CAN interrupt input |
| MCP2515 VCC/GND | 5 V/GND | Only if the specific module is 5 V-compatible |

### Receiver Arduino Uno

| Signal | Arduino pin | Notes |
|---|---:|---|
| MCP2515 CS | D10 | SPI chip select |
| MCP2515 SO/MISO | D12 | SPI |
| MCP2515 SI/MOSI | D11 | SPI |
| MCP2515 SCK | D13 | SPI |
| MCP2515 INT | D2 | CAN interrupt input |
| LCD RS | D7 | 4-bit mode |
| LCD Enable | D6 |  |
| LCD D4 | D5 |  |
| LCD D5 | D4 |  |
| LCD D6 | D3 |  |
| LCD D7 | A0 | A0 used as digital pin |
| Buzzer + | D8 | Use a driver transistor if required by buzzer current |
| LCD RW | GND | Write-only operation |
| LCD VSS/VDD | GND/5 V | Contrast pin via potentiometer |

**Important:** The transcript identifies the transmitter sensor pins (MQ-2 A0, LDR A1, flame A2, DHT11 A3), but does not provide a reliable complete LCD pin map. The receiver LCD mapping above is a documented reconstruction choice. Change the constants/wiring if your physical build used different pins.

## Circuit diagrams

Illustrative, reconstructed diagrams are available in [Circuit_Diagrams/README.md](Circuit_Diagrams/README.md):

1. [Transmitter sensor circuit](Circuit_Diagrams/01_transmitter_circuit.png)
2. [Receiver LCD and buzzer circuit](Circuit_Diagrams/02_receiver_circuit.png)
3. [Two-node CAN bus connection](Circuit_Diagrams/03_can_bus_connection.png)
4. [Bridge rectifier and 7805 power-supply chain](Circuit_Diagrams/04_power_supply_7805.png)
5. [Complete integrated system](Circuit_Diagrams/05_complete_system_all_circuits.png)

The diagrams are reconstructed from the available project description, not verified as-built schematics. Check actual LCD pinout, MCP2515 crystal/bitrate, adapter output type and physical connections before wiring or energizing hardware.

## CAN configuration

The sketches use the following default configuration:

- CAN bitrate: **500 kbps** (assumption; set to actual bitrate used by completed prototype)
- MCP2515 oscillator: **8 MHz** (assumption; common modules may use 8 MHz or 16 MHz)
- Standard 11-bit CAN identifiers
- One frame per sensor category; the transmitter sends a complete sensor cycle every 2 seconds to respect the DHT11 sampling interval
- 120 Ω termination at each physical end of the CAN bus

Both nodes must use exactly the same CAN bitrate. The oscillator setting in code must match the crystal fitted to each MCP2515 module. If your module has a 16 MHz crystal, change `MCP_8MHZ` to `MCP_16MHZ` in both sketches.

## CAN message protocol

All frames use standard 11-bit identifiers and are sent with an 8-byte data buffer. Values are little-endian.

| CAN ID | Signal | Payload bytes | Encoding |
|---:|---|---|---|
| `0x100` | Temperature + humidity | 0–1 temperature °C; 2–3 humidity %RH | Unsigned 16-bit little-endian values; remaining bytes reserved |
| `0x101` | MQ-2 analog reading | 0–1 ADC count | Unsigned 16-bit, 0–1023; remaining bytes reserved |
| `0x102` | LDR analog reading | 0–1 ADC count | Unsigned 16-bit, 0–1023; remaining bytes reserved |
| `0x103` | Flame state | byte 0 | `1` = flame detected, `0` = no flame; remaining bytes reserved |

The MQ-2 value is a raw ADC count, **not a calibrated gas concentration in ppm**. A proper ppm estimate requires sensor conditioning, calibration and a validated conversion model.

## Software requirements

1. Arduino IDE 2.x (or compatible Arduino IDE).
2. Arduino AVR Boards package.
3. `mcp_can` library (commonly distributed as **MCP_CAN_lib**).
4. `DHT sensor library` by Adafruit.
5. `Adafruit Unified Sensor` library (dependency for some DHT library versions).
6. Built-in `SPI` and `LiquidCrystal` libraries.

Install libraries from **Arduino IDE → Library Manager**. Select the correct board and COM port for each Arduino.

## Upload steps

1. Wire the transmitter node and receiver node separately.
2. Confirm common ground and correct supply voltage.
3. Confirm the oscillator marking on both MCP2515 modules.
4. Confirm the intended CAN bitrate.
5. Upload `Transmitter/Transmitter.ino` to the transmitter Uno.
6. Upload `Receiver/Receiver.ino` to the receiver Uno.
7. Connect CAN_H to CAN_H and CAN_L to CAN_L.
8. Fit 120 Ω termination at both physical ends of the bus. With power off, a correctly terminated two-end bus commonly measures approximately 60 Ω between CAN_H and CAN_L.
9. Power both nodes and observe the LCD.
10. Test each sensor individually, then test the flame alarm.

## Expected operation

- The transmitter samples all four sensors.
- It sends temperature/humidity, gas ADC, LDR ADC and flame status as separate CAN frames.
- The receiver updates the latest value for each CAN identifier.
- The LCD rotates through temperature/humidity, gas/light and fire-status screens.
- The buzzer is active while the latest received flame state indicates fire.
- If a CAN message stops arriving, the receiver marks that signal as stale rather than silently treating old data as current.

## Safety and accuracy notes

- This is an educational monitoring prototype, not a certified fire alarm, gas detector or safety controller.
- MQ-2 modules require warm-up and calibration. Do not represent raw ADC readings as ppm.
- Flame sensor modules vary in output polarity. Verify the DO state for flame/no-flame and set `FLAME_ACTIVE_LEVEL` accordingly.
- Sensor modules and LCDs may have different pinouts. Check their labels and datasheets before applying power.
- Do not connect an unknown adapter directly to the Arduino. Use a regulated supply with adequate current capacity and correct polarity.
- Do not power high-current loads or a buzzer directly from an I/O pin. Use a suitable transistor/driver where needed.
- The original demonstration's exact CAN bitrate, MCP2515 crystal frequency, LCD wiring, fire-sensor output polarity and alarm circuit were not identifiable from the transcript. Verify these against actual hardware.

## Repository status

This repository is a reconstructed software/documentation package based on the described physical project. The source should be compiled and tested with the exact hardware configuration before it is described as verified or published as a tested implementation. Add your own prototype photographs to `Images/` and update the pin/configuration tables if your physical wiring differs.
