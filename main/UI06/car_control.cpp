#include "car_control.h"
#include <fstream>
#include <string>
#include <unistd.h>
#include <cmath>
#include <iostream>
#include <cstring>

void Motor::writeGPIO(int gpio_num, int value) {
    std::string path = "/sys/class/gpio/gpio" + std::to_string(gpio_num) + "/value";
    std::ofstream file(path);
    if (file.is_open()) {
        file << value;
        file.close();
    } else {
        std::cerr << "GPIO 写入失败: " << gpio_num << std::endl;
    }
}

void Motor::writePWM(int duty_cycle) {
    std::string path = "/sys/class/pwm/pwmchip" + std::to_string(pwm_chip) + "/pwm0/duty_cycle";
    std::ofstream file(path);
    if (file.is_open()) {
        file << duty_cycle;
        file.close();
    } else {
        std::cerr << "PWM 写入失败: chip" << pwm_chip << std::endl;
    }
}

Motor::Motor(int chip, int pos, int neg)
    : pwm_chip(chip), gpio_in1(pos), gpio_in2(neg) {

    std::ofstream exp("/sys/class/gpio/export");
    exp << pos; exp.close();
    exp.open("/sys/class/gpio/export");
    exp << neg; exp.close();

    std::string dir1 = "/sys/class/gpio/gpio" + std::to_string(pos) + "/direction";
    std::ofstream d1(dir1); d1 << "out"; d1.close();
    std::string dir2 = "/sys/class/gpio/gpio" + std::to_string(neg) + "/direction";
    std::ofstream d2(dir2); d2 << "out"; d2.close();

    std::string export_pwm = "/sys/class/pwm/pwmchip" + std::to_string(chip) + "/export";
    std::ofstream ep(export_pwm); ep << 0; ep.close();

    std::string period_path = "/sys/class/pwm/pwmchip" + std::to_string(chip) + "/pwm0/period";
    std::ofstream pf(period_path); pf << 20000000; pf.close();

    std::string enable_path = "/sys/class/pwm/pwmchip" + std::to_string(chip) + "/pwm0/enable";
    std::ofstream ef(enable_path); ef << 1; ef.close();

    writeGPIO(pos, 0);
    writeGPIO(neg, 0);
    writePWM(0);

    std::cout << "电机初始化完成: chip" << chip << ", GPIO" << pos << "/" << neg << std::endl;
}

Motor::~Motor() {
    setSpeed(0);
}

void Motor::setSpeed(int speed) {
    int abs_speed = std::abs(speed);
    int period =2000000 ;
    int duty = (abs_speed * period) / 100;
    if ( duty > period * 0.9) {
         duty = period * 0.9;}

    if (speed > 0) {
        writeGPIO(gpio_in1, 1);
        writeGPIO(gpio_in2, 0);
    } else if (speed < 0) {
        writeGPIO(gpio_in1, 0);
        writeGPIO(gpio_in2, 1);
    } else {
        writeGPIO(gpio_in1, 0);
        writeGPIO(gpio_in2, 0);
        duty = 0;
    }
    writePWM(duty);
}

MecanumCar::MecanumCar(Motor* fl, Motor* fr, Motor* rl, Motor* rr, double speed)
    : motor_fl(fl), motor_fr(fr), motor_rl(rl), motor_rr(rr), speed_cm_per_sec(speed) {
    std::cout << "小车已创建，标定速度: " << speed << " cm/s" << std::endl;
}

MecanumCar::~MecanumCar() {
    stop();
    delete motor_fl;
    delete motor_fr;
    delete motor_rl;
    delete motor_rr;
}

void MecanumCar::setAllSpeed(int fl, int fr, int rl, int rr) {
    motor_fl->setSpeed(fl);
    motor_fr->setSpeed(fr);
    motor_rl->setSpeed(rl);
    motor_rr->setSpeed(rr);
}

void MecanumCar::moveForSeconds(int speed, double seconds) {
    setAllSpeed(speed, speed, speed, speed);
    usleep(static_cast<useconds_t>(seconds * 1000000));
    setAllSpeed(0, 0, 0, 0);
}

void MecanumCar::startForward(int speed) {
    setAllSpeed(speed, speed, speed, speed);
}

void MecanumCar::startBackward(int speed) {
    setAllSpeed(-speed, -speed, -speed, -speed);
}

void MecanumCar::startLeftShift(int speed) {
    setAllSpeed(-speed, speed, speed, -speed);
}

void MecanumCar::startRightShift(int speed) {
    setAllSpeed(speed, -speed, -speed, speed);
}

void MecanumCar::startRotateLeft(int speed) {
    setAllSpeed(-speed, speed, -speed, speed);
}

void MecanumCar::startRotateRight(int speed) {
    setAllSpeed(speed, -speed, speed, -speed);
}

void MecanumCar::stop() {
    setAllSpeed(0, 0, 0, 0);
}

void MecanumCar::forward(double cm) {
    double seconds = cm / speed_cm_per_sec;
    std::cout << "前进 " << cm << " cm，约 " << seconds << " 秒" << std::endl;
    moveForSeconds(50, seconds);
}

void MecanumCar::backward(double cm) {
    double seconds = cm / speed_cm_per_sec;
    std::cout << "后退 " << cm << " cm，约 " << seconds << " 秒" << std::endl;
    moveForSeconds(-70, seconds);
}

void MecanumCar::leftShift(double cm) {
    double seconds = cm / speed_cm_per_sec;
    std::cout << "左平移 " << cm << " cm，约 " << seconds << " 秒" << std::endl;
    setAllSpeed(-70, 70, 70, -70);
    usleep(static_cast<useconds_t>(seconds * 1000000));
    setAllSpeed(0, 0, 0, 0);
}

void MecanumCar::rightShift(double cm) {
    double seconds = cm / speed_cm_per_sec;
    std::cout << "右平移 " << cm << " cm，约 " << seconds << " 秒" << std::endl;
    setAllSpeed(70, -70, -70, 70);
    usleep(static_cast<useconds_t>(seconds * 1000000));
    setAllSpeed(0, 0, 0, 0);
}

void MecanumCar::rotate(int deg) {
    double seconds = std::abs(deg) / 180.0;
    std::cout << "旋转 " << deg << " 度，约 " << seconds << " 秒" << std::endl;
    if (deg > 0) {
        setAllSpeed(70, -70, 70, -70);
    } else {
        setAllSpeed(-70, 70, -70, 70);
    }
    usleep(static_cast<useconds_t>(seconds * 1000000));
    setAllSpeed(0, 0, 0, 0);
}
