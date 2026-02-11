#include<iostream>
#include "PID.h"

double kP, kI, kD;
double integral = 0;
double prev_error = 0;
double integral_limit = 0;
double current;
double target_value;


void PIDController(double p, double i, double d, double limit){
    kP = p;
    kI = i;
    kD = d;
    integral_limit = limit;
}

double calculation(double error){
//            error= target_value - current;
    
    //比例项
    double proportional = kP* error;
    //积分项
    integral += error;
    if (integral>integral_limit){
        integral = integral_limit;
    }
    else if (integral<-integral_limit){
        integral = -integral_limit;
    }
    double integral_term = kI*integral;
    //微分项
    double derivative = kD*(error - prev_error);
    prev_error = error;

    
    return proportional + integral_term + derivative;

}
