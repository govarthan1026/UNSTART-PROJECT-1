
#define LDR_PIN 34
#define DAY_LED 26
#define NIGHT_LED 27

int ldrValue = 0;
int threshold = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(DAY_LED, OUTPUT);
  pinMode(NIGHT_LED, OUTPUT);
}

void loop() {

  ldrValue = analogRead(LDR_PIN);

  Serial.print("LDR Value: ");
  Serial.println(ldrValue);

  if (ldrValue > threshold) {

    // DAY TIME
    digitalWrite(DAY_LED, HIGH);
    digitalWrite(NIGHT_LED, LOW);

    Serial.println("DAY - DAY LED ON");

  } 
  else {

    // NIGHT TIME
    digitalWrite(DAY_LED, LOW);
    digitalWrite(NIGHT_LED, HIGH);

    Serial.println("NIGHT - NIGHT LED ON");

  }

  delay(1000);
}
