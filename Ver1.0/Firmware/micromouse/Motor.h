#ifndef MOTOR_H_
#define MOTOR_H_ 

#include "Arduino.h"

class Motor {
  int in1;
  int in2;
  int enA;
  int enB;
  
public:
  Motor();
  Motor(int in1, int in2, int enB, int enA) {
    this->in1 = in1;
    this->in2 = in2;
    this->enA = enA;
    this->enB = enB;
    
  }
 
  void drive(int speed, int dir);
  void drive2(int speed) ;
};

#define Nmotor 2
#define stepPerRotation 1.2
#define motorOffset 50
extern float kp;
extern float kd;
extern float ki;
extern volatile int posi[Nmotor];
extern int eprev[Nmotor];
extern Motor rmotor;
extern Motor lmotor;
extern int P, I, D;
extern int error;
extern int error_prev;
extern float PID;

void ReadEnR();
void ReadEnL();
void moveForward();
void turn(float anlgeSet, int speed);
void ResetEn();
void moveOneCell(int speed);
void turnLeft(float setAngle);
#endif