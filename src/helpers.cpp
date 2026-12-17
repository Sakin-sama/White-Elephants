#include "helpers.hpp"

//Variables
    bool macroOverrides = false;
    bool macroRunning = false;
    bool stopMacro = false;
    float drivetrainVelocityConstant = 0.85;
    float currentDriveVelocityMultiplier = 1.0;
    int clawStage = 0;
    const std::array<int, 2> clawPositions = {-25, 200};
    
/*
Motor voltage conversion
mostly for my own simplification
*/
	int motorVoltage(int givenVoltage) {
	    return std::round((std::max(std::min(((givenVoltage * 127.0) / 100.0), 127.0), -127.0)));
	}

/*
Slowed driving while holding a button
ideal for better control when desired
*can be turned off in main.cpp
(where joystick positions are taken)*
*/
	float drivetrainVelocityModifier(const std::optional<pros::controller_digital_e_t>& button) {
		if (buttonStatus(button)) {
			currentDriveVelocityMultiplier = drivetrainVelocityConstant;
			return drivetrainVelocityConstant;
		}

		currentDriveVelocityMultiplier = 1;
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
	void intakeControl(bool forward, bool backward, double intakeVoltage, double clawIntakeVoltage) {
		if (forward) {
            intake.move(intakeVoltage);
            clawIntake.move(clawIntakeVoltage);
            return;
		}

        if (backward) {
			intake.move(-intakeVoltage);
            clawIntake.move(-clawIntakeVoltage);
            stopMacro = true;
            return;
		}

        if (!macroRunning) {
            intake.brake();
            clawIntake.brake();
        }
	}

//Function for your lift
	void liftControl(bool up, bool down, double liftVelocity, double liftVoltage) {
        // if (up && !macroOverrides) {
        //     lift.move_absolute(3800,liftVelocity);
        //     stopMacro = true;
        //     return;
        // }

        // if (clawStage == 0 && lift.get_position() < 50 && !macroRunning) {
        //     lift.move_absolute(50, liftVelocity);
        //     return;
        // }

        // if (down && !macroOverrides) {
        //     if (lift.get_position() < 100 && clawStage == 0) {
        //         // clawToggle.retract();
        //     }
        //     lift.move_absolute(0, -(0.8 * liftVelocity));
        //     stopMacro = true;
        //     return;
        // }

        if (up) { lift.move_velocity(liftVelocity); return; }
        if (down) { lift.move_velocity(-liftVelocity); return; }
        if (!macroRunning) lift.brake();
	}

// Function for claw
    void clawControl(bool up, bool down, bool in, bool out, double clawRotationVelocity, double clawIntakeVelocity, double liftVelocity, double clawRotationVoltage, double clawIntakeVoltage, double liftVoltage) {
        // if (up && !macroOverrides) {
        //     switch (clawStage) {
        //         case 0:
        //             clawStage++;
        //             clawRotate.move_absolute(clawPositions[clawStage], clawRotationVelocity);
        //         break;
        //         case 1:
        //             clawStage++;
        //             clawRotate.move_absolute(clawPositions[clawStage], clawRotationVelocity);
        //         break;
        //     }
        //     stopMacro = true;
        //     return;
        // }

        // if (down && !macroOverrides) {
        //     switch(clawStage) {
        //         case 2:
        //             clawStage--;
        //             clawRotate.move_absolute(clawPositions[clawStage], clawRotationVelocity);
        //         break;
        //         case 1:
        //             if (lift.get_position() < 100) {
        //                 // clawToggle.retract();
        //             }
        //             clawStage--;
        //             clawRotate.move_absolute(clawPositions[clawStage], clawRotationVelocity);
        //         break;
        //     }
        //     stopMacro = true;
        // }

        if (up) { clawRotate.move(clawRotationVoltage); return; }
        if (down) { clawRotate.move(-clawRotationVoltage); return; }
        if (in) { clawIntake.move(clawIntakeVoltage); return; }
        if (out) { clawIntake.move(-clawIntakeVoltage); return; }
        if (!macroRunning) clawRotate.brake();

        // if (in && !macroOverrides) {
        //     clawIntake.move(clawIntakeVoltage);
        // } else if (out && !macroOverrides) {
        //     clawIntake.move(-clawIntakeVoltage);
        // } else {
        //     clawIntake.brake();
        // }
    }
/*
Motor controls
gives on main area where all motor functions go
assign controls in main.cpp
*/
	void motorControls(const struct motorControlOptions& options, const struct motorPowerOptions& powerOptions) {
		intakeControl(
			buttonStatus(options.intakeForward),
		    buttonStatus(options.intakeBackward),
            motorVoltage(powerOptions.intakePowerOptions.voltage),
            motorVoltage(powerOptions.clawIntakePowerOptions.voltage)
		);
		
		liftControl(
			buttonStatus(options.liftUp),
			buttonStatus(options.liftDown),
			powerOptions.liftPowerOptions.velocity,
      motorVoltage(powerOptions.liftPowerOptions.voltage)
		);

        clawControl (
            buttonStatus(options.clawUp, ButtonPressTypes::HELD),
            buttonStatus(options.clawDown, ButtonPressTypes::HELD), //HELD if manual, NEW_PRESS if using claw stages
            buttonStatus(options.clawIn, ButtonPressTypes::HELD),
            buttonStatus(options.clawOut, ButtonPressTypes::HELD),
            powerOptions.clawRotationPowerOptions.velocity,
            powerOptions.clawIntakePowerOptions.velocity,
            powerOptions.liftPowerOptions.velocity,
            motorVoltage(powerOptions.clawRotationPowerOptions.voltage),
            motorVoltage(powerOptions.clawIntakePowerOptions.voltage),
            motorVoltage(powerOptions.liftPowerOptions.voltage)
        );
	}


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
        lift.move_absolute(75, motorVoltage(100));
        while (std::abs(lift.get_position() - 75) > 10) if (checkMacroStatus()) return;
        // Gets claw positioned properly
        clawStage = 0;
        clawRotate.move_absolute(clawPositions[0], motorVoltage(100));
        // clawToggle.retract();
        while (std::abs(clawRotate.get_position() + 25) > 10) if (checkMacroStatus()) return;
        // Lift moves back down
        lift.move_absolute(0, motorVoltage(100));
        while (std::abs(lift.get_position()) > 10) if (checkMacroStatus()) return;
        // Intake starts spinning for pin
        intake.move(motorVoltage(-100));
        // Should be the whole position thing
        while (!buttonStatus(pros::E_CONTROLLER_DIGITAL_RIGHT)) if (checkMacroStatus()) return;
        // Quickly pulls pin out
        macroOverrides = true;
        lift.move_absolute(125, 127);
        clawStage = 1;
        clawRotate.move_absolute(clawPositions[1], 127);
        intake.brake();
        while (std::abs(lift.get_position() - 125.0) > 10 || std::abs(clawRotate.get_position() - clawPositions[1]) > 10);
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
