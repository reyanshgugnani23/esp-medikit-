#include <Arduino.h>
#include <BluetoothSerial.h>
#include <Servo.h>

BluetoothSerial SerialBT;
Servo myServo;

const int servoPin = 13;
const int buzzerPin = 12;
const int ledPin = 2; // Built-in LED on most ESP32 boards

String command = "";

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_EmergencyKit"); // Bluetooth device name
  myServo.attach(servoPin);
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  Serial.println("ESP32 Emergency Kit Ready. Send 'activate emergency' to activate.");
}

void loop() {
  // Check if Bluetooth has received any data
  if (SerialBT.available()) {
    command = SerialBT.readStringUntil('\n');
    command.trim();

    if (command.equalsIgnoreCase("activate emergency")) {
      Serial.println("Emergency Activated!");
      activateEmergency();
    }
  }
}

void activateEmergency() {
  unsigned long startTime = millis();

  // Start blinking LED rapidly in a non-blocking way
  while (millis() - startTime < 4000) { // Blink for 4 seconds during activation
    digitalWrite(ledPin, HIGH);
    delay(50);
    digitalWrite(ledPin, LOW);
    delay(50);
  }

  // Move servo from 0° → 180°
  for (int pos = 0; pos <= 180; pos += 3) {
    myServo.write(pos);
    digitalWrite(ledPin, (pos / 3) % 2); // Continue blinking while moving
    delay(10);
  }

  // Siren sound (up-down)
  for (int i = 1000; i < 2000; i += 10) {
    tone(buzzerPin, i);
    digitalWrite(ledPin, !digitalRead(ledPin)); // blink rapidly
    delay(2);
  }
  for (int i = 2000; i > 1000; i -= 10) {
    tone(buzzerPin, i);
    digitalWrite(ledPin, !digitalRead(ledPin)); // blink rapidly
    delay(2);
  }

  // Move servo back
  for (int pos = 180; pos >= 0; pos -= 3) {
    myServo.write(pos);
    digitalWrite(ledPin, (pos / 3) % 2); // continue blinking
    delay(10);
  }

  noTone(buzzerPin);
  digitalWrite(ledPin, LOW); // turn off LED
  Serial.println("Emergency cycle completed.");
}
