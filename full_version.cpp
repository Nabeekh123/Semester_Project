#include <Wire.h>
#include <U8g2lib.h>

U8G2_SH1106_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);

#define SENSOR1    2
#define SENSOR2    3
#define RED_LED    7
#define GREEN_LED  8

float distance = 0.156;
float speedLimit = 2.0;

unsigned long startTime = 0;
bool timing = false;

bool sensorTriggered(byte pin);
void showMessage(const char* line1, const char* line2);
void showSpeed(float speed, const char* status);
void resetSystem();

byte triggerSensor = 0;

void setup() {
  pinMode(SENSOR1, INPUT_PULLUP);
  pinMode(SENSOR2, INPUT_PULLUP);
  pinMode(RED_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, LOW);

  u8g2.begin();

  digitalWrite(RED_LED, HIGH);
  delay(500);
  digitalWrite(RED_LED, LOW);
  digitalWrite(GREEN_LED, HIGH);
  delay(500);
  digitalWrite(GREEN_LED, LOW);

  showMessage("Speed Radar", "Limit: 2 km/h");
  delay(2000);
  showMessage("Monitoring", "Waiting...");
}

void loop() {

  if (sensorTriggered(SENSOR1) && !timing) {
    startTime     = millis();
    timing        = true;
    triggerSensor = 1;
    digitalWrite(RED_LED,   HIGH);
    digitalWrite(GREEN_LED, LOW);
    showMessage("Calculating", "Speed...");
    while (sensorTriggered(SENSOR1)) delay(5);
  }

  if (sensorTriggered(SENSOR2) && !timing) {
    startTime     = millis();
    timing        = true;
    triggerSensor = 2;
    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED,   LOW);
    showMessage("Calculating", "Speed...");
    while (sensorTriggered(SENSOR2)) delay(5);
  }

  if (sensorTriggered(SENSOR2) && timing && triggerSensor == 1) {
    unsigned long elapsed = millis() - startTime;
    while (sensorTriggered(SENSOR2)) delay(5);

    if (elapsed > 5) {
      float speedMS  = distance / (elapsed / 1000.0);
      float speedKMH = speedMS * 3.6;

      if (speedKMH > speedLimit) {
        digitalWrite(RED_LED,   HIGH);
        digitalWrite(GREEN_LED, LOW);
        showSpeed(speedKMH, "OVER LIMIT");
      } else {
        digitalWrite(RED_LED,   LOW);
        digitalWrite(GREEN_LED, HIGH);
        showSpeed(speedKMH, "SPEED OK");
      }
      delay(3000);
    }
    resetSystem();
  }

  if (sensorTriggered(SENSOR1) && timing && triggerSensor == 2) {
    unsigned long elapsed = millis() - startTime;
    while (sensorTriggered(SENSOR1)) delay(5);

    if (elapsed > 5) {
      float speedMS  = distance / (elapsed / 1000.0);
      float speedKMH = speedMS * 3.6;

      if (speedKMH > speedLimit) {
        digitalWrite(RED_LED,   HIGH);
        digitalWrite(GREEN_LED, LOW);
        showSpeed(speedKMH, "OVER LIMIT");
      } else {
        digitalWrite(RED_LED,   HIGH);
        digitalWrite(GREEN_LED, LOW);
        showSpeed(speedKMH, "SPEED OK");
      }
      delay(3000);
    }
    resetSystem();
  }

  if (timing && (millis() - startTime > 10000)) {
    resetSystem();
  }
}

bool sensorTriggered(byte pin) {
  static int idle1 = -1;
  static int idle2 = -1;
  if (pin == SENSOR1) {
    if (idle1 == -1) idle1 = digitalRead(SENSOR1);
    return digitalRead(SENSOR1) != idle1;
  }
  if (pin == SENSOR2) {
    if (idle2 == -1) idle2 = digitalRead(SENSOR2);
    return digitalRead(SENSOR2) != idle2;
  }
  return false;
}

void showMessage(const char* line1, const char* line2) {
  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(10, 20, line1);
  u8g2.drawStr(10, 40, line2);
  u8g2.sendBuffer();
}

void showSpeed(float speed, const char* status) {
  char speedText[20];
  dtostrf(speed, 4, 1, speedText);
  char fullText[20];
  strcpy(fullText, speedText);
  strcat(fullText, " km/h");

  u8g2.clearBuffer();
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(0, 12, "Speed:");
  u8g2.setFont(u8g2_font_logisoso20_tr);
  u8g2.drawStr(0, 42, fullText);
  u8g2.setFont(u8g2_font_6x12_tr);
  u8g2.drawStr(0, 62, status);
  u8g2.sendBuffer();
}

void resetSystem() {
  digitalWrite(RED_LED,   LOW);
  digitalWrite(GREEN_LED, LOW);
  timing        = false;
  triggerSensor = 0;
  showMessage("Monitoring", "Waiting...");
}