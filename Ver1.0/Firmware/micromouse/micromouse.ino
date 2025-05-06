#include "Motor.h"
#include "Sensor.h"
#include <Wire.h>
#include "floodfill.h"
#include <random>

void initLOX(){
  //Laser
  pinMode(XS_LOX1, OUTPUT);
  pinMode(XS_LOX2, OUTPUT);
  pinMode(XS_LOX3, OUTPUT);
  digitalWrite(XS_LOX1, LOW);
  digitalWrite(XS_LOX2, LOW);
  digitalWrite(XS_LOX3, LOW);
  delay(10);
  digitalWrite(XS_LOX1, HIGH);
  digitalWrite(XS_LOX2, HIGH);
  digitalWrite(XS_LOX3, HIGH);

  // Activate L0X1 and reset other sensors
  digitalWrite(XS_LOX1, HIGH);
  digitalWrite(XS_LOX2, LOW);
  digitalWrite(XS_LOX3, LOW);

  if (!lox1.begin(LOX1)) {
    Serial.println(F("Failed to boot LOX1 VL53L0X"));
    while (1);
  }

  digitalWrite(XS_LOX2, HIGH);
  delay(10);

  if (!lox2.begin(LOX2)) {
    Serial.println(F("Failed to boot LOX2 VL53L0X"));
    while (1);
  }
  // Initialize LOX3
  digitalWrite(XS_LOX3, HIGH);
  delay(10);

  if (!lox3.begin(LOX3)) {
    Serial.println(F("Failed to boot LOX3 VL53L0X"));
    while (1);
  }
  
  lox1.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_DEFAULT);
  lox2.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_DEFAULT);
  lox3.configSensor(Adafruit_VL53L0X::VL53L0X_SENSE_DEFAULT);
}

void setup() {
  
  Serial.begin(115200);

  // while(!Serial) delay(1);

  Wire.begin();
  mpu6050.begin();
  mpu6050.setGyroOffsets(-3.16, 1.19, -1.36);

  //right motor
  pinMode(35, INPUT);
  pinMode(34, INPUT);
  pinMode(18, OUTPUT);
  pinMode(19, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(34), ReadEnR, RISING);

  //left motor
  pinMode(39, INPUT);
  pinMode(36, INPUT);
  pinMode(4, OUTPUT);
  pinMode(16, OUTPUT);
  attachInterrupt(digitalPinToInterrupt(36), ReadEnL, RISING);

  initLOX();

  algo.initFloodfill();

  /* while(abs(angle) < 1) {
    getAngle();
  }
  Serial.print(millis()); */
  //moveOneCell(100);
  //rmotor.drive2(0);
  //lmotor.drive2(0);
  
}
// Time to angle error = 1 is_ 33 seconds
int timeprev = 0;
int prev = 0;

void loop() {
  //test();
  //delay(10000);

  //moveOneCell(100);
  //readDistance();
  //Serial.println(distance.forward);

  //control();
  //moveOneCell(100);
  //delay(10);


  
  moveOneCell(100);delay(500);
  Serial.println(angle);
  Serial.println("main loop here");
}
void test() {
  moveOneCell(100);
  delay(500);
  moveOneCell(100);
  delay(500);
  turn(90, 100);delay(500);
  moveOneCell(100);delay(500);
  moveOneCell(100);delay(500);
  turn(-90, 100);delay(500);
  moveOneCell(100);delay(500);
  moveOneCell(100);delay(500);
}
void control() {

  getAngle(); /// co the bo

  readDistance();
  u8 dir_previous = algo.m_dir;
  u8 forward_blocked = distance.forward < 160;
  u8 left_blocked = distance.left < 160;
  u8 right_blocked = distance.right < 160;

  u8 command = algo.getNextCommand(forward_blocked, left_blocked, right_blocked);
  if (0 <= command && command <= 3){
    algo.doCommand(command);
  }

  //int command = std::rand()%4;

  if (command == 0){
    moveOneCell(100);
    delay(10);
    moveOneCell(100);
    delay(10);
  }
  if (command == 1){
    turn(-90,100);
    delay(10);
    moveOneCell(100);
    delay(10);
    moveOneCell(100);
    delay(10);
  }
  if (command == 2){
    turn(180,100);
    delay(10);
    moveOneCell(100);
    delay(10);
  }
  if (command == 3){
    turn(90,100);
    delay(10);
    moveOneCell(100);
    delay(10);
  }

  Serial.println(command);
}