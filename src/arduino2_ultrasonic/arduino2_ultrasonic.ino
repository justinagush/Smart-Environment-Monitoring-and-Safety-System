// Arduino 2: Ultrasonic sensor and buzzer (I2C Slave at 0x10) #include <Wire.h> 
// Pin mapping 
const int trigPin = 9; 
const int echoPin = 10; 
const int buzzerPin = 8; 
const int ledPin = 13; // Onboard LED 
const float thresholdDistance = 5.0; // 5 cm threshold 
float duration; // Time for sound to reach target and back in µs float distance; // Distance to target in cm 
unsigned long lastMeasurement = 0; 
unsigned long measurementInterval = 100; // Measure every 100ms 
void setup() { 
pinMode(trigPin, OUTPUT); 
pinMode(echoPin, INPUT); 
pinMode(buzzerPin, OUTPUT); 
pinMode(ledPin, OUTPUT); 
Serial.begin(9600); 
// I2C Slave setup 
Wire.begin(0x10); // Join I2C bus with address 0x10 
Wire.onRequest(requestEvent); // Register event handler for I2C requests // Serial Communication introduction 
Serial.println("Ultrasonic Proximity Alert System"); 
Serial.println("----------------------------------"); 
Serial.println("Alert activates below 5cm"); 
Serial.println("I2C Slave Address: 0x10"); 
Serial.println(); 
} 
void loop() { 
// Check if it's time to take a measurement 
if (millis() - lastMeasurement >= measurementInterval) {  lastMeasurement = millis(); 
  
 // Clear the trigger pin
 digitalWrite(trigPin, LOW); 
 delayMicroseconds(2); 
  
 // Send 10 microsecond pulse to trigger pin 
 digitalWrite(trigPin, HIGH); 
 delayMicroseconds(10); 
 digitalWrite(trigPin, LOW); 
 // Read the echo pin (time for sound wave to return) 
 duration = pulseIn(echoPin, HIGH); 
  
 // Calculate distance in cm (speed of sound = 343 m/s = 0.0343 cm/µs)  distance = (duration * 0.0343) / 2; // Divided by two since duration includes trip to target and back 
  
 // Display the distance 
 Serial.print("Distance: "); 
 Serial.print(distance); 
 Serial.println(" cm"); 
  
 // Check if object is within threshold 
 if (distance < thresholdDistance && distance > 0) { 
 // Object too close - sound alarm 
 digitalWrite(buzzerPin, HIGH); 
 digitalWrite(ledPin, HIGH); 
 Serial.println(">>> ALERT: Object too close! <<<"); 
 } else { 
 // Safe distance - deactivate alarm 
 digitalWrite(buzzerPin, LOW); 
 digitalWrite(ledPin, LOW); 
 } 
} 
} 
// I2C request event handler 
// Called when Arduino 1 (master) requests data from this slave 
void requestEvent() { 
String message = "ULTRA:" + String(distance, 1); // Format: "ULTRA:12.3" Wire.write(message.c_str()); // Send the message to master 
 Serial.println("Sent to master: " + message); 
}
