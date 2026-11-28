#include <LiquidCrystal.h>
#include <Wire.h>

LiquidCrystal lcd(12, 11, 5, 4, 9, 8);

#define BTN2 6
#define BTN3 3
#define BTN4 2

String ultraDistance = "--";
String temperature = "--";
String humidity = "--";
String coLevel = "--";
String lightLevel = "--";

int currentScreen = 0;

unsigned long lastLCD = 0;
unsigned long lcdInterval = 300;

unsigned long lastPoll = 0;
unsigned long pollInterval = 250;   // poll every 250 ms

unsigned long lastButton = 0;
unsigned long debounceTime = 150;

void setup() {
  Serial.begin(9600);
  lcd.begin(16, 2);

  pinMode(BTN2, INPUT);
  pinMode(BTN3, INPUT);
  pinMode(BTN4, INPUT);

  lcd.print("System Ready");

  // I2C Master
  Wire.begin();
}

void loop() {
  if (millis() - lastPoll >= pollInterval) {
    lastPoll = millis();
    pollSensors();
  }

  checkButtons();

  if (millis() - lastLCD >= lcdInterval) {
    lastLCD = millis();
    showScreen();
  }
}

void pollSensors() {
  // ---- Request from Ultrasonic Arduino ----
  String msg = requestDataFrom(0x10);
  parseMessage(msg);

  // ---- Request from Temp/Humidity Arduino ----
  msg = requestDataFrom(0x11);
  parseMessage(msg);

  // ---- Request from CO/Light Arduino ----
  msg = requestDataFrom(0x12);
  parseMessage(msg);
}

String requestDataFrom(byte address) {
  Wire.requestFrom(address, (uint8_t)32); // request up to 32 bytes

  String msg = "";
  while (Wire.available()) {
    char c = Wire.read();
    msg += c;
  }

  if (msg.length() > 0)
    Serial.println("From 0x" + String(address, HEX) + ": " + msg);

  return msg;
}

void parseMessage(String msg) {
  if (msg.startsWith("ULTRA:")) ultraDistance = msg.substring(6);
  if (msg.startsWith("TEMP:"))  temperature = msg.substring(5);
  if (msg.startsWith("HUM:"))   humidity = msg.substring(4);
  if (msg.startsWith("CO:"))    coLevel = msg.substring(3);
  if (msg.startsWith("LIGHT:")) lightLevel = msg.substring(6);
}

void checkButtons() {
  if (millis() - lastButton < debounceTime) return;

  if (digitalRead(BTN2)) { currentScreen = 0; lastButton = millis(); }
  if (digitalRead(BTN3)) { currentScreen = 1; lastButton = millis(); }
  if (digitalRead(BTN4)) { currentScreen = 2; lastButton = millis(); }
}

void showScreen() {
  lcd.clear();
  switch (currentScreen) {
    case 0:
      lcd.print("Ultrasonic:");
      lcd.setCursor(0, 1);
      lcd.print(ultraDistance + " cm");
      break;

    case 1:
      lcd.print("Temp: " + temperature);
      lcd.setCursor(0, 1);
      lcd.print("Hum:  " + humidity);
      break;

    case 2:
      lcd.print("CO: " + coLevel);
      lcd.setCursor(0, 1);
      lcd.print("Light: " + lightLevel);
      break;
  }
}
