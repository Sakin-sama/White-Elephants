#include "autonSelector.hpp"
#include "autons.hpp"
#include "helpers.hpp"

//Variables
    int autonSelection = 0;
    int autonSelectionScrollAmount = 0;
    int teamSelection = 0;
    teamColor selectedTeamColor = teamColor::NONE;
    std::array<std::string, 10>* autonFunctionNames = nullptr;
    void (*(*autonFunctions)[])() = nullptr;
//Arrays
    std::array<std::string, 5> teamOptions = {
        "Red",
        "Blue",
        "Skills",
        "Testing",
        "None"
    };

    std::array<teamColor, 5> teamColors = {
        teamColor::RED,
        teamColor::BLUE,
        teamColor::SKILLS,
        teamColor::TESTING,
        teamColor::NONE
    };

    std::array<std::string, 10> redAutons = {
        "Go right red",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 4",
        "N/A 5",
        "N/A 6",
        "N/A 7",
        "N/A 8",
        "N/A 9"
    };

    std::array<std::string, 10> blueAutons = {
        //Set to name of corresponding function
        "Go right blue",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 4",
        "N/A 5",
        "N/A 6",
        "N/A 7",
        "N/A 8",
        "N/A 9"
    };

    std::array<std::string, 10> skillsAutons = {
        //Set to name of corresponding function
        "Skills full",
        "Skills park",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 4",
        "N/A 5",
        "N/A 6",
        "N/A 7",
        "N/A 8"
    };

    std::array<std::string, 10> testingAutons = {
        //Set to name of corresponding function
        "Testing PID",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 4",
        "N/A 5",
        "N/A 6",
        "N/A 7",
        "N/A 8",
        "N/A 9"
    };

    void (*autonRedFunctions[])() = {
        //Set to name of corresponding function
        goRightRed,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

    void (*autonBlueFunctions[])() = {
        //Set to name of corresponding function
        goRightBlue,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

    void (*autonSkillsFunctions[])() = {
        //Set to name of corresponding function
        skillsAuton,
        skillsParkAuton,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

    void (*autonTestingFunctions[])() = {
        //Set to name of corresponding function
        testingPID,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

/*
Prints team selection
*/
    void printTeamSelection () {
        pros::lcd::print(0, "Select team color");
        for (int i = 0; i < 5; i++) {
            if (teamSelection == i) {
                pros::lcd::print(i + 1, ">%s", teamOptions[i].c_str());
            } else {
                pros::lcd::print(i + 1, " %s", teamOptions[i].c_str());
            }
        }
    }

/*
Print available autons
*/
	void printAutons(std::array<std::string, 10> autons) {
		pros::lcd::print(0, "Auton programs!");
		pros::lcd::print(1,":D");
		for (int i = 0; i < std::min(autons.size(), size_t(5)); i++) {
			if (autonSelection == i) {
				pros::lcd::print(i + 2,">%s",autons[i + autonSelectionScrollAmount].c_str());
			} else {
				pros::lcd::print(i + 2," %s",autons[i + autonSelectionScrollAmount].c_str());
			}
		}
	}

/*
Move team selection up
*/
    void teamSelectionUp(bool button) {
        if (button) {
            if (teamSelection > 0) {
                teamSelection--;
            } else {
                teamSelection = 4;
            }
        }
    }

/*
Move team selection down
*/
    void teamSelectionDown(bool button) {
        if (button) {
            if (teamSelection < 4) {
                teamSelection++;
            } else {
                teamSelection = 0;
            }
        }
    }

/*
Move auton selection up
*/
	void autonSelectionUp(bool button, std::array<std::string, 10> autons) {
		if (button) {
			if (autonSelection > 0) {
				autonSelection--;
                return;
			}

            if (autonSelectionScrollAmount > 0) {
				autonSelectionScrollAmount--;
                return;
			}

            autonSelection = std::min(autons.size(), size_t(5)) - 1;
            autonSelectionScrollAmount = std::max(int(autons.size()) - 5, 0);
		}
	}

/*
Move auton selection down
*/
	void autonSelectionDown(bool button, std::array<std::string, 10> autons) {
		if (button) {
			if (autonSelection < std::min(autons.size(), size_t(5)) - 1) {
				autonSelection++;
                return;
			}

            if (5 + autonSelectionScrollAmount < autons.size()) {
				autonSelectionScrollAmount++;
                return;
			}

            autonSelection = 0;
            autonSelectionScrollAmount = 0;
		}
	}

/*
Auton selector
put auton names and functions in arrays at top of file
make sure names match with function placement in arrays
*/
	void autonSelector(const struct autonSelectorOptions& options) {
        //Selects the auton category
        while (true) {
            printTeamSelection();
            teamSelectionUp(buttonStatus(options.moveSelectionUp, buttonPressTypes::NEW_PRESS));
            teamSelectionDown(buttonStatus(options.moveSelectionDown, buttonPressTypes::NEW_PRESS));
            //Breaks function when auton is selected
            if (buttonStatus(options.select)) {
                break;
            }
            pros::delay(50);
        }
        //Assigns pointers to display auton category
        selectedTeamColor = teamColors[teamSelection];
        switch (selectedTeamColor) {
            case teamColor::RED:
                autonFunctions = &autonRedFunctions;
                autonFunctionNames = &redAutons;
            break;

            case teamColor::BLUE:
                autonFunctions = &autonBlueFunctions;
                autonFunctionNames = &blueAutons;
            break;

            case teamColor::SKILLS:
                autonFunctions = &autonSkillsFunctions;
                autonFunctionNames = &skillsAutons;
            break;

            case teamColor::TESTING:
                autonFunctions = &autonTestingFunctions;
                autonFunctionNames = &testingAutons;
            break;

            default:
                autonFunctions = nullptr;
                autonFunctionNames = nullptr;
            break;
        }
        while (buttonStatus(options.select))
        //Selects the auton
		while (true) {
            if (autonFunctions == nullptr || autonFunctionNames == nullptr) {
                for (int i = 0; i < 8; i++) {
                    pros::lcd::clear_line(i);
                }
                break;
            }
            printAutons(*autonFunctionNames);
            autonSelectionUp(buttonStatus(options.moveSelectionUp, buttonPressTypes::NEW_PRESS), *autonFunctionNames);
            autonSelectionDown(buttonStatus(options.moveSelectionDown, buttonPressTypes::NEW_PRESS), *autonFunctionNames);
			//Breaks function when auton is selected
				if (buttonStatus(options.select)) {
					break;
				}
			pros::delay(50);
		}
        //Clears the screen
        for (int i = 0; i < 8; i++) {
            pros::lcd::clear_line(i);
        }
	}