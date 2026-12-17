#include "main.h"
#include "pros/motors.h"
#inclue "<cerrno>"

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
	  autonSelector({
        .moveSelectionUp = pros::E_CONTROLLER_DIGITAL_UP,
        .moveSelectionDown = pros::E_CONTROLLER_DIGITAL_DOWN,
        .backOut = pros::E_CONTROLLER_DIGITAL_B
      });

	// thread to for brain screen and position logging
	pros::Task screenTask([&]() {
		while (true) {
			// print robot location to the brain screen
			pros::lcd::print(0, "X: %f", chassis.getPose().x); // x
			pros::lcd::print(1, "Y: %f", chassis.getPose().y); // y
			pros::lcd::print(2, "Theta: %f", chassis.getPose().theta); // heading
			pros::lcd::print(3, "driveVelocityMultiplier: %f", currentDriveVelocityMultiplier); // what speed is the drivetrain running at
            pros::lcd::print(4, "claw: %f", clawRotate.get_position()); // what is the position of the claw
            pros::lcd::print(5, "lift: %f", lift.get_position()); // what is the position of the lift
            pros::lcd::print(6, "Lift Rotation: %d", liftRotation.get_position()); //Rotation of lift in centidegrees
      int position = liftRotation.get_position();
      pros::lcd::print(7, "errno=%d", errno);
			// log position telemetry
			lemlib::telemetrySink()->info("Chassis pose: {}", chassis.getPose());
			// delay to save resources
			pros::delay(50);
		}
	});
    lift.set_gearing(pros::v5::MotorGears::green, 0);
    lift.set_gearing(pros::v5::MotorGears::green, 1);
    lift.set_gearing(pros::v5::MotorGears::green, 2);
    clawRotate.set_encoder_units(pros::E_MOTOR_ENCODER_DEGREES);
    clawRotate.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);
    lift.set_brake_mode(pros::E_MOTOR_BRAKE_HOLD);

    //Motors getting into position
    // clawRotate.move_absolute(clawPositions[0], motorVoltage(100));
	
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
    if (autonSelected && autonCategoryOptions[teamSelection].autonCategoryFunctions[autonSelection+autonSelectionScrollAmount] != nullptr) {
	    autonCategoryOptions[teamSelection].autonCategoryFunctions[autonSelection+autonSelectionScrollAmount]();
    }
}

/**
 * Runs in driver control
 */
void opcontrol() {
  //Temporary code

  //Permanent code
	chassis.setBrakeMode(pros::E_MOTOR_BRAKE_COAST);
	//All of the robot controls
    // pros::Task macro(macroManager);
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
                .clawUp = pros::E_CONTROLLER_DIGITAL_L1,
                .clawDown = pros::E_CONTROLLER_DIGITAL_L2,
				.clawIn = pros::E_CONTROLLER_DIGITAL_Y, //Into the claw
				.clawOut = pros::E_CONTROLLER_DIGITAL_X //Out of the claw
		    },
        {
                //Voltage options for the motors
                //remove entire line for default voltage of 100% for said motor
                .intakeVoltage = motorVoltage(100),
                .liftVoltage = motorVoltage(100),
                .clawRotationVoltage = motorVoltage(50),
				.clawIntakeVoltage = motorVoltage(100)
		    },
        {
                .intakeVelocity = 200,
                .liftVelocity = 200,
                .clawRotationVelocity = 200,
                .clawIntakeVelocity = 200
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
		int leftY = drivetrainVelocityModifier(pros::E_CONTROLLER_DIGITAL_Y) * master.get_analog(pros::E_CONTROLLER_ANALOG_LEFT_Y);
		int rightX = drivetrainVelocityModifier(pros::E_CONTROLLER_DIGITAL_Y) * master.get_analog(pros::E_CONTROLLER_ANALOG_RIGHT_X);
		// move the chassis with curvature drive
		chassis.arcade(leftY, rightX);
		// delay to save resources
		pros::delay(10);
	}
}

/*
 * ==============================
 * C++ NAMING CONVENTIONS
 * ==============================
 *
 * Variables:           camelCase
 *                     Example: autonSelection
 *
 * Functions:           camelCase
 *                     Example: autonSelector()
 *
 * Classes:             PascalCase
 *                     Example: AutonSelector
 *
 * Structs:             PascalCase
 *                     Example: AutonCategory
 *
 * Enums:               PascalCase
 *                     Example: TeamColor
 *
 * Enum values:         UPPER_SNAKE_CASE
 *                     Example: TeamColor::RED
 *
 * Constants:           UPPER_SNAKE_CASE
 *                     Example: MAX_AUTONS
 *
 * Macros:              UPPER_SNAKE_CASE
 *                     Example: MOTOR_PORT
 *
 * Namespaces:          lowercase
 *                     Example: robot
 *
 * Member variables:    camelCase_
 *                     Example: autonSelection_
 *
 * Template parameters: PascalCase
 *                     Example: typename T
 *
 * Header files:        camelCase.hpp
 *                     Example: autonSelector.hpp
 *
 * Source files:        camelCase.cpp
 *                     Example: autonSelector.cpp
 *
 * ==============================
 */
