#ifndef _PID_H
#define _PID_H

float Angle_PD(float roll, float gyrox);
float Speed_PI(int Encoder_A, int Encoder_B);
int Speed_PI_Max(int encoder_left, int encoder_right, int movement);
float Turn_PD(float yaw, float gyroz);

#endif
