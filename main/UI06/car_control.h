#ifndef CAR_CONTROL_H
#define CAR_CONTROL_H

#include <fstream>
#include <string>
#include <unistd.h>
#include <cmath>
#include <iostream>

class Motor {
private:
    int pwm_chip;
    int gpio_in1;
    int gpio_in2;
    void writeGPIO(int gpio_num, int value);
    void writePWM(int duty_cycle);

public:
    Motor(int chip, int pos, int neg);
    ~Motor();
    void setSpeed(int speed);
};

class MecanumCar {
private:
    Motor *motor_fl;
    Motor *motor_fr;
    Motor *motor_rl;
    Motor *motor_rr;
    double speed_cm_per_sec;
    void setAllSpeed(int fl, int fr, int rl, int rr);
    void moveForSeconds(int speed, double seconds);

public:
    MecanumCar(Motor* fl, Motor* fr, Motor* rl, Motor* rr, double speed = 35.0);
    ~MecanumCar();

    void startForward(int speed);
    void startBackward(int speed);
    void startLeftShift(int speed);
    void startRightShift(int speed);
    void startRotateLeft(int speed);
    void startRotateRight(int speed);
    void stop();

    void forward(double cm);
    void backward(double cm);
    void leftShift(double cm);
    void rightShift(double cm);
    void rotate(int deg);
};

#endif // CAR_CONTROL_H
