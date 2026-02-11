#include "../include/usercontrol.h"
#include "autonomous.h"

#include <iostream>
using namespace vex;
using namespace std;

//void Motor5Control() {  
  // 电机控制示例代码，仅作参考
//    if(R1) {
//        Motor5.spin(directionType::fwd, 100,velocityUnits::pct);
//    }
//    else if(R2){
//        Motor5.spin(directionType::fwd, -100,velocityUnits::pct);
//    }
//    else{
//        Motor5.spin(directionType::fwd, 0,velocityUnits::pct); 
//    }
//}

void stop_car(){
    if(DOWN){
        Motor1.stop();
        Motor2.stop();
        Motor3.stop();
        Motor4.stop();
}
}

void BaseControl(){
    //前后
    int axis3 = Controller.Axis3.position();
    Motor1.spin(directionType::fwd, axis3,velocityUnits::pct);
    Motor2.spin(directionType::fwd, -axis3,velocityUnits::pct);
    Motor3.spin(directionType::fwd, -axis3,velocityUnits::pct);
    Motor4.spin(directionType::fwd, axis3,velocityUnits::pct);
    //左右
    int axis1=Controller.Axis1.position();
    axis1 = 0.0001*axis1*axis1*axis1;
    Motor1.spin(directionType::fwd, 0.75*(axis1-axis3),velocityUnits::pct);
    Motor2.spin(directionType::fwd,0.75*(-axis1+axis3),velocityUnits::pct);
    Motor3.spin(directionType::fwd, 0.75*(-axis1-axis3),velocityUnits::pct);
    Motor4.spin(directionType::fwd, 0.75*(axis1+axis3),velocityUnits::pct);
    this_thread::sleep_for(10);
}


void MotorControl() 
{
        //R1收球
        if(R2) {
        Motor5.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor6.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor7.spin(directionType::fwd, 0,velocityUnits::pct);
    }
        //R2高轨道
        else if(R1){
        Motor5.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor6.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor7.spin(directionType::fwd, 100,velocityUnits::pct);
    }
        //L1中轨道
        else if(L1){
        Motor5.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor6.spin(directionType::fwd, -100,velocityUnits::pct);
        Motor7.spin(directionType::fwd, -80,velocityUnits::pct);
    }
        //L2低轨道
        else if(L2){
        Motor5.spin(directionType::fwd, 100,velocityUnits::pct);
        Motor6.spin(directionType::fwd, 100,velocityUnits::pct);
        Motor7.spin(directionType::fwd, 80,velocityUnits::pct);

    }

    //单独转胶轮（motor 7）
        else if(X){
        Motor5.spin(directionType::fwd, 0,velocityUnits::pct);
        Motor6.spin(directionType::fwd, 0,velocityUnits::pct);
        Motor7.spin(directionType::fwd, 100,velocityUnits::pct);
    }
        else if(B){
        Motor5.spin(directionType::fwd, 0,velocityUnits::pct);
        Motor6.spin(directionType::fwd, 0,velocityUnits::pct);
        Motor7.spin(directionType::fwd, -100,velocityUnits::pct);
    }
        else if(press_Y){
            press_Y=false;
            autonomous();
        }//比赛的时候注释掉这一整个else if

        else{
        Motor5.stop(brake);
        Motor6.stop(brake);
        Motor7.stop(brake);
        }


}

void test_move(){
    if(press_UP){
        press_UP = false;
        move_straight1(140);
    }
}

void test_turn(){
    if(press_DOWN){
        press_DOWN = false;
        turn(90);
    }
}



void allDeviceControl() {
    // 在这里添加对所有设备的控制代码
    // 例如，控制电机、传感器等
    BaseControl();
    stop_car();
    MotorControl();
    test_move();
    test_turn();
    //inertial();
}

void userControl() {
    // 用户控制代码
    while (true) {
        if (auto_func_reg == COMPETITION){
            cout<<"User Control"<<endl;
            robot_operation_mode = RobotOperationMode::USER_CONTROL;
        }
        allDeviceControl();
        this_thread::sleep_for(2); // 避免占用过多CPU资源
    }
}