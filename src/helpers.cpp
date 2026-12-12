#include "helpers.hpp"
#include "liblvgl/llemu.hpp"
#include "pros/llemu.hpp"
#include "pros/misc.h"
#include "pros/rtos.hpp"
#include <cmath>
#include <memory>
#include <unordered_map>

//Variables
    const float drivetrainSpeedConstant = 0.85;
    float currentDriveSpeedMultiplier = 1.0;
    bool isIntaking = false;
    int clawStage = 0;
    const std::array<int, 3> clawPositions = {-25, 200, 300};
    const std::array<int, 2> blueColorRange = {220, 150};
    const std::array<int, 2> redColorRange = {340, 10};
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
    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum buttonPressTypes& pressType) {
        if (button) {
            if (pressType == buttonPressTypes::NEW_PRESS) {
                return master.get_digital_new_press(*button);
            }

            if (pressType == buttonPressTypes::NEW_RELEASE) {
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
        //Defaults sensor to given motor if no sensor given
            if (!sensor.rotationSensor && !sensor.motorSensor) {
                sensor.motorSensor = &motor;
            }
        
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
            } while (exitConditionPID(currentPosition, desiredPosition, time, exitConditions));
            motor.brake();
    }

//PID function, motor group version
    void motorPID(pros::MotorGroup& motors, const double desiredPosition, motorGroupPIDSensor sensor, const struct motorPIDValues PID, const struct motorPIDConditions exitConditions) {
        //Defaults sensor to given motor if no sensor given
            if (!sensor.rotationSensor && !sensor.motorGroupSensor) {
                sensor.motorGroupSensor = &motors;
            }
        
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
            } while (exitConditionPID(currentPosition, desiredPosition, time, exitConditions));
            motors.brake();
    }

//Function for intaking
	void intakeControl(bool forward, bool backward, double speed) {
		if (forward) {
			isIntaking = !isIntaking;
            return;
		}

        if (backward) {
			intake.move(-speed);
            return;
		}

        if (isIntaking) {
            intake.move(speed);
            return;
        }

        intake.brake();
	}

//Function for your lift
	void liftControl(bool up, bool down, double liftSpeed) {
        if (up) {
            lift.move_absolute(3800,liftSpeed);
            return;
        }

        if (clawStage == 0 && lift.get_position() < 50) {
            lift.move_absolute(50, liftSpeed);
            return;
        }

        if (down) {
            if (lift.get_position() < 100 && clawStage == 0) {
                clawToggle.retract();
            }
            lift.move_absolute(0, -(0.8 * liftSpeed));
            return;
        }

        lift.brake();
	}

// Function for claw
    void clawControl(bool up, bool down, double clawSpeed, double liftSpeed) {
        if (up) {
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
            return;
        }

        if (down) {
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
            
        }

        return;
    }

/*
Motor controls
gives on main area where all motor functions go
assign controls in main.cpp
*/
	void motorControls(const struct motorControlOptions& options, const struct motorSpeedOptions& speedOptions) {
		intakeControl(
			buttonStatus(options.intakeForward, buttonPressTypes::NEW_PRESS),
		    buttonStatus(options.intakeBackward),
			motorVelocity(speedOptions.intakeSpeed)
		);
		
		liftControl(
			buttonStatus(options.liftUp),
			buttonStatus(options.liftDown),
			motorVelocity(speedOptions.liftSpeed)
		);

        clawControl (
            buttonStatus(options.clawUp, buttonPressTypes::NEW_PRESS),
            buttonStatus(options.clawDown, buttonPressTypes::NEW_PRESS),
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
        }
    }
/*
Pneumatic controls
gives on main area where all pneumatic functions go
assign controls in main.cpp
*/
	void pneumaticControls(const struct pneumaticControlOptions& options) {
        clawStateControl(
            buttonStatus(options.clawToggle, buttonPressTypes::NEW_PRESS)
        );
	}

