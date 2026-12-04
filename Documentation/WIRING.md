# Wiring Notes

This is the reconstructed reference wiring. Confirm each module's labels and your actual prototype before powering it.

## Common MCP2515-to-Uno SPI wiring (both nodes)

| MCP2515 module | Arduino Uno |
|---|---|
| VCC | 5 V, only if module is 5 V-compatible |
| GND | GND |
| CS | D10 |
| SO | D12 (MISO) |
| SI | D11 (MOSI) |
| SCK | D13 |
| INT | D2 |

## Transmitter sensors

| Sensor | Sensor pin | Arduino Uno |
|---|---|---|
| DHT11 | DATA | A3 |
| DHT11 | VCC/GND | 5 V/GND |
| MQ-2 | AO | A0 |
| MQ-2 | VCC/GND | Module-rated supply/GND |
| LDR module | AO | A1 |
| Flame module | DO | A2 |

The DHT11 uses a digital one-wire-style data interface; A3 is being used as a digital I/O pin, not as an analog input. If using a bare DHT11 rather than a breakout module, use the required pull-up resistor on the data line.

## Receiver LCD and buzzer

| LCD / buzzer | Arduino Uno |
|---|---|
| LCD RS | D7 |
| LCD E | D6 |
| LCD D4 | D5 |
| LCD D5 | D4 |
| LCD D6 | D3 |
| LCD D7 | A0 |
| LCD RW | GND |
| LCD VSS | GND |
| LCD VDD | 5 V |
| LCD VO | Wiper of contrast potentiometer |
| Buzzer + | D8 via suitable driver if needed |
| Buzzer − | GND |

## CAN bus

- Connect CAN_H on one module to CAN_H on the other.
- Connect CAN_L on one module to CAN_L on the other.
- Ensure a common reference ground between nodes where required by the transceiver/module design.
- Add 120 Ω between CAN_H and CAN_L at each physical end of the bus.
- Do not add extra termination resistors at intermediate nodes.
