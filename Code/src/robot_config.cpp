#include "../include/robot_config.h"
#include "vex.h"

using namespace vex;
MyBrain *my_brain = MyBrain::getInstance();
controller Controller = controller(primary);
inertial Inertial = inertial(PORT1);

motor Motor1 = motor(PORT2, ratio6_1, true);
motor Motor2 = motor(PORT3, ratio6_1, false);
motor Motor3 = motor(PORT4, ratio6_1, false);
motor Motor4 = motor(PORT5, ratio6_1, true);

motor Motor5 = motor(PORT6, ratio6_1, false);
motor Motor6 = motor(PORT7, ratio6_1, true);
motor Motor7 = motor(PORT8, ratio6_1, false);

