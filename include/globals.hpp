
#include "api.h"
#include "lemlib/api.hpp"
#include "mvlib/Optional/lemlib.hpp"
#include "pros/colors.hpp"
#include "pros/optical.hpp"
#include <array>
#include <string>
#include <algorithm>
#include <optional>
#include <unordered_map>

//Variables
  extern float currentDriveSpeedMultiplier;

//Controllers
  extern pros::Controller master;

//Drivetrain Motors
  extern pros::MotorGroup intakeLeft;
  extern pros::MotorGroup intakeRight;

//Motors
  extern pros::Motor intake;
  extern pros::Motor clawToggle;
  extern pros::Motor claw;
  extern pros::MotorGroup lift;
  
//Pneumatics
  // extern pros::adi::Pneumatics clawToggle;

//Sensors
  extern pros::Imu imu;
  extern pros::Distance left;
  extern pros::Distance right;
  extern pros::Optical toggleColor;
  extern pros::Rotation liftRotation;

//Tracking Wheel
  extern pros::Rotation verticalEncoder;
  extern lemlib::TrackingWheel verticalTrackingWheel;
  extern pros::Rotation horizontalEncoder;
  extern lemlib::TrackingWheel horizontalTrackingWheel;

//Odom
  extern lemlib::OdomSensors Sensors;

//Drivetrain
  extern lemlib::Drivetrain Drivetrain;

//PID
  extern lemlib::ControllerSettings LateralController;
  extern lemlib::ControllerSettings AngularController;

//Input Curves
  extern lemlib::ExpoDriveCurve ThrottleCurve;
  extern lemlib::ExpoDriveCurve SteerCurve;

//Chassis
  extern lemlib::Chassis chassis;
