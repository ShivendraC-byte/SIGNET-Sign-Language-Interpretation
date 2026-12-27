/*
 * Gesture-vocalizer sketch transcribed from the supplied B.Tech thesis.
 * The threshold logic is preserved; this sketch has not been hardware-tested
 * as part of this repository setup.
 */

#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_ADXL345_U.h>
#include <SoftwareSerial.h>

// The thesis assigns Bluetooth to pins 0 and 1. On an Arduino Uno these are
// also the USB hardware-serial pins used by Serial; see docs/technical-notes.md.
SoftwareSerial bluetooth(0, 1); // RX, TX
Adafruit_ADXL345_Unified accel = Adafruit_ADXL345_Unified();

void setup(void) {
  Serial.begin(9600);
  bluetooth.begin(9600);

  if (!accel.begin()) {
    Serial.println("No ADXL345 sensor detected.");
    while (1) {
    }
  }
}

void loop(void) {
  sensors_event_t event;
  accel.getEvent(&event);

  if (event.acceleration.y < -9 && event.acceleration.z < 4) {
    Serial.println("Water");
    bluetooth.println("Water");
    delay(200);
  } else if (event.acceleration.y > 6 && event.acceleration.z < 5) {
    Serial.println("Food");
    bluetooth.println("Food");
    delay(200);
  } else if (event.acceleration.x > 7 && event.acceleration.z < 8) {
    Serial.println("Medicine");
    bluetooth.println("Medicine");
    delay(200);
  } else if (event.acceleration.x < -2 && event.acceleration.z < 8.75) {
    Serial.println("Washroom");
    bluetooth.println("Washroom");
    delay(200);
  } else {
    Serial.println("AllGood");
    bluetooth.println("All Good");
    delay(200);
  }

  if (bluetooth.available()) {
    char data = bluetooth.read();
    Serial.print("Received: ");
    Serial.println(data);
  }
}
