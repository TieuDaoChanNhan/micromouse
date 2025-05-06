int led_left = 27;
int led_right = 14;
void setup() {
  // put your setup code here, to run once:
  pinMode(led_left,OUTPUT);
  pinMode(led_right,OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  digitalWrite(led_left,HIGH);
  digitalWrite(led_right,HIGH);
  delay(1000);
  digitalWrite(led_left,LOW);
  digitalWrite(led_right,LOW);
  delay(1000);
}
