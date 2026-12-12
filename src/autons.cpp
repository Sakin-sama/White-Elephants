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
            chassis.setPose(0,64.5, 180);
            claw.move_absolute(clawPositions[1]-10, motorVelocity(80));
            clawStage = 1;
            intake.move(motorVelocity(-100));
            lift.move_absolute(600, motorVelocity(75));
            pros::delay(1000);
            while (toggleColor.get_hue() < 190 || toggleColor.get_hue() > 220) {}
            // while (!(blueColorRange[0] < toggleColor.get_hue() || toggleColor.get_hue() < blueColorRange[1])) {}
            intake.brake();
            chassis.moveToPoint(0, 48, 1250);
            chassis.turnToHeading(270, 750, {}, false);
            chassis.setPose(0, 48, 90);
            chassis.moveToPoint(15, 48, 1500, {}, true);
            pros::delay(1000);
            lift.move_absolute(-10, motorVelocity(100));
            pros::delay(750);
            clawToggle.toggle();
            pros::delay(500);
            lift.move_absolute(500, motorVelocity(100));
            chassis.setPose(14.5, 48, chassis.getPose().theta);
            chassis.moveToPoint(6, 48, 1250, {.forwards = false});
            chassis.turnToHeading(31, 1000);
            chassis.moveToPose(19.9, 63.1, 39, 1500, {.minSpeed = 100}, false);
            chassis.moveToPose(20.1, 63.2, 39, 1000, {}, false);
            lift.move_absolute(70, motorVelocity(75));
            // pros::delay(1000);
        }

//Red side
    //Right
        void goRightRed() {
            chassis.setPose(0,64.5, 180);
            claw.move_absolute(clawPositions[1]-10, motorVelocity(80));
            clawStage = 1;
            intake.move(motorVelocity(-100));
            lift.move_absolute(600, motorVelocity(75));
            while (!(redColorRange[0] < toggleColor.get_hue() || toggleColor.get_hue() < redColorRange[1])) {}
            intake.brake();
            chassis.moveToPoint(0, 48, 1250);
            chassis.turnToHeading(270, 750, {}, false);
            chassis.setPose(0, 48, 90);
            chassis.moveToPoint(15, 48, 1500, {}, true);
            pros::delay(1000);
            lift.move_absolute(-10, motorVelocity(100));
            pros::delay(750);
            clawToggle.toggle();
            // pros::delay(500);
            // lift.move_absolute(500, motorVelocity(100));
            // chassis.setPose(14.5, 48, chassis.getPose().theta);
            // chassis.moveToPoint(6, 48, 1250, {.forwards = false});
            // chassis.turnToHeading(31, 1000);
            // chassis.moveToPose(19.9, 63.1, 39, 1500, {.minSpeed = 100}, false);
            // chassis.moveToPose(20.1, 63.2, 39, 1000, {}, false);
            // lift.move_absolute(70, motorVelocity(75));
            // pros::delay(1000);
        }

//Skills auton
    void skillsAuton() {

    }

//Skills park auton
    void skillsParkAuton() {
        
    }