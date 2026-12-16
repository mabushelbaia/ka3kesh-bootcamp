// First sketch: blink the on-board blue LED and print to the Serial Monitor.
#define LED_PIN  2       // on-board blue LED
#define STEP_MS  500

void setup() {
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(115200);
  Serial.println("Ka3kesh bootcamp: the ESP32 is alive");
}

void loop() {
  digitalWrite(LED_PIN, HIGH);
  delay(STEP_MS);
  digitalWrite(LED_PIN, LOW);
  delay(STEP_MS);
  Serial.println("tick");
}
