// #include "../include/autonomous.h"
#include "autonomous.h" 
// //// 新增
#include "my-timer.h"
#include "PID.h"
#include "basic_function.h"

#include <iostream>

// //#include "basic_function.h"
#include "vex.h"



#include<cmath>



using namespace std;
using namespace vex;


double straightKp=1;
double straightKi=1;
double straightKd=1;
double turnKp=1;
double turnKi=1;
double turnKd=1;

double current_position;
double current_rotation;

double straight_target;
double turn_target;

//直线前进（远离目标时）
void move_straight1(double straight_target){
    PIDController(2, 0, 20, 100);//1.2左右，3是1的10倍左右（几乎无震荡），
    Motor1.resetPosition();
    Motor2.resetPosition();
    Motor3.resetPosition();
    Motor4.resetPosition();

    MyTimer time1;
    time1.reset();

    
    while (abs(straight_target-current_position) > 1 && time1.getTime()<800) {
        double position1=Motor1.position(vex::rotationUnits::deg);
        double position2=Motor2.position(vex::rotationUnits::deg);
        double position3=Motor3.position(vex::rotationUnits::deg);
        double position4=Motor4.position(vex::rotationUnits::deg);

        double motor_position = (- position1+position2 - position3+position4)/4;
        double current_position = (motor_position/360)*2*M_PI*8.255;
        double error_straight = straight_target - current_position;
        cout << current_position << endl;
        cout << "1: "<< position1 << endl;
        cout << "2: "<< position2 << endl;
        cout << "3: "<< position3 << endl;
        cout << "4: "<< position4 << endl;
        double output = calculation(error_straight);
        // cout << output << endl;
        Motor1.spin(directionType::fwd, -output,velocityUnits::pct);
        Motor2.spin(directionType::fwd, output,velocityUnits::pct);
        Motor3.spin(directionType::fwd, -output,velocityUnits::pct);
        Motor4.spin(directionType::fwd, output,velocityUnits::pct);
        this_thread::sleep_for(10);
    }
    double integral_term = 0;
    Motor1.stop();
    Motor2.stop();
    Motor3.stop();
    Motor4.stop();
}

//直线前进（靠近目标时）
void move_straight2(double straight_target){
    PIDController(2, 0, 20, 100);//1.2左右，3是1的10倍左右（几乎无震荡），
    Motor1.resetPosition();
    Motor2.resetPosition();
    Motor3.resetPosition();
    Motor4.resetPosition();

    MyTimer time1;
    time1.reset();

    
    while (abs(straight_target-current_position) > 1 && time1.getTime()<1000) {
        double position1=Motor1.position(vex::rotationUnits::deg);
        double position2=Motor2.position(vex::rotationUnits::deg);
        double position3=Motor3.position(vex::rotationUnits::deg);
        double position4=Motor4.position(vex::rotationUnits::deg);

        double motor_position = (- position1+position2 - position3+position4)/4;
        double current_position = (motor_position/360)*2*M_PI*8.255;
        double error_straight = straight_target - current_position;
        cout << current_position << endl;
        cout << "1: "<< position1 << endl;
        cout << "2: "<< position2 << endl;
        cout << "3: "<< position3 << endl;
        cout << "4: "<< position4 << endl;
        double output = calculation(error_straight);
        // cout << output << endl;
        Motor1.spin(directionType::fwd, -0.25*output,velocityUnits::pct);
        Motor2.spin(directionType::fwd, 0.25*output,velocityUnits::pct);
        Motor3.spin(directionType::fwd, -0.25*output,velocityUnits::pct);
        Motor4.spin(directionType::fwd, 0.25*output,velocityUnits::pct);
        this_thread::sleep_for(10);
    }
    double integral_term = 0;
    Motor1.stop();
    Motor2.stop();
    Motor3.stop();
    Motor4.stop();
}

//拿球
void get_ball(){
    //MyTimer timer;
    //timer.reset();//这个是把现在的时间设为0
    //double current_time1 = timer.getTime();
    // while (true){
    //this_thread::sleep_for()
    Motor5.spin(directionType::fwd, -50,velocityUnits::pct);
    Motor6.spin(directionType::fwd, -50,velocityUnits::pct);
    Motor7.spin(directionType::fwd, 0,velocityUnits::pct);
    this_thread::sleep_for(10);
    // }

    // Motor5.stop();
    // Motor6.stop();
    // Motor7.stop();
}

void stop_ball(){
    Motor5.stop();
    Motor6.stop();
    Motor7.stop();
    this_thread::sleep_for(10);
}


//旋转
void turn(double turn_target){
    PIDController(1, 0, 8, 100);
    Inertial.resetRotation();
    
    MyTimer time1;
    time1.reset();

    while (abs(turn_target-current_rotation) > 1 && time1.getTime()<1000){
        double current_rotation = Inertial.rotation(vex::rotationUnits::deg);
        double error_turn = turn_target - current_rotation;
        double output = calculation(error_turn);
        Motor1.spin(directionType::fwd, output,velocityUnits::pct);
        Motor2.spin(directionType::fwd, -output,velocityUnits::pct);
        Motor3.spin(directionType::fwd, -output,velocityUnits::pct);
        Motor4.spin(directionType::fwd, output,velocityUnits::pct);
        this_thread::sleep_for(10);
    }
    double integral_term = 0;
    Motor1.stop();
    Motor2.stop();
    Motor3.stop();
    Motor4.stop();
    Controller.Screen.setCursor(1,1);
    Controller.Screen.print(Inertial.rotation(vex::rotationUnits::deg));
}

//放球
void put_ball(){
    MyTimer timer;
    timer.reset();//这个是把现在的时间设为0
    double current_time2 = timer.getTime();
    while (current_time2 <1000){
    Motor5.spin(directionType::fwd, 50,velocityUnits::pct);
    Motor6.spin(directionType::fwd, 50,velocityUnits::pct);
    Motor7.spin(directionType::fwd, 50,velocityUnits::pct);
    this_thread::sleep_for(10);
    }
}

void autoTest1() {
    //抓球
    get_ball();
    move_straight1(96);//实际是理论的三倍
    turn(25);
    move_straight2(28);
    stop_ball();

    get_ball();
    turn(22);
    move_straight2(40);

    turn(-22);
    move_straight2(40);

    turn(-71);
    stop_ball();

    move_straight1(100);
    Motor5.spin(directionType::fwd, 70,velocityUnits::pct);
    Motor6.spin(directionType::fwd, 70,velocityUnits::pct);//低轨道

    MyTimer timer1;
    while(timer1.getTime()<5000)
    {
        move_straight2(20);
        move_straight2(-20);
    }
    MyTimer timer2;
    while(timer2.getTime()<3000)
    {
        move_straight2(20);
        move_straight2(-20);
    }







    // move_straight1(-210);
    // turn(45);
    // move_straight1(100);



    //turn(1);//抓第二个球
    //turn(1);//抓第三个球
    //move_straight(1);//走到轨道
    //turn(1);//转到接轨
    //put_ball();
    }

void autoTest2() {
//抓球
    get_ball();
    move_straight1(96);//实际是理论的三倍
    turn(-25);
    move_straight2(28);
    stop_ball();

    get_ball();
    turn(-22);
    move_straight2(40);

    turn(22);
    move_straight2(40);
    this_thread::sleep_for(10);
    stop_ball();

    turn(71);
    move_straight1(80);
    move_straight2(15);
    // MyTimer timer0;
    // while(timer0.getTime()<250)
    // {
    //     Motor5.spin(directionType::fwd, 50,velocityUnits::pct);
    //     Motor6.spin(directionType::fwd, 50,velocityUnits::pct);//中轨道
    // }
    // Motor5.spin(directionType::fwd, -50,velocityUnits::pct);
    // Motor6.spin(directionType::fwd, -50,velocityUnits::pct);//中轨道
    // Motor7.spin(directionType::fwd, -100,velocityUnits::pct);
    // MyTimer timer1;
    // while(timer1.getTime()<5000)
    // {
    //     move_straight2(20);
    //     move_straight2(-20);
    // }
    // MyTimer timer2;
    // while(timer2.getTime()<3000)
    // {
    //     move_straight2(20);
    //     move_straight2(-20);
    // }





    // move_straight1(-210);
    // turn(45);
    // move_straight1(100);



    //turn(1);//抓第二个球
    //turn(1);//抓第三个球
    //move_straight(1);//走到轨道
    //turn(1);//转到接轨
    //put_ball();
}




void autonomous() {
    cout << "Entering autonomous" << endl;
    robot_operation_mode = RobotOperationMode::AUTO;
    MyTimer auto_timer;

    // 下面写自动函数名
    autoTest1();//右侧打低轨道
    // autoTest2();//左侧打中轨道

    cout << "AUTONOMOUS end: " << auto_timer.getTime() << endl;

    // 路线结束后不要退出自动函数
    while (true) {
        this_thread::sleep_for(10);
    }
}