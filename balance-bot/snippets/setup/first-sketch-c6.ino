// First sketch: cycle the on-board RGB LED and print to the Serial Monitor.
#define RGB_LED_PIN 8     // on-board WS2812B (silkscreen "RGB IO8")
#define BRIGHTNESS  32    // 0-255; full brightness is blinding
#define STEP_MS     500

void setup() {
  Serial.begin(115200);
  Serial.println("Ka3kesh bootcamp: the ESP32-C6 is alive");
}

void loop() {
  rgbLedWrite(RGB_LED_PIN, BRIGHTNESS, 0, 0);  // red
  delay(STEP_MS);
  rgbLedWrite(RGB_LED_PIN, 0, BRIGHTNESS, 0);  // green
  delay(STEP_MS);
  rgbLedWrite(RGB_LED_PIN, 0, 0, BRIGHTNESS);  // blue
  delay(STEP_MS);
  Serial.println("tick");
}
