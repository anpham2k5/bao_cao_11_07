#include <Arduino.h>
#include "ADCTouchSensor.h"

void inThangCot(float v1, float v2, float v3, float v4);

ADCTouchSensor pressure1(PA0, PA4, 150);
ADCTouchSensor pressure2(PA1, PA5, 150);
ADCTouchSensor pressure3(PA2, PA6, 150);
ADCTouchSensor pressure4(PA3, PA7, 150);

float Ref1 = 0, Ref2 = 0, Ref3 = 0, Ref4 = 0;
const unsigned int SAMPLES = 100; 
unsigned int time1=0, time2=0, time3=0, time4 =0, Time=0;

void setup() {
  Serial.begin(115200);           
  delay(2000); 

  analogReadResolution(12);       
  
  long totalRaw1 = 0, totalRaw2 = 0, totalRaw3 = 0, totalRaw4 = 0;
  for (unsigned int i = 0; i < SAMPLES; i++) {
    totalRaw1 += pressure1.readRaw1();
    totalRaw2 += pressure2.readRaw1();
    totalRaw3 += pressure3.readRaw1();
    totalRaw4 += pressure4.readRaw1();
    delayMicroseconds(100);
  }
  Ref1 = (float)totalRaw1 / SAMPLES;
  Ref2 = (float)totalRaw2 / SAMPLES;
  Ref3 = (float)totalRaw3 / SAMPLES;
  Ref4 = (float)totalRaw4 / SAMPLES;

}

void loop() {
  unsigned int startTime = micros();

  long totalRaw1 = 0, totalRaw2 = 0, totalRaw3 = 0, totalRaw4 = 0;

  for (unsigned int i = 0; i < SAMPLES; i++) {
    unsigned int st1= micros();
    totalRaw1 += pressure1.readRaw1();
    unsigned int et1=micros();
    unsigned int st2= micros();
    totalRaw2 += pressure2.readRaw1();
    unsigned int et2= micros();
    unsigned int st3= micros();
    totalRaw3 += pressure3.readRaw1();
    unsigned int et3= micros();
    unsigned int st4= micros();
    totalRaw4 += pressure4.readRaw1();
    unsigned int et4= micros();
    time1=et1-st1;
    time2=et2-st2;
    time3=et3-st3;
    time4=et4-st4;
  }

  float raw1 = (float)totalRaw1 / SAMPLES;
  float raw2 = (float)totalRaw2 / SAMPLES;
  float raw3 = (float)totalRaw3 / SAMPLES;
  float raw4 = (float)totalRaw4 / SAMPLES;
  
  float value1 = raw1 - Ref1;
  float value2 = raw2 - Ref2;
  float value3 = raw3 - Ref3;
  float value4 = raw4 - Ref4;

  unsigned int Endtime = micros();
  Time = Endtime-startTime;
  
  Serial.print(time1);
  Serial.print("       ");
  Serial.print(time2);
  Serial.print("       ");
  Serial.print(time3);
  Serial.print("       ");
  Serial.println(time4);
  Serial.println(Time);
  inThangCot(value1, value2, value3, value4);
  
  delay(1000); 
}

void inThangCot(float v1, float v2, float v3, float v4) {
  char s1[12], s2[12], s3[12], s4[12];
  char buffer[60];
  dtostrf(v1, 8, 2, s1);
  dtostrf(v2, 8, 2, s2);
  dtostrf(v3, 8, 2, s3);
  dtostrf(v4, 8, 2, s4);
  snprintf(buffer, sizeof(buffer), "%s    %s    %s    %s", s1, s2, s3, s4);
  Serial.println(buffer); 
}