#include <Arduino.h>
void setup() {
  Serial.begin(115200);
  Serial.println("Hello from the ESP32!");
}
void loop() {
  static unsigned long count = 0;
  Serial.printf("Alive %lu\n", count++);
  delay(1000);
}
