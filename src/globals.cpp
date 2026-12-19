#include "globals.hpp"
#include "helpers.hpp"
#include <algorithm>

// INTAKE IS THE FRONT
bool doNOTPrint = true;
#define ODOM_GEAR_RATIO 1.0 // gear ratio of the tracking wheels beacuse they're being weird

//Controller
	pros::Controller master(pros::E_CONTROLLER_MASTER);

//Motors
  //Miscellaneous motors
    pros::Motor intake(2, pros::v5::MotorGears::green);
    pros::Motor clawIntake(7, pros::v5::MotorGears::green);
    pros::Motor clawRotate(8 ,pros::v5::MotorGears::green);
    pros::MotorGroup lift({3,-9, -4}, pros::v5::MotorGears::green);

  //Drivetrain
    pros::MotorGroup intakeRight({20,19}, pros::v5::MotorGears::green);
    pros::MotorGroup intakeLeft({-12,-11}, pros::v5::MotorGears::green);

//Sensors
	  pros::Imu imu(5);
    pros::Optical toggleColor(16);

//Distance
    pros::Distance back(18);
    pros::Distance front(13);
    pros::Distance left(14);
    pros::Distance right(17);
  
//Rotation sensors
    //Miscellaneous
        pros::Rotation liftRotation(6); //1.7 rotations brings to 50in
        
    //Tracking Wheels
        pros::Rotation verticalEncoder(-21);
        lemlib::TrackingWheel verticalTrackingWheel(&verticalEncoder, lemlib::Omniwheel::NEW_2, -0.5, ODOM_GEAR_RATIO);

        pros::Rotation horizontalEncoder(-1);
        lemlib::TrackingWheel horizontalTrackingWheel(&horizontalEncoder, lemlib::Omniwheel::NEW_2, -2, ODOM_GEAR_RATIO);

//Odometry Settings
  	lemlib::OdomSensors Sensors(
    	&verticalTrackingWheel, // vertical tracking wheel 1, set to null
	    nullptr, // vertical tracking wheel 2, set to nullptr as we are using IMEs
	    &horizontalTrackingWheel, // horizontal tracking wheel 1
	    nullptr, // horizontal tracking wheel 2, set to nullptr as we don't have a second one
	    &imu // inertial sensor
    );

//Drivetrain
	lemlib::Drivetrain Drivetrain(
	    &intakeLeft,
	    &intakeRight,
	    12.875, //measure
	    lemlib::Omniwheel::NEW_325, //idk if it's new or old 325
	    333, //gear ratio  * gear cartridge (200)
	    8 //idk
	);

//PID - these are the default constants, need to be callibrated
  // angular PID controller
    lemlib::ControllerSettings AngularController(
        8, // proportional gain (kP)
        0, // integral gain (kI)
        35, // derivative gain (kD)
        3, // anti windup
        1, // small error range, in inches
        100, // small error range timeout, in milliseconds
        3, // large error range, in inches
        500, // large error range timeout, in milliseconds
        0 // maximum acceleration (slew)
    );

  // lateral PID controller
    lemlib::ControllerSettings LateralController(
        6, // proportional gain (kP)
        0, // integral gain (kI)
        10, // derivative gain (kD)
        3, // anti windup
        1, // small error range, in inches
        100, // small error range timeout, in milliseconds
        3, // large error range, in inches
        500, // large error range timeout, in milliseconds
        0 // maximum acceleration (slew)
    );

//Input Curves
  // input curve for throttle input during driver control
    lemlib::ExpoDriveCurve ThrottleCurve(
      3, // joystick deadband out of 127
      10, // minimum output where drivetrain will move out of 127
      1.019 // expo curve gain
    );
// input curve for steer input during driver control
    lemlib::ExpoDriveCurve SteerCurve
      (3, // joystick deadband out of 127
      10, // minimum output where drivetrain will move out of 127
      1.019 // expo curve gain
      );

//Chassis
  	lemlib::Chassis chassis(
	    Drivetrain,
	    LateralController,
	    AngularController,
	    Sensors,
	    &ThrottleCurve,
	    &SteerCurve
   	);
