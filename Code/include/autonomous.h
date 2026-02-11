#ifndef AUTONOMOUS_H_
#define AUTONOMOUS_H_

#include <iostream>

#include "basic_function.h"
#include "vex.h"

void move_straight1(double straight_target);
void move_straight2(double straight_target);
void turn(double turn_target);

void get_ball();
void put_ball();

void stop_ball();

void autoTest(); // 自动函数
void autonomous();

#endif