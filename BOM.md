# Bill of Materials (BOM)

| Qty. | Component | Purpose | Notes |
|---:|---|---|---|
| 2 | Arduino Uno R3 / ATmega328P board | Transmitter and receiver MCU | Compatible 5 V Uno variant |
| 2 | MCP2515 CAN controller + transceiver module | CAN interface | Check module oscillator: 8 MHz or 16 MHz |
| 1 | DHT11 module | Temperature and humidity sensing | Digital data output |
| 1 | MQ-2 module | Gas/smoke sensing | Analog output used |
| 1 | LDR module or LDR voltage divider | Light sensing | Analog output used |
| 1 | Flame sensor module | Flame detection | Digital output assumed |
| 1 | 16×2 character LCD | Receiver display | Parallel 4-bit interface |
| 1 | Buzzer | Fire alarm indication | Driver transistor may be needed |
| 2 | 120 Ω resistor | CAN termination | One at each physical bus end |
| As needed | Jumper wires / twisted pair | Interconnections | Keep CAN pair together |
| 2 | Regulated 5 V supplies (or suitable shared supply) | Power | Must support total current |

The original transcript mentions an adapter, bridge rectifier, filter capacitor and 7805 regulator. The exact adapter type and power-supply schematic were not available. Include those parts in the physical BOM only if they match the actual prototype.
