# CAN Protocol Definition

## Physical layer

- Bus: two-wire CAN differential bus (`CAN_H`, `CAN_L`).
- Nodes: one transmitter and one receiver.
- Termination: 120 Ω at each physical end of the bus.
- Both nodes must use the same nominal bitrate.
- MCP2515 oscillator configuration must match the crystal fitted to the module.

## Frame definitions

Standard 11-bit identifiers are used.

### ID 0x100 — temperature and humidity

| Byte | Meaning | Type |
|---:|---|---|
| 0 | Temperature °C, low byte | uint16 little-endian |
| 1 | Temperature °C, high byte | uint16 little-endian |
| 2 | Humidity %RH, low byte | uint16 little-endian |
| 3 | Humidity %RH, high byte | uint16 little-endian |
| 4–7 | Reserved; transmitted as zero | — |

### ID 0x101 — MQ-2 reading

| Byte | Meaning |
|---:|---|
| 0–1 | Raw ADC count, uint16 little-endian |
| 2–7 | Reserved; zero |

### ID 0x102 — LDR reading

| Byte | Meaning |
|---:|---|
| 0–1 | Raw ADC count, uint16 little-endian |
| 2–7 | Reserved; zero |

### ID 0x103 — flame status

| Byte | Meaning |
|---:|---|
| 0 | `0` = no flame; `1` = flame detected |
| 1–7 | Reserved; zero |

## Interpretation cautions

- ADC counts are 10-bit Uno ADC results in the range 0–1023.
- MQ-2 ADC count is not a gas concentration in ppm.
- LDR ADC count depends on the voltage-divider arrangement and may rise or fall with illumination.
- Flame status depends on the sensor module's digital output polarity. The transmitter sketch has a configurable `FLAME_ACTIVE_LEVEL`.
