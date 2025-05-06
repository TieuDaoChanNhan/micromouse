
int in1 = 4, in2 = 16, in3 = 18, in4 = 19;
int ena_m1 = 25, enb_m1 = 33;
int ena_m2 = 35, enb_m2 = 32;
void setup() {
  // put your setup code here, to run once:
  Serial.begin(9600);
  pinMode(ena_m1, INPUT);
  pinMode(ena_m2, INPUT);
  pinMode(enb_m1, INPUT);
  pinMode(enb_m2, INPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(in3, OUTPUT);
  pinMode(in4, OUTPUT);
}

void loop() {
  // put your main code here, to run repeatedly:
  testMotor(in1, in2,in3,in4);
}
void testMotor(int in1, int in2, int in3, int in4){
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);
  delay(2000);
  digitalWrite(in3, HIGH);
  digitalWrite(in4, HIGH);
  delay(2000);
  digitalWrite(in2, LOW);
  digitalWrite(in1, LOW);
  delay(2000);
  digitalWrite(in4, HIGH);
  digitalWrite(in3, LOW);
  delay(2000);
}
