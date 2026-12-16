#ifndef __SERIAL_H__
#define __SERIAL_H__

typedef struct{
    float speed;
    float position;
    float current;
} motor;


extern motor MotorInf;

#endif