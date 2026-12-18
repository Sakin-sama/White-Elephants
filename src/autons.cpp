#include "autons.hpp"

//Testing
    void testingPID() {
        chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(0, 10, 5000);
        // chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(10, 10, 5000);
    }
//Blue side
    void goRightBlue() {
        chassis.setBrakeMode(pros::E_MOTOR_BRAKE_BRAKE);
        chassis.setPose(9, -61, 44);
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
        chassis.turnToHeading(10, 1000);
        // chassis.moveToPoint(15, -32, 2000);
        // chassis.turnToHeading(42, 1000);
        // pros::delay(200);
        // clawIntake.move(127);
        // clawRotate.move_absolute(200, 100);
        // pros::delay(500);
        // clawIntake.brake();
        // clawRotate.move_absolute(260, 100);
        // chassis.turnToHeading(150, 1000);
        // lift.move_absolute(600, 100);
        // chassis.moveToPoint(20, -40, 1000);
        // chassis.waitUntilDone();
        // lift.move_absolute(450, 100);
        // pros::delay(100);
        // clawIntake.move(-127);
        // pros::delay(150);
        // clawIntake.brake();
        // clawRotate.move_absolute(400, 200);
        // chassis.moveToPoint(10, -27, 1000, { .forwards = false });
        // chassis.turnToHeading(115, 1000);
        // chassis.moveToPoint(38.5, -38.5, 1000);
        // chassis.waitUntilDone();
        // chassis.turnToHeading(117, 1000);
        // chassis.waitUntilDone();
        // clawRotate.move_absolute(200, 200);
        // clawIntake.move(127);
        // lift.move_absolute(0, 150);
        // pros::delay(500);
        // chassis.moveToPoint(44, -44, 1000);
        // clawRotate.move_absolute(270, 100);
        // lift.move_absolute(1000, 150);
        // clawIntake.brake();
        // chassis.turnToHeading(260, 1000);
        // chassis.moveToPoint(33, -45, 1000);
        // chassis.waitUntilDone();
        // lift.move_absolute(825, 100);
        // pros::delay(100);
        // clawIntake.move(-127);
        // pros::delay(200);
        // lift.move_absolute(900, 200);
        // clawRotate.move_absolute(400, 200);
        // chassis.moveToPoint(50, -50, 1000, {.forwards = false});
    }

//Red side
    //Right
        void goRightRed() {
            // claw.move_absolute(clawPositions[1], motorVoltage(80));
            intake.move(motorVoltage(-100));
            while (toggleColor.get_hue() < 150 || toggleColor.get_hue() > 220) {}   //These values are wrong.
            lift.move_absolute(600, motorVoltage(75));
            intake.brake();
            chassis.moveToPoint(0, 15.5, 1000);
            chassis.turnToHeading(90, 1000, {}, false);
            chassis.setPose(0, 15, 90);
            chassis.moveToPoint(17, 15, 1500, {}, false);
            pros::delay(250);
            lift.move_absolute(0, motorVoltage(75));
            pros::delay(500);
            // clawToggle.toggle();
        }

//Skills auton
    void skillsAuton() {

    }

//Skills park auton
    void skillsParkAuton() {
        
    }
