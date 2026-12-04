/*
  Sensor Data Monitoring over CAN Bus
  Node: RECEIVER
  MCU: Arduino Uno (ATmega328P)

  CAN:
    MCP2515 CS  -> D10
    MCP2515 INT -> D2
    SPI: MOSI D11, MISO D12, SCK D13

  LCD 16x2 (4-bit mode; reconstructed pin assignment):
    RS -> D7
    EN -> D6
    D4 -> D5
    D5 -> D4
    D6 -> D3
    D7 -> A0

  Buzzer:
    + -> D8 (use transistor driver if required)

  Libraries:
    - MCP_CAN_lib (mcp_can.h)
    - LiquidCrystal (built into Arduino IDE)

  IMPORTANT:
    - Match CAN bitrate and MCP2515 oscillator to the transmitter.
    - Confirm the LCD wiring and buzzer driver against your actual prototype.
*/

#include <SPI.h>
#include <mcp_can.h>
#include <LiquidCrystal.h>

// ---------------- USER CONFIGURATION ----------------
#define CAN_CS_PIN       10
#define CAN_INT_PIN      2

#define LCD_RS_PIN       7
#define LCD_EN_PIN       6
#define LCD_D4_PIN       5
#define LCD_D5_PIN       4
#define LCD_D6_PIN       3
#define LCD_D7_PIN       A0

#define BUZZER_PIN       8

#define CAN_BITRATE      CAN_500KBPS
#define CAN_OSCILLATOR   MCP_8MHZ

// If no update arrives within this time, show the data as stale.
const unsigned long DATA_TIMEOUT_MS = 3000;
const unsigned long SCREEN_INTERVAL_MS = 2000;

// ---------------- OBJECTS ----------------
MCP_CAN CAN0(CAN_CS_PIN);
LiquidCrystal lcd(LCD_RS_PIN, LCD_EN_PIN,
                  LCD_D4_PIN, LCD_D5_PIN, LCD_D6_PIN, LCD_D7_PIN);

// Latest sensor values.
uint16_t temperatureC = 0;
uint16_t humidityPct = 0;
uint16_t gasAdc = 0;
uint16_t ldrAdc = 0;
bool flameDetected = false;

unsigned long tempHumidityLastSeen = 0;
unsigned long gasLastSeen = 0;
unsigned long ldrLastSeen = 0;
unsigned long flameLastSeen = 0;
unsigned long lastScreenChange = 0;

byte currentScreen = 0;

uint16_t readUint16LE(const byte *data, byte index) {
  return (uint16_t)data[index] | ((uint16_t)data[index + 1] << 8);
}

void receiveCanMessages() {
  while (CAN0.checkReceive() == CAN_MSGAVAIL) {
    unsigned long canId = 0;
    byte length = 0;
    byte data[8] = {0};

    if (CAN0.readMsgBuf(&canId, &length, data) != CAN_OK) {
      continue;
    }

    const unsigned long now = millis();

    switch (canId) {
      case 0x100:
        if (length >= 4) {
          temperatureC = readUint16LE(data, 0);
          humidityPct = readUint16LE(data, 2);
          tempHumidityLastSeen = now;
        }
        break;

      case 0x101:
        if (length >= 2) {
          gasAdc = readUint16LE(data, 0);
          gasLastSeen = now;
        }
        break;

      case 0x102:
        if (length >= 2) {
          ldrAdc = readUint16LE(data, 0);
          ldrLastSeen = now;
        }
        break;

      case 0x103:
        if (length >= 1) {
          flameDetected = (data[0] == 1);
          flameLastSeen = now;
        }
        break;

      default:
        // Ignore CAN identifiers not defined by this project.
        break;
    }
  }
}

bool isFresh(unsigned long lastSeen) {
  return (lastSeen != 0 && (millis() - lastSeen <= DATA_TIMEOUT_MS));
}

void printValueOrDash(bool fresh, uint16_t value) {
  if (fresh) {
    lcd.print(value);
  } else {
    lcd.print(F("--"));
  }
}

void showTemperatureHumidity() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(F("T:"));
  printValueOrDash(isFresh(tempHumidityLastSeen), temperatureC);
  lcd.print(F(" C"));

  lcd.setCursor(0, 1);
  lcd.print(F("H:"));
  printValueOrDash(isFresh(tempHumidityLastSeen), humidityPct);
  lcd.print(F(" %RH"));
}

void showGasAndLight() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(F("Smoke ADC:"));
  printValueOrDash(isFresh(gasLastSeen), gasAdc);

  lcd.setCursor(0, 1);
  lcd.print(F("LDR ADC:"));
  printValueOrDash(isFresh(ldrLastSeen), ldrAdc);
}

void showFireStatus() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(F("Fire status:"));

  lcd.setCursor(0, 1);
  if (!isFresh(flameLastSeen)) {
    lcd.print(F("NO CAN DATA"));
  } else if (flameDetected) {
    lcd.print(F("FIRE DETECTED!"));
  } else {
    lcd.print(F("NO FIRE"));
  }
}

void updateDisplay() {
  const unsigned long now = millis();

  if (now - lastScreenChange >= SCREEN_INTERVAL_MS) {
    lastScreenChange = now;
    currentScreen = (currentScreen + 1) % 3;

    switch (currentScreen) {
      case 0:
        showTemperatureHumidity();
        break;
      case 1:
        showGasAndLight();
        break;
      case 2:
        showFireStatus();
        break;
    }
  }
}

void updateBuzzer() {
  // Alarm only when a recent flame message reports detection.
  const bool validFireData = isFresh(flameLastSeen);
  digitalWrite(BUZZER_PIN, (validFireData && flameDetected) ? HIGH : LOW);
}

void setup() {
  Serial.begin(9600);

  pinMode(CAN_INT_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  lcd.begin(16, 2);
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("CAN Receiver"));
  lcd.setCursor(0, 1);
  lcd.print(F("Initializing"));

  while (CAN0.begin(MCP_ANY, CAN_BITRATE, CAN_OSCILLATOR) != CAN_OK) {
    lcd.clear();
    lcd.print(F("MCP2515 error"));
    Serial.println(F("MCP2515 initialization failed. Check wiring/configuration."));
    delay(1000);
  }

  CAN0.setMode(MCP_NORMAL);

  lcd.clear();
  lcd.print(F("CAN Ready"));
  delay(800);
  showTemperatureHumidity();

  Serial.println(F("CAN receiver initialized."));
}

void loop() {
  receiveCanMessages();
  updateBuzzer();
  updateDisplay();
}
