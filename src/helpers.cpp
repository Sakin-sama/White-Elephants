#include "helpers.hpp"

//Variables
    bool macroOverrides = false;
    bool macroRunning = false;
    bool stopMacro = false;
    float drivetrainSpeedConstant = 0.85;
    float currentDriveSpeedMultiplier = 1.0;
    int clawStage = 0;
    const std::array<int, 2> clawPositions = {-25, 200};
    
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

//PID exit condition
    bool exitConditionPID(const double currentPosition, const double desiredPosition, const int time, const motorPIDConditions exitConditions) {
        if (!exitConditions.isAnyExitCondition) {
            return true;
        }

        for (const buttonInput& button : exitConditions.buttonsExitCondition) {
            if (buttonStatus(button.button, button.pressType)) {
                return false;
            }
        }

        if (exitConditions.timeoutExitCondition && *exitConditions.timeoutExitCondition <= time) {
            return false;
        }

        if (exitConditions.errorExitCondition && std::abs(currentPosition - desiredPosition) > *exitConditions.errorExitCondition) {
            return false;
        }

        return true;
    }

//P value updates
    double returnP(const double desiredPosition, const double currentPosition) {
        return desiredPosition - currentPosition;
    }

//I value updates
    double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition) {
        if (std::signbit(previousPosition - desiredPosition) != std::signbit(currentPosition - desiredPosition)) {
            return 0;
        }

        return previousI + (0.025 * (desiredPosition - currentPosition));
    }

//D value updates
    double returnD(const double currentPosition, const double previousPosition) {
        return (previousPosition - currentPosition)/0.025;
    }

//PID function, single motor version
    void motorPID(pros::Motor& motor, const double desiredPosition, motorPIDSensor sensor, const struct motorPIDValues PID, const struct motorPIDConditions exitConditions) {
        //Handles thread resetting of motor
            motorPIDThreadTracker[motor.get_port()].store(ThreadStatus::STOPPING);
            while (motorPIDThreadTracker[motor.get_port()].load() != ThreadStatus::NOT_RUNNING) {pros::delay(10);}
        //Defaults sensor to given motor if no sensor given
            if (!sensor.rotationSensor && !sensor.motorSensor) {
                sensor.motorSensor = &motor;
            }
        //Flags new thread running
            motorPIDThreadTracker[motor.get_port()].store(ThreadStatus::RUNNING);
        //Makes thread
            pros::Task ([&motor, desiredPosition, sensor, PID, exitConditions] {   
                //Declares PID and gives starting values
                    double previousPosition = 0;
                    double currentPosition = 0;
                    if (sensor.rotationSensor) {
                        currentPosition = (sensor.rotationSensor->get_position()/100.0);
                    } else {
                        currentPosition = sensor.motorSensor->get_position();
                    }
                    previousPosition = currentPosition;
                    double P = 0;
                    double I = 0;
                    double D = 0;
                    int time = 0;
                    double velocity = 0;
            
                //Runs PID program
                    do {
                        //Runs PID calculations
                            if (sensor.rotationSensor) {
                                currentPosition = sensor.rotationSensor->get_position()/100.0;
                            } else {
                                currentPosition = sensor.motorSensor->get_position();
                            }
                            P = returnP(desiredPosition, currentPosition);
                            I = returnI(I, previousPosition, currentPosition, desiredPosition);
                            D = returnD(currentPosition, previousPosition);
                            previousPosition = currentPosition;
                        
                        //Uses PID on motor and gives small delay
                            velocity = std::clamp((P * PID.kP) + (I * PID.kI) + (D * PID.kD), -PID.maxSpeed, PID.maxSpeed);
                            if (0 < velocity && velocity < PID.minSpeed) {
                                velocity = PID.minSpeed;
                            }
                            if (-PID.minSpeed < velocity && velocity < 0) {
                                velocity = -PID.minSpeed;
                            }
                            motor.move(velocity);
                            pros::delay(25);
                            time += 25;
                    } while (motorPIDThreadTracker[motor.get_port()].load() != ThreadStatus::STOPPING && exitConditionPID(currentPosition, desiredPosition, time, exitConditions));
                    motorPIDThreadTracker[motor.get_port()].store(ThreadStatus::NOT_RUNNING);
                    motor.brake();
            });
    }

//PID function, motor group version
    void motorPID(pros::MotorGroup& motors, const double desiredPosition, motorGroupPIDSensor sensor, const struct motorPIDValues PID, const struct motorPIDConditions exitConditions) {
        //Handles thread resetting of motor
            motorPIDThreadTracker[motors.get_port()].store(ThreadStatus::STOPPING);
            while (motorPIDThreadTracker[motors.get_port()].load() != ThreadStatus::NOT_RUNNING) {pros::delay(10);}
        //Defaults sensor to given motor if no sensor given
            if (!sensor.rotationSensor && !sensor.motorGroupSensor) {
                sensor.motorGroupSensor = &motors;
            }
        //Flags new thread running
            motorPIDThreadTracker[motors.get_port()].store(ThreadStatus::RUNNING);
            //Makes thread
                pros::Task ([&motors, desiredPosition, sensor, PID, exitConditions] {   
            //Declares PID and gives starting values
                double previousPosition = 0;
                double currentPosition = 0;
                if (sensor.rotationSensor) {
                    currentPosition = (sensor.rotationSensor->get_position()/100.0);
                } else {
                    currentPosition = motors.get_position();
                }
                previousPosition = currentPosition;
                double P = 0;
                double I = 0;
                double D = 0;
                int time = 0;
                double velocity = 0;
        
            //Runs PID program
                do {
                    //Runs PID calculations
                        if (sensor.rotationSensor) {
                            currentPosition = sensor.rotationSensor->get_position()/100.0;
                        } else {
                            currentPosition = motors.get_position();
                        }
                        P = returnP(desiredPosition, currentPosition);
                        I = returnI(I, previousPosition, currentPosition, desiredPosition);
                        D = returnD(currentPosition, previousPosition);
                        previousPosition = currentPosition;
                    
                    //Uses PID on motor and gives small delay
                        velocity = std::clamp((P * PID.kP) + (I * PID.kI) + (D * PID.kD), -PID.maxSpeed, PID.maxSpeed);
                        if (0 < velocity && velocity < PID.minSpeed) {
                            velocity = PID.minSpeed;
                        }
                        if (-PID.minSpeed < velocity && velocity < 0) {
                            velocity = -PID.minSpeed;
                        }
                        motors.move(velocity);
                        pros::delay(25);
                        time += 25;
                } while (motorPIDThreadTracker[motors.get_port()].load() != ThreadStatus::STOPPING && exitConditionPID(currentPosition, desiredPosition, time, exitConditions));
                motorPIDThreadTracker[motors.get_port()].store(ThreadStatus::NOT_RUNNING);
                motors.brake();
        });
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
                // clawToggle.retract();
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
    void clawControl(bool up, bool down, bool in, bool out, double clawRotationSpeed, double clawIntakeSpeed, double liftSpeed) {
        if (up && !macroOverrides) {
            switch (clawStage) {
                case 0:
                    clawStage++;
                    clawRotate.move_absolute(clawPositions[clawStage], clawRotationSpeed);
                break;
                case 1:
                    clawStage++;
                    clawRotate.move_absolute(clawPositions[clawStage], clawRotationSpeed);
                break;
            }
            stopMacro = true;
            return;
        }

        if (down && !macroOverrides) {
            switch(clawStage) {
                case 2:
                    clawStage--;
                    clawRotate.move_absolute(clawPositions[clawStage], clawRotationSpeed);
                break;
                case 1:
                    if (lift.get_position() < 100) {
                        // clawToggle.retract();
                    }
                    clawStage--;
                    clawRotate.move_absolute(clawPositions[clawStage], clawRotationSpeed);
                break;
            }
            stopMacro = true;
        }

        if (in && !macroOverrides) {
            clawIntake.move(clawIntakeSpeed);
        } else if (out && !macroOverrides) {
            clawIntake.move(-clawIntakeSpeed);
        } else {
            clawIntake.brake();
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
            buttonStatus(options.clawIn, ButtonPressTypes::HELD),
            buttonStatus(options.clawOut, ButtonPressTypes::HELD),
            motorVelocity(speedOptions.clawRotationSpeed),
            motorVelocity(speedOptions.clawIntakeSpeed),
            motorVelocity(speedOptions.liftSpeed)
        );
	}

/*
Claw toggle function
*/
    void clawStateControl(bool toggle) {
        if (toggle) {
            // clawToggle.toggle();
            stopMacro = true;
        }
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
        lift.move_absolute(75, motorVelocity(100));
        while (std::abs(lift.get_position() - 75) > 10) if (checkMacroStatus()) return;
        // Gets claw positioned properly
        clawStage = 0;
        clawRotate.move_absolute(clawPositions[0], motorVelocity(100));
        // clawToggle.retract();
        while (std::abs(clawRotate.get_position() + 25) > 10) if (checkMacroStatus()) return;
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
