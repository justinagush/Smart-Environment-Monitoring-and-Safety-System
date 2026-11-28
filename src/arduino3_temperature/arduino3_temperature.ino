#include <Wire.h> 
#define SENSOR1 A0 
#define SENSOR2 A1 
unsigned long lastRead = 0; 
unsigned long readInterval = 50; // read every 50 ms (no delay) int avgLight = 0; 
void setup() { 
 Wire.begin(0x12); // I2C slave address 
 Wire.onRequest(requestEvent); 
 pinMode(SENSOR1, INPUT); 
 pinMode(SENSOR2, INPUT); 
} 
void loop() { 
 // Non-blocking periodic sensor update 
 if (millis() - lastRead >= readInterval) { 
 lastRead = millis(); 
 int v1 = analogRead(SENSOR1); 
 int v2 = analogRead(SENSOR2); 
 avgLight = (v1 + v2) / 2; 
 } 
} 
// Send averaged light to main Arduino when requested void requestEvent() { 
 String msg = "LIGHT:" + String(avgLight); 
 Wire.write(msg.c_str()); 
}
