#include "autons.hpp"
#include "helpers.hpp"

//Testing
    void testingPID() {
        chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(0, 10, 5000);
        // chassis.turnToHeading(90, 1500);
        // chassis.moveToPoint(10, 10, 5000);
    }
//Blue side
    //Right
        void goRightBlue() {
            claw.move_absolute(clawPositions[1], motorVelocity(80));
            intake.move(motorVelocity(-100));
            while (toggleColor.get_hue() < 150 || toggleColor.get_hue() > 220) {}
            lift.move_absolute(600, motorVelocity(75));
            intake.brake();
            chassis.moveToPoint(0, 15.5, 1500);
            chassis.turnToHeading(90, 1000, {}, false);
            chassis.setPose(0, 15, 90);
            chassis.moveToPoint(17, 15, 1500, {}, true);
            pros::delay(1000);
            lift.move_absolute(0, motorVelocity(75));
            pros::delay(500);
            clawToggle.toggle();
        }

//Red side
    //Right
        void goRightRed() {
            claw.move_absolute(clawPositions[1], motorVelocity(80));
            intake.move(motorVelocity(-100));
            while (toggleColor.get_hue() < 150 || toggleColor.get_hue() > 220) {}   //These values are wrong.
            lift.move_absolute(600, motorVelocity(75));
            intake.brake();
            chassis.moveToPoint(0, 15.5, 1000);
            chassis.turnToHeading(90, 1000, {}, false);
            chassis.setPose(0, 15, 90);
            chassis.moveToPoint(17, 15, 1500, {}, false);
            pros::delay(250);
            lift.move_absolute(0, motorVelocity(75));
            pros::delay(500);
            clawToggle.toggle();
        }

//Skills auton
    void skillsAuton() {

    }

//Skills park auton
    void skillsParkAuton() {
        
    }