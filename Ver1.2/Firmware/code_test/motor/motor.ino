#define IN1 4
#define IN2 16

void setup() {
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);      // Quay chiều 1
}

void loop() {
    digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);   
}
