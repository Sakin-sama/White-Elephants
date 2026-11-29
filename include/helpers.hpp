#pragma once
#include "globals.hpp"
#include "pros/misc.h"
#include <sys/_intsup.h>

//Variables
    extern bool isIntaking;
    extern float drivetrainSpeedConstant;
    extern float currentDriveSpeedMultiplier;
//Structs
    struct motorControlOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> intakeForward = std::nullopt;
        std::optional<pros::controller_digital_e_t> intakeBackward = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftDown = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftRotatorUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftRotatorDown = std::nullopt;
    };
    struct motorSpeedOptions {
        double intakeSpeed = 127;
        double liftSpeed = 127;
        double liftRotatorSpeed = 127;
    };
    
    struct pneumaticControlOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> clawToggle = std::nullopt;
    };

    struct moveAbsolutePID {
        double kP = 1;
        double kI = 0;
        double kD = 0.1;
        double maxSpeed = 127.0;
        double minSpeed = 0.0;
    };

    struct moveAbsoluteConditions {
        bool isAnyExitCondition = true;
        std::optional<double> errorExitCondition = 5;
        std::optional<int> timeoutExitCondition = 10000;
    };

    struct moveAbsoluteSensor {
        std::optional<pros::Motor> motorSensor = std::nullopt;
        std::optional<pros::Rotation> rotationSensor = std::nullopt;
    };

    struct moveAbsoluteTaskArgs {
        pros::Motor motor;
        double desiredPosition;
        moveAbsoluteSensor sensor;
        moveAbsolutePID PID;
        moveAbsoluteConditions exitConditions;
    };
//Enums for classes
    enum class buttonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };
//Functions (can make own, ask for help as needed)
    //Miscellaneous helpers
        double motorVelocity(int givenVelocity);
        float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt);
        bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum buttonPressTypes& pressType = buttonPressTypes::HELD);
        bool exitConditionPID(const pros::Motor& motor, const double desiredPosition, const int time, const moveAbsoluteSensor sensor, const moveAbsoluteConditions exitConditions);
        double returnP(const double desiredPosition, const double currentPosition);
        double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition);
        double returnD(const double currentPosition, const double previousPosition);
        void motorPID(const pros::Motor motor, const double desiredPosition, const struct moveAbsoluteSensor sensor = {}, const struct moveAbsolutePID PID = {}, const struct moveAbsoluteConditions exitConditions = {});
    //Related to motors (use motorControls, do not remove it)
        void motorControls(const struct motorControlOptions& options = {}, const struct motorSpeedOptions& speedOptions = {});
        void intakeControl(bool forward, bool backward, double speed);
        void liftControl(bool up, bool down, double speed);
        void liftRotatorControl(bool up, bool down, double speed);
    //Related to pneumatics (use pneumaticControls, do not remove it)
        void pneumaticControls(const struct pneumaticControlOptions& options = {});
        void clawStateControl(bool toggle);