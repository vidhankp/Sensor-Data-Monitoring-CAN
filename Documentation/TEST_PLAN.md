# Test and Validation Plan

Record actual measured results before marking tests as passed.

| Test | Procedure | Expected result | Result |
|---|---|---|---|
| Power | Power each node using the intended regulated supply | Stable supply; no overheating | Not yet recorded |
| MCP2515 startup | Open serial monitor / observe LCD | Both nodes initialize | Not yet recorded |
| CAN link | Connect CAN_H/CAN_L and termination | Receiver receives frames | Not yet recorded |
| DHT11 | Change local temperature/humidity conditions | Receiver values update | Not yet recorded |
| MQ-2 | Allow warm-up; expose carefully to a safe test source per sensor guidance | Raw ADC count changes | Not yet recorded |
| LDR | Cover and illuminate the LDR | ADC count changes | Not yet recorded |
| Flame sensor | Use a safe, controlled flame-sensor test procedure | Fire status changes; buzzer activates | Not yet recorded |
| CAN disconnect | Disconnect bus or stop transmitter | Data becomes stale; alarm does not remain latched on stale fire data | Not yet recorded |

Do not use an uncontrolled flame, hazardous gas, smoke, or combustible material for testing. Follow the sensor module documentation and appropriate lab safety procedures.
