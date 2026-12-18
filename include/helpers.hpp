#pragma once
#include "globals.hpp"

    enum class ButtonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };
//Variables
    extern float drivetrainSpeedConstant;
    extern float currentDriveSpeedMultiplier;
    extern const std::array<int, 3> clawPositions;
    extern int clawStage;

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
//Functions (can make own, ask for help as needed)
    //Miscellaneous helpers
        double motorVelocity(double givenVelocity);
        float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt);
        bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType = ButtonPressTypes::HELD);
        bool buttonStatus(const pros::controller_digital_e_t& button, const enum ButtonPressTypes& pressType = ButtonPressTypes::HELD);
        void clearlcdLines (int start = 0, int end = 7);
    //Related to motors (use motorControls, do not remove it)
        void motorControls(const struct motorControlOptions& options = {}, const struct motorSpeedOptions& speedOptions = {});
        void intakeControl(bool forward, bool backward, double speed);
        void liftControl(bool up, bool down, double liftSpeed);
        void clawControl(bool up, bool down, double clawSpeed, double liftSpeed);
    //Related to pneumatics (use pneumaticControls, do not remove it)
        void pneumaticControls(const struct pneumaticControlOptions& options = {});
        void clawStateControl(bool toggle);
    //Macro
        void macroManager();
        void macro();
        bool checkMacroStatus();