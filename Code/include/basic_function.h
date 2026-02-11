#ifndef BASIC_FUNCTIONS_H_
#define BASIC_FUNCTIONS_H_
#include "robot_config.h"

//底盘四个电机
void moveMotor1(double percent);//左前轮
void moveMotor2(double percent);//左后轮
void moveMotor3(double percent);//右前轮
void moveMotor4(double percent);//右后轮

//5，6传送带电机，7放球电机
void moveMotor5(double percent);
void moveMotor6(double percent);
void moveMotor7(double percent);

void move_straight1(double straight_target);
void move_straight2(double straight_target);
void turn(double turn_target);

void get_ball();
void put_ball();

void stop_ball();
//void distance();

#endif