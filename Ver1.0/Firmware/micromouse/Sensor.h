#ifndef SENSOR_H 
#define SENSOR_H 
#include <MPU6050_tockn.h>
#include <Wire.h>
#include <Adafruit_VL53L0X.h>


#define LOX1 0x30
#define LOX2 0x31
#define LOX3 0x32

// Shutdown pins for VL53L0X (XSHUT)
#define XS_LOX1 23
#define XS_LOX2 25
#define XS_LOX3 32

// Objects for the ToF sensor
extern Adafruit_VL53L0X lox1; // 23
extern Adafruit_VL53L0X lox2; // 25
extern Adafruit_VL53L0X lox3; // 32

extern VL53L0X_RangingMeasurementData_t measure1;
extern VL53L0X_RangingMeasurementData_t measure2;
extern VL53L0X_RangingMeasurementData_t measure3;

struct Distance{
  float forward = 0, left = 0, right = 0;

};

void getAngle();

void resetAngle();

void setAngle(float angleSet);

float readMeasure(VL53L0X_RangingMeasurementData_t &measure);

void readDistance();
extern MPU6050 mpu6050;

extern float offset;
extern float angle;
extern float angle_prev;

extern Distance distance;
#endif // SENSOR_H


