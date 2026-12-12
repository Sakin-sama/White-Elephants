#pragma once
#include "globals.hpp"
#include "pros/misc.h"
#include "pros/motor_group.hpp"
#include <sys/_intsup.h>

//Classes
    enum class buttonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };
//Variables
    extern bool isIntaking;
    extern const float drivetrainSpeedConstant;
    extern float currentDriveSpeedMultiplier;
    extern const std::array<int, 3> clawPositions;
    extern int clawStage;
    extern const std::array<int, 2> blueColorRange;
    extern const std::array<int, 2> redColorRange;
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
        std::optional<pros::controller_digital_e_t> clawUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> clawDown = std::nullopt;
    };
    struct motorSpeedOptions {
        double intakeSpeed = 127;
        double liftSpeed = 127;
        double clawSpeed = 127;
    };
    
    struct pneumaticControlOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> clawToggle = std::nullopt;
    };

    struct motorPIDValues {
        double kP = 1;
        double kI = 0;
        double kD = 0.1;
        double maxSpeed = 127.0;
        double minSpeed = 0.0;
    };

    struct buttonInput {
        pros::controller_digital_e_t button;
        buttonPressTypes pressType = buttonPressTypes::HELD;
    };

    struct motorPIDConditions {
        bool isAnyExitCondition = true;
        std::optional<double> errorExitCondition = 5;
        std::optional<int> timeoutExitCondition = 10000;
        std::vector<buttonInput> buttonsExitCondition = {};
    };

    struct motorPIDSensor {
        pros::Rotation *rotationSensor = nullptr;
        pros::Motor *motorSensor = nullptr;
    };

    struct motorGroupPIDSensor {
        pros::Rotation *rotationSensor = nullptr;
        pros::MotorGroup *motorGroupSensor = nullptr;
    };
//Functions (can make own, ask for help as needed)
    //Miscellaneous helpers
        double motorVelocity(double givenVelocity);
        float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt);
        bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum buttonPressTypes& pressType = buttonPressTypes::HELD);
        bool exitConditionPID(const double currentPosition, const double desiredPosition, const int time, const motorPIDConditions exitConditions);
        double returnP(const double desiredPosition, const double currentPosition);
        double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition);
        double returnD(const double currentPosition, const double previousPosition);
        void motorPID(pros::Motor& motor, const double desiredPosition, motorPIDSensor sensor = {}, const struct motorPIDValues PID = {}, const struct motorPIDConditions exitConditions = {});
        void motorPID(pros::MotorGroup& motor, const double desiredPosition, motorGroupPIDSensor sensor = {}, const struct motorPIDValues PID = {}, const struct motorPIDConditions exitConditions = {});
    //Related to motors (use motorControls, do not remove it)
        void motorControls(const struct motorControlOptions& options = {}, const struct motorSpeedOptions& speedOptions = {});
        void intakeControl(bool forward, bool backward, double speed);
        void liftControl(bool up, bool down, double liftSpeed);
        void clawControl(bool up, bool down, double clawSpeed, double liftSpeed);
    //Related to pneumatics (use pneumaticControls, do not remove it)
        void pneumaticControls(const struct pneumaticControlOptions& options = {});
        void clawStateControl(bool toggle);