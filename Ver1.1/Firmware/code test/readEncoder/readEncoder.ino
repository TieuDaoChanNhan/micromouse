#define ENCODER_PIN 25

volatile long encoderCount = 0;

void IRAM_ATTR countEncoder() {
  encoderCount++;
}

void setup() {
  Serial.begin(115200);
  pinMode(ENCODER_PIN, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(ENCODER_PIN), countEncoder, RISING);
}

void loop() {
  static long lastCount = 0;
  if (encoderCount != lastCount) {
    Serial.print("Encoder count: ");
    Serial.println(encoderCount);
    lastCount = encoderCount;
  }
  delay(10);
}
