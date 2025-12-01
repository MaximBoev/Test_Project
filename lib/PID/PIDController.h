#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

int PID_Compute(int setpointRPM, float realRPM);
void PID_SetParams(float p, float i, float d);

extern float kp, ti, td;
extern int T;

#endif
