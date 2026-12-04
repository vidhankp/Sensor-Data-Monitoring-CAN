/*
  Sensor Data Monitoring over CAN Bus
  Node: TRANSMITTER
  MCU: Arduino Uno (ATmega328P)

  Sensors:
    DHT11 data -> A3 (digital-capable pin)
    MQ-2 AO    -> A0
    LDR AO     -> A1
    Flame DO   -> A2

  CAN:
    MCP2515 CS  -> D10
    MCP2515 INT -> D2
    SPI: MOSI D11, MISO D12, SCK D13

  Libraries:
    - MCP_CAN_lib (mcp_can.h)
    - DHT sensor library by Adafruit
    - Adafruit Unified Sensor (if required by installed DHT library)

  IMPORTANT:
    - Set CAN bitrate and MCP2515 oscillator to match the actual hardware.
    - Verify flame sensor output polarity before using the alarm logic.
*/

#include <SPI.h>
#include <mcp_can.h>
#include <DHT.h>

// ---------------- USER CONFIGURATION ----------------
#define CAN_CS_PIN       10
#define CAN_INT_PIN      2

#define DHT_PIN          A3
#define DHT_TYPE         DHT11

#define MQ2_PIN          A0
#define LDR_PIN          A1
#define FLAME_PIN        A2

// Most flame modules have an active-LOW digital output, but this varies.
// Change to HIGH if your module's DO output goes HIGH when flame is detected.
#define FLAME_ACTIVE_LEVEL LOW

// Set these to match the physical MCP2515 module and network.
#define CAN_BITRATE      CAN_500KBPS
#define CAN_OSCILLATOR   MCP_8MHZ

// Sampling/transmission interval.
const unsigned long SENSOR_SEND_INTERVAL_MS = 2000;

// ---------------- OBJECTS ----------------
MCP_CAN CAN0(CAN_CS_PIN);
DHT dht(DHT_PIN, DHT_TYPE);

unsigned long lastSendTime = 0;

bool sendCanFrame(unsigned int canId, const byte *payload, byte length) {
  byte result = CAN0.sendMsgBuf(canId, 0, length, (byte *)payload);

  if (result == CAN_OK) {
    return true;
  }

  Serial.print(F("CAN transmit failed for ID 0x"));
  Serial.println(canId, HEX);
  return false;
}

void sendTemperatureHumidity() {
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println(F("DHT11 read error; frame not sent."));
    return;
  }

  // Store rounded integer values as two little-endian uint16 values.
  uint16_t tempC = (uint16_t)(temperature + 0.5f);
  uint16_t humidityPct = (uint16_t)(humidity + 0.5f);

  byte data[8] = {0};
  data[0] = lowByte(tempC);
  data[1] = highByte(tempC);
  data[2] = lowByte(humidityPct);
  data[3] = highByte(humidityPct);

  sendCanFrame(0x100, data, 8);

  Serial.print(F("Temperature: "));
  Serial.print(temperature);
  Serial.print(F(" C | Humidity: "));
  Serial.print(humidity);
  Serial.println(F(" %"));
}

void sendGasReading() {
  uint16_t gasAdc = (uint16_t)analogRead(MQ2_PIN);

  byte data[8] = {0};
  data[0] = lowByte(gasAdc);
  data[1] = highByte(gasAdc);

  sendCanFrame(0x101, data, 8);

  Serial.print(F("MQ-2 ADC: "));
  Serial.println(gasAdc);
}

void sendLdrReading() {
  uint16_t ldrAdc = (uint16_t)analogRead(LDR_PIN);

  byte data[8] = {0};
  data[0] = lowByte(ldrAdc);
  data[1] = highByte(ldrAdc);

  sendCanFrame(0x102, data, 8);

  Serial.print(F("LDR ADC: "));
  Serial.println(ldrAdc);
}

void sendFlameStatus() {
  int flamePinState = digitalRead(FLAME_PIN);
  byte flameDetected = (flamePinState == FLAME_ACTIVE_LEVEL) ? 1 : 0;

  byte data[8] = {0};
  data[0] = flameDetected;

  sendCanFrame(0x103, data, 8);

  Serial.print(F("Flame: "));
  Serial.println(flameDetected ? F("DETECTED") : F("NOT DETECTED"));
}

void setup() {
  Serial.begin(9600);

  pinMode(FLAME_PIN, INPUT);
  dht.begin();

  pinMode(CAN_INT_PIN, INPUT);

  while (CAN0.begin(MCP_ANY, CAN_BITRATE, CAN_OSCILLATOR) != CAN_OK) {
    Serial.println(F("MCP2515 initialization failed. Check wiring/configuration."));
    delay(1000);
  }

  CAN0.setMode(MCP_NORMAL);

  Serial.println(F("CAN transmitter initialized."));
  Serial.println(F("Sensor monitoring started."));
}

void loop() {
  const unsigned long now = millis();

  if (now - lastSendTime >= SENSOR_SEND_INTERVAL_MS) {
    lastSendTime = now;

    // Send each sensor group as an individual CAN frame.
    sendTemperatureHumidity();
    sendGasReading();
    sendLdrReading();
    sendFlameStatus();

    Serial.println(F("------------------------------"));
  }
}
