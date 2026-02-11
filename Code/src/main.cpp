#include "main.h"


using namespace vex;
using namespace std;

competition Competition;

int main() {
    thread Tcontroller(defineController);
    Inertial.calibrate();//校准，跑这一行车不移动
    while(Inertial.isCalibrating()){
        wait(50, msec);
    }

    Competition.autonomous(autonomous);
    Competition.drivercontrol(userControl);

    
    while (true) {
        // 运行其他线程
        this_thread::sleep_for(2);
    }
}