/*
  LDR + LED: automatic night light
  Board : Arduino Uno
  Sensor: LDR (photoresistor) in a voltage divider with a 10k resistor -> A0
  Output: LED on D2 through a 220 ohm resistor

  Behaviour: when it gets dark the LED turns ON, when it is bright it turns OFF.
*/

const uint8_t LDR_PIN = A0;   // analog input from the LDR divider
const uint8_t LED_PIN = 2;    // digital output to the LED

const unsigned long READ_INTERVAL_MS = 200;  // read the sensor 5 times a second

// Two thresholds (hysteresis) stop the LED flickering when the light level
// sits right on the switching point. Readings are 0-1023.
const int DARK_BELOW   = 450;  // below this  -> LED ON
const int BRIGHT_ABOVE = 550;  // above this  -> LED OFF

bool ledOn = false;
unsigned long lastRead = 0;

void setup() {
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);
  Serial.begin(9600);
  Serial.println("LDR value,LED");
}

void loop() {
  unsigned long now = millis();

  // Non-blocking timing: no delay(), so the loop stays responsive.
  if (now - lastRead >= READ_INTERVAL_MS) {
    lastRead = now;

    int value = analogRead(LDR_PIN);

    if (!ledOn && value < DARK_BELOW) {
      ledOn = true;
    } else if (ledOn && value > BRIGHT_ABOVE) {
      ledOn = false;
    }

    digitalWrite(LED_PIN, ledOn ? HIGH : LOW);

    Serial.print(value);
    Serial.print(",");
    Serial.println(ledOn ? "ON" : "OFF");
  }
}
