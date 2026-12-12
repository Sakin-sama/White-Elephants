#include "main.h"
#include "helpers.hpp"
#include "autonSelector.hpp"
#include "pros/misc.h"

/**
 * Runs initialization code. This occurs as soon as the program is started.
 *
 * All other competition modes are blocked by initialize; it is recommended
 * to keep execution time for this mode under a few seconds.
 */
void initialize() {
	chassis.calibrate(); // calibrate the chassis. This will calibrate the IMU and reset the odometry to 0,0,0
	pros::lcd::initialize(); // initialize brain screen
	// the default rate is 50. however, if you need to change the rate, you
	// can do the following.
	// lemlib::bufferedStdout().setRate(...);
	// If you use bluetooth or a wired connection, you will want to have a rate of 10ms

	// for more information on how the formatting for the loggers
	// works, refer to the fmtlib docs

	//Auton selection
	//   autonSelector({
    //     .moveSelectionUp = pros::E_CONTROLLER_DIGITAL_UP,
    //     .moveSelectionDown = pros::E_CONTROLLER_DIGITAL_DOWN
    //   });

	// thread to for brain screen and position logging
	pros::Task screenTask([&]() {
		while (true) {
			// print robot location to the brain screen
			pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
			pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
			pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			pros::lcd::print(3, "driveSpeedMultiplier: %f", currentDriveSpeedMultiplier); // what speed is the drivetrain running at
            pros::lcd::print(4, "claw: %f", claw.get_position()); // what is the position of the claw
            pros::lcd::print(5, "lift: %f", lift.get_position()); // what is the position of the lift
			// log position telemetry
			lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
			// delay to save resources
			pros::delay(50);
		}
	});

	lift.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
    claw.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
	lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    claw.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
	lift.tare_position();
    claw.tare_position();
	lift.set_zero_position(0);
    claw.set_zero_position(0);
	
	//MVlib logger - straight from documentation example. See https://github.com/lewispinstein-hue/MotionView/blob/main/MVLib/README.md
	//   auto& logger = mvlib::Logger::getInstance();
	//   logger.setBuildDate(__DATE__);
	//
	//   // Attach your odom
	//   mvlib::setOdom(&chassis);
	//   // Needed for accurate speed telemetry
	//   logger.setRobot({
	//     .leftDrivetrain = &intakeLeft,
	//     .rightDrivetrain = &intakeRight
	//   });
	//
	//   logger.start();

}

/**
 * Runs while the robot is disabled
 */
void disabled() {

}

/**
 * runs after initialize if the robot is connected to field control
 */
void competition_initialize() {

}

// get a path used for pure pursuit
// this needs to be put outside a function
ASSET(example_txt); // '.' replaced with "_" to make c++ happy

/**
 * Runs during auto
 *
 * This is an example autonomous routine which demonstrates a lot of the features LemLib has to offer
 */
void autonomous() {
    //Needs to be removed ASAP
    chassis.setPose(0,64.5, 180);
    claw.move_absolute(clawPositions[1]-10, motorVelocity(80));
    clawStage = 1;
    intake.move(motorVelocity(-100));
    lift.move_absolute(600, motorVelocity(75));
    pros::delay(700);
    intake.brake();
    chassis.moveToPoint(0, 46, 1250);
    chassis.turnToHeading(270, 750, {}, false);
    chassis.setPose(0, 48, 90);
    chassis.moveToPoint(15, 48, 1500, {}, true);
    pros::delay(1000);
    lift.move_absolute(-10, motorVelocity(100));
    pros::delay(750);
    clawToggle.toggle();
    // if (autonFunctions != nullptr && (*autonFunctions)[autonSelection + autonSelectionScrollAmount] != nullptr) {
	//     (*autonFunctions)[autonSelection + autonSelectionScrollAmount]();
    // }
}

/**
 * Runs in driver control
 */
void opcontrol() {
  //Temporary code
    // if (autonFunctions != nullptr && (*autonFunctions)[autonSelection + autonSelectionScrollAmount] != nullptr) {
	//     (*autonFunctions)[autonSelection + autonSelectionScrollAmount]();
    // }
  //Permanent code
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	//All of the robot controls
	pros::Task robotControl([&] {
	  while (true) {
		motorControls(
            {
                //Controls options for motors
                //remove entire line for no control of said motor
                .intakeForward = pros::E_CONTROLLER_DIGITAL_B,
                .intakeBackward = pros::E_CONTROLLER_DIGITAL_A,
                .liftUp = pros::E_CONTROLLER_DIGITAL_R1,
                .liftDown = pros::E_CONTROLLER_DIGITAL_R2,
                .clawUp = pros::E_CONTROLLER_DIGITAL_UP,
                .clawDown = pros::E_CONTROLLER_DIGITAL_DOWN
		    },
        {
                //Speed options for the motors
                //remove entire line for default speed of 100% for said motor
                .intakeSpeed = motorVelocity(100),
                .liftSpeed = motorVelocity(80),
                .clawSpeed = motorVelocity(70)
		    }
        );

		pneumaticControls( 
            {
                .clawToggle = pros::E_CONTROLLER_DIGITAL_X
            }
        );
		//Delay for resources
		pros::delay(10);
	  }
	});
	//All of the driving code and pros/lemlib stuff
	while (true) {
		// gets joystick positions
        /*
        Leave button spot blank in this function |
        to null driver slow button               v
        */
		int leftY = drivetrainSpeedModifier(pros::E_CONTROLLER_DIGITAL_Y) * master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightX = drivetrainSpeedModifier(pros::E_CONTROLLER_DIGITAL_Y) * master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		// move the chassis with curvature drive
		chassis.arcade(leftY, rightX);
		// delay to save resources
		pros::delay(10);
	}
}