#include "PIDController.h"
#include <Arduino.h>

float kp = 0.3;
float ti = 90.0;
float td = 0.0;

int errorPID[3] = {0,0,0};
int uPID[2] = {0,0};

int T = 10; // loop time

static int sat(int v, int lb, int ub) {
    if (v > ub) return ub;
    if (v < lb) return lb;
    return v;
}

static int pidAntiWindUp(int e0, int e1, int e2, int u1) {
    float Ts = T / 1000.0;
    float v = sat(u1, 0, 255) - u1;
    float u = u1 +
              kp*(e0 - e1 + Ts/ti * e0 + td/Ts * (e0 - 2*e1 + e2)) +
              (Ts/ti) * v;
    return sat(u, 0, 255);
}

int PID_Compute(int setpointRPM, float realRPM) {
    errorPID[0] = setpointRPM - realRPM;
    uPID[0]     = pidAntiWindUp(errorPID[0], errorPID[1], errorPID[2], uPID[1]);

    errorPID[2] = errorPID[1];
    errorPID[1] = errorPID[0];
    uPID[1]     = uPID[0];

    return uPID[0];
}

void PID_SetParams(float p, float i, float d) {
    kp = p;
    ti = i;
    td = d;
}
