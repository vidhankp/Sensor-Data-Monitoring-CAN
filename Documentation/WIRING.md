# Wiring Reference

## MCP2515-to-Arduino Uno SPI connections

Use the following connections for both transmitter and receiver nodes.

| MCP2515 module | Arduino Uno |
|---|---|
| VCC | 5 V, if the module supports 5 V |
| GND | GND |
| CS | D10 |
| SO | D12 (MISO) |
| SI | D11 (MOSI) |
| SCK | D13 |
| INT | D2 |

## Transmitter sensor connections

| Sensor | Sensor pin | Arduino Uno |
|---|---|---|
| DHT11 | DATA | A3 |
| DHT11 | VCC/GND | 5 V/GND |
| MQ-2 | AO | A0 |
| MQ-2 | VCC/GND | Module-rated supply/GND |
| LDR module | AO | A1 |
| Flame sensor module | DO | A2 |

The DHT11 uses a digital data interface. Pin A3 is configured as a digital I/O pin. A bare DHT11 requires the appropriate pull-up resistor on its data line; many sensor breakout modules include it.

## Receiver LCD and buzzer connections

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
| Buzzer + | D8 through a suitable driver, if required |
| Buzzer − | GND |

## CAN bus connections

- Connect CAN_H on one module to CAN_H on the other.
- Connect CAN_L on one module to CAN_L on the other.
- Provide a common reference ground where required by the transceiver modules.
- Install 120 Ω between CAN_H and CAN_L at each physical end of the bus.
- Do not install additional termination resistors at intermediate nodes.

## Configuration checks

Before powering the circuit, check the module labels and board pinouts. Both MCP2515 nodes must use the same CAN bitrate, and the oscillator setting in the firmware must match the crystal fitted to each module. Confirm flame-sensor output polarity and buzzer-drive requirements.
