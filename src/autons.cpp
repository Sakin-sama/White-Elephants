#include "autons.hpp"
#include "globals.hpp"
#include "lemlib/chassis/chassis.hpp"

//Testing
    void testingPID() {
        chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(0, 10, 5000);
        // chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(10, 10, 5000);
    }
    void testing() {
        chassis.setPose(0, -63, 0);
        chassis.moveToPose(0, -32, 45, 1500, { .horizontalDrift = 2, .lead = 0.3, .minSpeed = 75, .earlyExitRange = 4 });
        chassis.moveToPose(24, -24, 90, 5000, { .horizontalDrift = 2, .lead = 0.5 });
    }
//Blue side
    void goRightBlue3Pin() {
        //Sets up everything
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
        chassis.setPose(10, -61, 45);
        clawRotate.move_absolute(265, 200);
        //Toggles
        intake.move(-127);
        pros::delay(550);
        intake.brake();
        //Drops first cone
        chassis.moveToPoint(18, -53, 1000);
        clawIntake.move(127);
        chassis.waitUntilDone();
        clawIntake.move(-127);
        pros::delay(200);
        clawRotate.move_absolute(400, 200);
        //Moves back and goes to second cone
        chassis.moveToPoint(7, -61, 1000, { .forwards = false });
        chassis.waitUntilDone();
        chassis.turnToHeading(7, 1000);
        chassis.moveToPoint(15, -32, 2000);
        chassis.turnToHeading(42, 1000);
        pros::delay(200);
        clawIntake.move(127);
        clawRotate.move_absolute(200, 100);
        pros::delay(500);
        clawIntake.brake();
        clawRotate.move_absolute(265, 100);
        //Stacks second cone
        chassis.turnToHeading(150, 1000);
        lift.move_absolute(650, 100);
        chassis.moveToPoint(20, -40, 1000);
        chassis.waitUntilDone();
        lift.move_absolute(450, 100);
        pros::delay(100);
        clawIntake.move(-127);
        pros::delay(200);
        clawIntake.brake();
        clawRotate.move_absolute(400, 200);
        //Moves back and goes to third cone
        chassis.moveToPoint(10, -27, 1000, { .forwards = false });
        chassis.turnToHeading(110, 1000);
        chassis.moveToPoint(38.5, -38.5, 1000);
        chassis.waitUntilDone();
        chassis.turnToHeading(117, 1000);
        chassis.waitUntilDone();
        clawRotate.move_absolute(200, 200);
        clawIntake.move(127);
        lift.move_absolute(0, 150);
        pros::delay(500);
        chassis.moveToPoint(44, -44, 1000);
        clawRotate.move_absolute(270, 100);
        lift.move_absolute(1000, 150);
        clawIntake.brake();
        //Stacks third cone
        chassis.turnToHeading(260, 1000);
        chassis.moveToPoint(33, -45, 1000);
        chassis.waitUntilDone();
        lift.move_absolute(825, 100);
        pros::delay(100);
        clawIntake.move(-127);
        pros::delay(200);
        lift.move_absolute(1000, 200);
        clawRotate.move_absolute(500, 200);
        pros::delay(200);
        chassis.moveToPoint(50, -50, 1000, { .forwards = false });
    }

    void goRightBlue2Pin() {
        //Sets up everything
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
        chassis.setPose(-6.1, 60.35, 226);
        clawRotate.move_absolute(280, 200);
        clawIntake.move(127);
        //Toggles
        intake.move(-127);
        pros::delay(650);
        clawIntake.brake();
        intake.brake();
        //Score first pin
        chassis.moveToPoint(-14.8, 53.3, 1250,{.minSpeed = 30}, false);
        clawIntake.move(-127);
        pros::delay(250);
        lift.move_absolute(450, 200);
        chassis.moveToPoint(-8, 54, 1000, {.forwards = false, .minSpeed = 50});
        chassis.swingToHeading(190, DriveSide::RIGHT, 1000, {.minSpeed = 20});
        chassis.moveToPoint(-12.7, 30, 1500);
        chassis.turnToHeading(236, 250, {.minSpeed = 50});
        chassis.moveToPose(-14.9, 27.5, 236, 1000, {}, false);
        lift.move_absolute(0, 200);
        clawRotate.move_absolute(265, 200);
        clawIntake.move(127);
        pros::delay(500);
        lift.move_absolute(500, 200);
        chassis.moveToPoint(-22, 21.6, 500, {.minSpeed = 45});
        chassis.turnToHeading(355, 750, {.maxSpeed = 75});
        chassis.moveToPoint(-23.7, 28, 3000, {.minSpeed = 90});
        // pros::delay(1500);
        // lift.move_absolute(250, 200);
        // clawIntake.move(-127);
        // pros::delay(750);
        // lift.move_absolute(750, 200);
        // pros::delay(1000);
    }

    void goRightBlue1Pin() {
        //Sets up everything
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
        chassis.setPose(-6.1, 60.35, 226);
        clawRotate.move_absolute(275, 200);
        clawIntake.move(127);
        //Toggles
        intake.move(-127);
        pros::delay(550);
        clawIntake.brake();
        intake.brake();
        //Score first pin
        chassis.moveToPoint(-14.8, 53.3, 1250,{.minSpeed = 30}, false);
        clawIntake.move(-127);
        pros::delay(350);
        clawIntake.brake();
    }


//Red side
    void goRightRed() {
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
        chassis.setPose(10, -61, 45);
        clawRotate.move_absolute(260, 200);
        intake.move(-127);
        pros::delay(550);
        intake.brake();
        chassis.moveToPoint(18, -53, 1000);
        clawIntake.move(127);
        chassis.waitUntilDone();
        clawIntake.move(-127);
        pros::delay(150);
        clawIntake.brake();
        clawRotate.move_absolute(400, 200);
        chassis.moveToPoint(9, -60, 1000, { .forwards = false });
        chassis.waitUntilDone();
        chassis.turnToHeading(10, 1000);
        chassis.moveToPoint(15, -32, 2000);
        chassis.turnToHeading(42, 1000);
        pros::delay(200);
        clawIntake.move(127);
        clawRotate.move_absolute(200, 100);
        pros::delay(500);
        clawIntake.brake();
        clawRotate.move_absolute(260, 100);
        chassis.turnToHeading(150, 1000);
        lift.move_absolute(600, 100);
        chassis.moveToPoint(20, -40, 1000);
        chassis.waitUntilDone();
        lift.move_absolute(450, 100);
        pros::delay(100);
        clawIntake.move(-127);
        pros::delay(150);
        clawIntake.brake();
        clawRotate.move_absolute(400, 200);
        chassis.moveToPoint(10, -27, 1000, { .forwards = false });
        chassis.turnToHeading(115, 1000);
        chassis.moveToPoint(38.5, -38.5, 1000);
        chassis.waitUntilDone();
        chassis.turnToHeading(117, 1000);
        chassis.waitUntilDone();
        clawRotate.move_absolute(200, 200);
        clawIntake.move(127);
        lift.move_absolute(0, 150);
        pros::delay(500);
        chassis.moveToPoint(44, -44, 1000);
        clawRotate.move_absolute(270, 100);
        lift.move_absolute(1000, 150);
        clawIntake.brake();
        chassis.turnToHeading(260, 1000);
        chassis.moveToPoint(33, -45, 1000);
        chassis.waitUntilDone();
        lift.move_absolute(825, 100);
        pros::delay(100);
        clawIntake.move(-127);
        pros::delay(200);
        lift.move_absolute(900, 200);
        clawRotate.move_absolute(400, 200);
        chassis.moveToPoint(50, -50, 1000, { .forwards = false });
    }

//Skills auton
    void skillsAuton() {

    }

//Skills park auton
    void skillsParkAuton() {
        
    }
