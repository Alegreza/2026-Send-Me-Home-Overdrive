#include "control.h"
#include "globals.h"
#include "main.h"



void Control::opinit() {
    //controller

    controller.clear();
    leftDrive.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    rightDrive.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    
}

double Control::drive_control_map(double input) {
    if (abs(input) < 16) {
        return 0.0;
    }
    double ans;
    if (input > 0) {
        ans = (input - 16) / 111.0;
    }
    else {
        ans = (input + 16) / 111.0;
    }
    return ans;
}

void Control::cascadeControl() {
    
    cascade.move_voltage(controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2) ? 8000 
    : controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1) ? -12000
    : 0);
    
}

void Control::cascadeDrop() {
    cascade.set_brake_mode(pros::E_MOTOR_BRAKE_COAST);
}

// void Control::intakeControl() {
//     intake.move_voltage(controller.get_digital(pros::E_CONTROLLER_DIGITAL_R1) ? 12000 
//     : controller.get_digital(pros::E_CONTROLLER_DIGITAL_R2) ? -12000 
//     : 0);
// }

void Control::clawControl() {
    claw.move_voltage(controller.get_digital(pros::E_CONTROLLER_DIGITAL_L1) ? 12000 
    : controller.get_digital(pros::E_CONTROLLER_DIGITAL_L2) ? -12000 
    : 0);
}

void Control::reverse()
{
    if (controller.get_digital(pros::E_CONTROLLER_DIGITAL_B) && pros::c::millis() - reverseBuffer > (500))
    {
        reversed = !reversed;
        reverseBuffer = pros::c::millis();
    }
}

double Control::boundBy(double l, double r, double value) {
    value = fmax(l, value);
    value = fmin(r, value);
    return value;
}

void Control::tankDrive(){
    double left = Control::drive_control_map(controller.get_analog(ANALOG_LEFT_Y));
    double right = Control::drive_control_map(controller.get_analog(ANALOG_RIGHT_Y));
    /*
    if(left==0){
        DriveTrain::stopLeft();
    }
    if(right==0){
        DriveTrain::stopRight();
    }
    */
    leftDrive.move_velocity(left*600);
    rightDrive.move_velocity(right*600);
}

void Control::tankLemlibDrive() {
    // get left y and right y positions. For this control, drive speed does not scale linearly with joystick position (there is a control function)
    int leftY = controller.get_analog(ANALOG_LEFT_Y);
    int rightY = controller.get_analog(ANALOG_RIGHT_Y);

    chassis.tank(leftY, rightY);
    pros::delay(25);
}

void Control::directiontankdrive(int direction) {
    int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
    int rightY = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_Y);

    chassis.tank(direction * leftY, direction * rightY);
    pros::delay(25);
}

void Control::arcadeDrive(){

    reverse();

    double forward = Control::drive_control_map(controller.get_analog(ANALOG_LEFT_Y));
    double turn = Control::drive_control_map(controller.get_analog(ANALOG_RIGHT_X));
    double left=forward*500+turn*(300+forward*100);
    double right=forward*500-turn*(300+forward*100);
    if(left>600){
        int df=left-600;
        left=600;
        right-=df;
    }
    if(left<-600){
        int df=left+600;
        left=-600;
        right-=df;
    }
    if(right>600){
        int df=right-600;
        right=600;
        left-=df;
    }
    if(right<-600){
        int df=right+600;
        right=-600;
        left-=df;
    }

    left = Control::boundBy(-600, 600, left);
    right = Control::boundBy(-600, 600, right);

    if (forward == 0 && turn == 0) {
        // sticks centered: stop using the drivetrain's brake mode (coast/brake)
        leftDrive.brake();
        rightDrive.brake();
    } else {
        // 600 -> 12000 mV (full power)
        
        leftDrive.move_voltage((reversed ? right : left) * 20);
        rightDrive.move_voltage((reversed ? left : right) * 20);
    }

    /*
    if(turn==0&&forward==0){
        DriveTrain::stopLeft();
        DriveTrain::stopRight();

    }
    */
}

void Control::curvatureDrive() {
            // get left y and right x positions
        int leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        int rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot
        chassis.curvature(leftY, rightX);

        // delay to save resources
        pros::delay(25);
}

void Control::lemlibarcadeDrive(int direction) {
        // get left y and right x positions
        float leftY = move * controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        float rightX = controller.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);

        // move the robot
        chassis.arcade( leftY, rightX);
}

void Control::directionlemlibsinglstickarcadeDrive(int direction) {
    // get left y and right x positions
        float leftY = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
        float leftX = controller.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_X);

        // move the robot
        chassis.arcade(direction * leftY, direction * leftX);

        // delay to save resources
        pros::delay(25);
}

void Control::directionarcadeDrive(int direction) {

    double forward = direction * Control::drive_control_map(controller.get_analog(ANALOG_LEFT_Y));
    double turn = Control::drive_control_map(controller.get_analog(ANALOG_RIGHT_X));
    double left=forward*500+turn*(300+forward*100);
    double right=forward*500-turn*(300+forward*100);
    if(left>600){
        int df=left-600;
        left=600;
        right-=df;
    }
    if(left<-600){
        int df=left+600;
        left=-600;
        right-=df;
    }
    if(right>600){
        int df=right-600;
        right=600;
        left-=df;
    }
    if(right<-600){
        int df=right+600;
        right=-600;
        left-=df;
    }
    leftDrive.move_velocity(Control::boundBy(-600,600,left));
    rightDrive.move_velocity(Control::boundBy(-600,600,right));
    /*
    if(turn==0&&forward==0){
        DriveTrain::stopLeft();
        DriveTrain::stopRight();
    }
    */
}

void Control::controls() {

    


}

void Control::debug(){
    pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
    pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
    pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
}

void Control::opupdate(){
    //Control::directionarcadeDrive(move);
    //Control::lemlibarcadeDrive(move);
    //Control::tankLemlibDrive();
    //Control::directiontankdrive(move);
    //Control::directionlemlibsinglstickarcadeDrive(move);
    //Control::curvatureDrive();
    Control::arcadeDrive();
    Control::controls();
    Control::cascadeControl();
    Control::clawControl();
}
