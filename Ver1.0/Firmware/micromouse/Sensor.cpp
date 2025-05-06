//\#include <MPU6050_tockn.h>
#include "Sensor.h"

//include <Wire.h>

VL53L0X_RangingMeasurementData_t measure1;
VL53L0X_RangingMeasurementData_t measure2;
VL53L0X_RangingMeasurementData_t measure3;

MPU6050 mpu6050(Wire);
//To do: doc gia tri 10 lan xong sap xep tu thap->cao
//To do: cat 20 va 80 %  ngoai cung lay trung binh tat ca diem o giua 

Distance distance;
Adafruit_VL53L0X lox1 = Adafruit_VL53L0X(); //left
Adafruit_VL53L0X lox2 = Adafruit_VL53L0X(); //right
Adafruit_VL53L0X lox3 = Adafruit_VL53L0X(); //front

float angle = 0;
float offset = 0;
float angle_prev = 0;

void getAngle(){
  const int sampleCount = 10;
  float ret = 0;
  for(int i = 0; i < sampleCount; i++) {
      mpu6050.update();
      ret += mpu6050.getAngleZ();
  }
  angle = ret / sampleCount - offset;
}


void resetAngle() { // Dua angle ve 0
  if(angle - angle_prev >= 1) {
    offset++;
    angle_prev = angle;
  }
}

void setAngle(float angleSet) {
  offset += angleSet;
}

float readMeasure(VL53L0X_RangingMeasurementData_t &measure){
  if (measure.RangeStatus != 4) {   // if not out of range
    return measure.RangeMilliMeter;
  } else {
    return 100000.0;
  }
}

void readDistance() {
  lox1.rangingTest(&measure1, false); // pass in 'true' to get data print
  lox2.rangingTest(&measure2, false);
  lox3.rangingTest(&measure3, false);
  distance.forward = readMeasure(measure3);
  distance.left = readMeasure(measure1);
  distance.right = readMeasure(measure2);
}