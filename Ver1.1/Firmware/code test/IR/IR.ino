int ir_tx1 = 17, ir_rx1 = 34; // right
int ir_tx2 = 5, ir_rx2 = 39; // mid
int ir_tx3 = 23, ir_rx3 = 36; // left

int tx[3] = { ir_tx1, ir_tx2, ir_tx3};

void setup() {
  Serial.begin(9600);
  // put your setup code here, to run once:
  for(int i = 0; i < 3; i++){
    pinMode(tx[i], OUTPUT);
  }
}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.print("\tLEFT: ");
  Serial.print(getIR(ir_tx3, ir_rx3));
  Serial.print("\tMID: ");
  Serial.print(getIR(ir_tx2, ir_rx2));
  Serial.print("\tRIGHT: ");
  Serial.println(getIR(ir_tx1 , ir_rx1));
}

int getIR(int tx, int rx){
  digitalWrite(tx, HIGH);
  int rs = analogRead(rx);
  digitalWrite(tx, LOW);
  return rs;
}