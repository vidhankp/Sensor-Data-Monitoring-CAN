# Circuit Diagrams

This folder contains five CAD-style schematic sheets with component/module symbols, reference designators, pin labels and net connections. SVG files remain sharp when zoomed and can be viewed directly on GitHub.

1. `01_transmitter_circuit.svg` — DHT11, MQ-2, LDR, flame sensor, Arduino Uno and MCP2515.
2. `02_receiver_circuit.svg` — Arduino Uno, MCP2515, 16×2 LCD, contrast potentiometer and buzzer.
3. `03_can_bus_connection.svg` — two CAN nodes, CAN_H/CAN_L and 120 Ω end termination.
4. `04_power_supply_7805.svg` — AC input, bridge rectifier, filter capacitor and 7805 regulator.
5. `05_complete_system_all_circuits.svg` — integrated transmitter, CAN bus, receiver and power supply.

The schematics use the pin connections listed in [Documentation/WIRING.md](../Documentation/WIRING.md). Confirm module pin labels, supply requirements, CAN bitrate and MCP2515 crystal frequency before assembling or powering the circuit. The power-supply schematic is for an AC input; do not connect a DC adapter to the AC input terminals.
