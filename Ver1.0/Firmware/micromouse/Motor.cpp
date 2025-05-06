#include "Motor.h"
#include "Arduino.h"
#include "Sensor.h"

float kp = 0.1;
float kd = 0.03;
float ki = 0.01;
int P, I = 0, D;
int error;
int error_prev = 0;
float PID;
volatile int posi[Nmotor] = {0, 0};
int eprev[Nmotor] = {0, 0};
Motor rmotor(19, 18, 34, 35);
Motor lmotor(16, 4, 36, 39);

//To do: Change noInterrupt()
//To do: Cal avarage of both Motor to cal distance moved
void Motor::drive(int speed, int dir) {
    if (dir == 1) {
      analogWrite(in1, speed);
      digitalWrite(in2, LOW);
    } else if (dir == -1) {
      digitalWrite(in1, LOW);
      analogWrite(in2, speed);
    }
  }
void Motor::drive2(int speed) {
    analogWrite(in1, 0);
    analogWrite(in2, 0);
    
  }
void ResetEn() {
  posi[0] = 0;
  posi[1] = 0;
  P = 0; I = 0; D = 0;
  PID = 0;
  error = 0;
  error_prev = 0; //su dung de tinh PID
}
//To do: input speed
void moveOneCell(int speed) { //moveHaftCell
  //Todo: check lai gia tri minimum co the di chuyen
  int target = 180; //khoang cach nua o 
  float lspd = 100;
  float rspd = 100;
  float currentSpeed = 60;//toc do ban dau de di chuyen dc

  //resetAngle();

  ResetEn();
  //To do: reset de cho nao do hop ly
  // resetAngle();
  // mat thoi gian de di chuyen 500ms. trong khoang thoi gian nay cac cam bien gryo luon do. con cac cam bien khac thi ko do
  while((posi[0]) < target-motorOffset) {
    if(abs(posi[0]) < target-motorOffset) {
      if(currentSpeed > 65) currentSpeed -= 0.2;
      else if(currentSpeed < speed) {
        currentSpeed += 0.05;
      }
      if(currentSpeed > speed) currentSpeed = speed;
    }

    getAngle();
    resetAngle();
    error = (posi[0]-posi[1]);
    P = error;
    I = I + error;
    D = error - error_prev;
    PID = P * kp + I * ki + D * kd;
    error_prev = error;
    float angleError = 2 * angle;
    //tinh lai speed
    rspd = currentSpeed-PID + angleError;
    lspd = currentSpeed+PID - angleError;
    if (lspd > 150) lspd = 150;
    if (lspd < 0) lspd = 0;
    if (rspd > 150) rspd = 150;
    if (rspd < 0) rspd = 0;

    rmotor.drive(rspd, 1);
    lmotor.drive(lspd, 1);
    //Todo: tim cach check xem tai sao bo di thi lai loop
    Serial.print(posi[0]);
    Serial.println(" move forward");
    Serial.println(posi[1]);
    delay(1);
  }
  rmotor.drive2(0);
  lmotor.drive2(0);
}

//To do : Khi quay trong tam khong thay doi va vi tri trong ma tran ko thay doi
//Ang is angle set
void turn(float angleSet, int speed) {
  resetAngle();
  setAngle(angleSet);
  float currentSpeed = 60;
  float steps = abs(angleSet) * 1.2;
  long endPos;
  int lspd = 100;
  int rspd = 100;
  if (angleSet > 0) endPos = steps;
  else endPos = - steps - 20;
  ResetEn();

  while (abs(posi[0]) <= abs(endPos) - motorOffset) {
    Serial.print(" start turn ");
    getAngle();

    if (abs(endPos - posi[0]) < 210) {
      if (currentSpeed > 65) currentSpeed = currentSpeed - 0.2;
    } else {
      currentSpeed = currentSpeed + 0.05;
      if (currentSpeed > speed) currentSpeed = speed;
    }

    error = (abs(posi[0]) - abs(posi[1]));
    P = error;
    I = I + error;
    D = error - error_prev;

    PID = (0.08 * P) + (ki * I) + (0 * D);
    error_prev = error;
    float angleError = 2 * angle; 
    lspd = currentSpeed + PID;
    rspd = currentSpeed - PID;

    if (lspd > 150) lspd = 150;
    if (lspd < 0)   lspd = 0;
    if (rspd > 150) rspd = 150;
    if (rspd < 0)   rspd = 0;

    if (angleSet > 0) {
      lmotor.drive(lspd, 1);
      rmotor.drive(rspd, -1);
    } else if(angleSet < 0) {
      lmotor.drive(lspd, -1);
      rmotor.drive(rspd, 1);
    }
    //Todo: tim cach check xem tai sao bo di thi lai loop
     
     Serial.println("end turn");
     Serial.println(posi[1]);
     Serial.print(posi[0]);
    delay(1);
  }
  rmotor.drive2(0);
  lmotor.drive2(0);
}
void turnLeft(float angleSet) {
  angle = offset;
  while(angle >= angleSet) {
    getAngle();
    rmotor.drive(60, 1);
    lmotor.drive(60, - 1);
    delay(1);
  }
  rmotor.drive2(0);
  lmotor.drive2(0);
}
//To do: Using millis instead of digitalRead
void ReadEnR() {
  int b = digitalRead(35);
  if(b > 0)
  {
    posi[0] ++;
  } else {
    posi[0] --;
  }
}
void ReadEnL() {
  int b = digitalRead(39);
  if(b > 0) {
    posi[1] ++;
  }
  else {
    posi[1] --;
  }
}
