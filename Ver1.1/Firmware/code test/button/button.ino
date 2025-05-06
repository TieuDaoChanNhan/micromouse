int lbutton = 12;
int rbutton = 14;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(lbutton, INPUT_PULLUP);
  pinMode(rbutton, INPUT_PULLUP);
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("\tLEFT: ");
  Serial.print(digitalRead(lbutton));
  Serial.print("\tRIGHT: ");
  Serial.println(digitalRead(rbutton));
}
