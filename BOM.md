# Bill of Materials (BOM)

| Qty. | Component | Purpose | Notes |
|---:|---|---|---|
| 2 | Arduino Uno R3 / ATmega328P board | Transmitter and receiver MCU | 5 V Uno-compatible board |
| 2 | MCP2515 CAN controller + transceiver module | CAN interface | Match firmware oscillator to module crystal |
| 1 | DHT11 module | Temperature and humidity sensing | Digital data output |
| 1 | MQ-2 module | Gas/smoke sensing | Analog output |
| 1 | LDR module or LDR voltage divider | Light sensing | Analog output |
| 1 | Flame sensor module | Flame detection | Digital output |
| 1 | 16×2 character LCD | Receiver display | Parallel 4-bit interface |
| 1 | Buzzer | Fire alarm indication | Use a driver transistor if required |
| 2 | 120 Ω resistor | CAN termination | One at each physical end of the bus |
| As needed | Jumper wires / twisted pair | Interconnections | Keep CAN_H and CAN_L together |
| As needed | Regulated 5 V supply | Power | Adequate current capacity for both nodes |

### Power supply components

The 7805 supply schematic includes an AC input, bridge rectifier, filter capacitor, 7805 regulator and bypass capacitors. Select the adapter and components to match the required AC input and load current. A DC adapter must not be connected to the AC input of the bridge-rectifier circuit.
