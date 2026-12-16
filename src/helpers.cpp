#include "helpers.hpp"

//Variables
    bool macroOverrides = false;
    bool macroRunning = false;
    bool stopMacro = false;
    float drivetrainSpeedConstant = 0.85;
    float currentDriveSpeedMultiplier = 1.0;
    int clawStage = 0;
    const std::array<int, 3> clawPositions = {-25, 200, 300};
    
/*
Motor velocity conversion
mostly for my own simplification
*/
	double motorVelocity(double givenVelocity) {
	    return (std::max(std::min(((givenVelocity * 127.0) / 100.0), 127.0), -127.0));
	}

/*
Slowed driving while holding a button
ideal for better control when desired
*can be turned off in main.cpp
(where joystick positions are taken)*
*/
	float drivetrainSpeedModifier(const std::optional<pros::controller_digital_e_t>& button) {
		if (buttonStatus(button)) {
			currentDriveSpeedMultiplier = drivetrainSpeedConstant;
			return drivetrainSpeedConstant;
		}

		currentDriveSpeedMultiplier = 1;
		return 1;
	}

/*
Checks if a button is pressed or even exists
then asks which type of button press we want
*/
    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType) {
        if (button) {
            if (pressType == ButtonPressTypes::NEW_PRESS) {
                return master.get_digital_new_press(*button);
            }

            if (pressType == ButtonPressTypes::NEW_RELEASE) {
                return master.get_digital_new_release(*button);
            }

            return master.get_digital(*button);
        }

        return false;
    }

//Function for intaking
	void intakeControl(bool forward, bool backward, double speed) {
		if (forward) {
            intake.move(speed);
            return;
		}

        if (backward) {
			intake.move(-speed);
            stopMacro = true;
            return;
		}

        if (!macroRunning) {
            intake.brake();
        }
	}

//Function for your lift
	void liftControl(bool up, bool down, double liftSpeed) {
        if (up && !macroOverrides) {
            lift.move_absolute(3800,liftSpeed);
            stopMacro = true;
            return;
        }

        if (clawStage == 0 && lift.get_position() < 50 && !macroRunning) {
            lift.move_absolute(50, liftSpeed);
            return;
        }

        if (down && !macroOverrides) {
            if (lift.get_position() < 100 && clawStage == 0) {
                clawToggle.retract();
            }
            lift.move_absolute(0, -(0.8 * liftSpeed));
            stopMacro = true;
            return;
        }

        if (!macroRunning) {
            lift.brake();
        }
	}

// Function for claw
    void clawControl(bool up, bool down, double clawSpeed, double liftSpeed) {
        if (up && !macroOverrides) {
            switch (clawStage) {
                case 0:
                    clawStage++;
                    claw.move_absolute(clawPositions[clawStage], clawSpeed);
                break;
                case 1:
                    clawStage++;
                    claw.move_absolute(clawPositions[clawStage], clawSpeed);
                break;
            }
            stopMacro = true;
            return;
        }

        if (down && !macroOverrides) {
            switch(clawStage) {
                case 2:
                    clawStage--;
                    claw.move_absolute(clawPositions[clawStage], clawSpeed);
                break;
                case 1:
                    if (lift.get_position() < 100) {
                        clawToggle.retract();
                    }
                    clawStage--;
                    claw.move_absolute(clawPositions[clawStage], clawSpeed);
                break;
            }
            stopMacro = true;
        }
    }
/*
Motor controls
gives on main area where all motor functions go
assign controls in main.cpp
*/
	void motorControls(const struct motorControlOptions& options, const struct motorSpeedOptions& speedOptions) {
		intakeControl(
			buttonStatus(options.intakeForward),
		    buttonStatus(options.intakeBackward),
			motorVelocity(speedOptions.intakeSpeed)
		);
		
		liftControl(
			buttonStatus(options.liftUp),
			buttonStatus(options.liftDown),
			motorVelocity(speedOptions.liftSpeed)
		);

        clawControl (
            buttonStatus(options.clawUp, ButtonPressTypes::NEW_PRESS),
            buttonStatus(options.clawDown, ButtonPressTypes::NEW_PRESS),
            motorVelocity(speedOptions.clawSpeed),
            motorVelocity(speedOptions.liftSpeed)
        );
	}

/*
Claw toggle function
*/
    void clawStateControl(bool toggle) {
        if (toggle) {
            clawToggle.toggle();
            stopMacro = true;
        }
    }
/*
Pneumatic controls
gives on main area where all pneumatic functions go
assign controls in main.cpp
*/
	void pneumaticControls(const struct pneumaticControlOptions& options) {
        clawStateControl(
            buttonStatus(options.clawToggle, ButtonPressTypes::NEW_PRESS)
        );
	}

/*

*/
    void macroManager() {
        while (true) {
            if (buttonStatus(pros::E_CONTROLLER_DIGITAL_LEFT, ButtonPressTypes::NEW_PRESS) && !macroRunning) {
                while (buttonStatus(pros::E_CONTROLLER_DIGITAL_LEFT)) {pros::delay(50);}
                macroRunning = true;
                stopMacro = false;
                pros::Task macroRunner(macro);
            }
        }
    }

/*

*/
    void macro() {
        // Gets lift to initial position for claw
        lift.move_absolute(75, motorVelocity(100));
        while (std::abs(lift.get_position() - 75) > 10) if (checkMacroStatus()) return;
        // Gets claw positioned properly
        clawStage = 0;
        claw.move_absolute(clawPositions[0], motorVelocity(100));
        clawToggle.retract();
        while (std::abs(claw.get_position() + 25) > 10) if (checkMacroStatus()) return;
        // Lift moves back down
        lift.move_absolute(0, motorVelocity(100));
        while (std::abs(lift.get_position()) > 10) if (checkMacroStatus()) return;
        // Intake starts spinning for pin
        intake.move(motorVelocity(-100));
        // Should be the whole position thing
        while (!buttonStatus(pros::E_CONTROLLER_DIGITAL_RIGHT)) if (checkMacroStatus()) return;
        // Quickly pulls pin out
        macroOverrides = true;
        lift.move_absolute(125, 127);
        clawStage = 1;
        claw.move_absolute(clawPositions[1], 127);
        intake.brake();
        while (std::abs(lift.get_position() - 125.0) > 10 || std::abs(claw.get_position() - clawPositions[1]) > 10);
        // Resets values and terminates macro
        macroOverrides = false;
        macroRunning = false;
    }

    bool checkMacroStatus() {
        if (stopMacro) {
            macroRunning = false;
            return true;
        }
        return false;
    }