#include <DHT.h> 
#include <Wire.h> 
#define DHTPIN 12 
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE); 
// LED pin groups 
int greenLEDs[] = {2, 3, 4}; 
int yellowLEDs[] = {5, 6, 7}; 
int redLEDs[] = {8, 9, 10}; 
// thresholds 
float humidityNormalMax = 50.0; 
float humidityWarningMax = 65.0; 
float tempNormalMax = 26.0; 
float tempWarningMax = 30.0; 
float lastTemp = 0; 
float lastHum = 0; 
bool sendTempNext = true; // alternates between TEMP and HUM 
long currTime = millis(); 
long prevTime = millis(); 
void setup() { 
 for (int i = 0; i < 3; i++) { 
 pinMode(greenLEDs[i], OUTPUT); 
 pinMode(yellowLEDs[i], OUTPUT); 
 pinMode(redLEDs[i], OUTPUT); 
 } 
 dht.begin(); 
 // I2C SLAVE @ 0x11
 Wire.begin(0x11); 
 Wire.onRequest(requestEvent); 
} 
void loop() { 
 currTime = millis(); 
 if ((currTime - prevTime) > 1000) { 
 prevTime = millis(); 
 float humidity = dht.readHumidity(); 
 float temp = dht.readTemperature(); 
 if (!isnan(temp)) lastTemp = temp; 
 if (!isnan(humidity)) lastHum = humidity; 
 // LED logic 
 int state = 0; 
 if (humidity > humidityWarningMax || temp > tempWarningMax)  state = 2; 
 else if (humidity > humidityNormalMax || temp > tempNormalMax)  state = 1; 
 updateLEDs(state); 
 } 
} 
void updateLEDs(int state) { 
 for (int i = 0; i < 3; i++) { 
 digitalWrite(greenLEDs[i], state == 0 ? HIGH : LOW);  digitalWrite(yellowLEDs[i], state == 1 ? HIGH : LOW);  digitalWrite(redLEDs[i], state == 2 ? HIGH : LOW);  } 
} 
// ------------------------ 
// I2C SEND TO MAIN ARDUINO 
// ------------------------ 
void requestEvent() { 
 String msg;
 if (sendTempNext) { 
 msg = "TEMP:" + String(lastTemp); 
 } else { 
 msg = "HUM:" + String(lastHum); 
 } 
 sendTempNext = !sendTempNext; // alternate for next request 
 Wire.write(msg.c_str()); 
}
