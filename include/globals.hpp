#pragma once
#include "api.h"
#include "lemlib/api.hpp"
// #include "mvlib/Optional/lemlib.hpp"
#include <array>
#include <string>
#include <algorithm>
#include <optional>
#include <unordered_map>
#include <initializer_list>

//Variables
    extern float currentDriveVelocityMultiplier;

//Controllers
    extern pros::Controller master;

//Drivetrain Motors
    extern pros::MotorGroup intakeLeft;
    extern pros::MotorGroup intakeRight;

//Motors
    extern pros::Motor intake;
    extern pros::Motor clawIntake;
    extern pros::Motor clawRotate;
    extern pros::MotorGroup lift;

//Sensors
    extern pros::Imu imu;
    extern pros::Distance left;
    extern pros::Distance right;
    extern pros::Optical toggleColor;

//Rotation
    extern pros::Rotation liftRotation;
    extern pros::Rotation verticalEncoder;
    extern pros::Rotation horizontalEncoder;

//Distance
    extern pros::Distance back;
    extern pros::Distance front;
    extern pros::Distance left;
    extern pros::Distance right;

//Tracking Wheel
    extern lemlib::TrackingWheel verticalTrackingWheel;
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
