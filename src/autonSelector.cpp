#include "autonSelector.hpp"
#include "helpers.hpp"
#include <variant>

//Variables
    int autonSelection = 0;
    int autonSelectionScrollAmount = 0;
    int teamSelection = 0;
    bool autonSelected = false;
    teamColor selectedTeamColor = teamColor::NONE;
    std::unique_ptr<std::vector<std::string>> autonFunctionNames = nullptr;
    std::unique_ptr<std::vector<functionPointer>> autonFunctions = nullptr;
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
	void printAutons(std::vector<std::string> autons) {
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
	void autonSelectionUp(bool button, std::vector<std::string> autons) {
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
	void autonSelectionDown(bool button, std::vector<std::string> autons) {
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
        while (!autonSelected) {
            while (!buttonStatus(options.select)) {
                printTeamSelection();
                teamSelectionUp(buttonStatus(options.moveSelectionUp, buttonPressTypes::NEW_PRESS));
                teamSelectionDown(buttonStatus(options.moveSelectionDown, buttonPressTypes::NEW_PRESS));
                //Breaks function when auton is selected
                pros::delay(50);
            }
            assignAutonSelectionPointers();
            while (buttonStatus(options.select)) {
                pros::delay(25);
            }
            while (!buttonStatus(options.select) && autonFunctions != nullptr && autonFunctionNames != nullptr) {
                printAutons(*autonFunctionNames);
                autonSelectionUp(buttonStatus(options.moveSelectionUp, buttonPressTypes::NEW_PRESS), *autonFunctionNames);
                autonSelectionDown(buttonStatus(options.moveSelectionDown, buttonPressTypes::NEW_PRESS), *autonFunctionNames);
                if (buttonStatus(options.backOut)) {
                    autonSelected = true;
                    break;
                }
                pros::delay(50);
            }
            for (int i = 0; i < 8; i++) {
                pros::lcd::clear_line(i);
            }
        }
	}

/*
Assigns pointer values
*/
    void assignAutonSelectionPointers() {
        selectedTeamColor = teamColors[teamSelection];
        switch (selectedTeamColor) {
            case teamColor::RED:
                autonFunctions = std::make_unique<std::vector<functionPointer>>(redAutonFunctions.begin(), redAutonFunctions.end());
                autonFunctionNames = std::make_unique<std::vector<std::string>>(redAutonNames.begin(), redAutonNames.end());
            break;

            case teamColor::BLUE:
                autonFunctions = std::make_unique<std::vector<functionPointer>>(blueAutonFunctions.begin(), blueAutonFunctions.end());
                autonFunctionNames = std::make_unique<std::vector<std::string>>(blueAutonNames.begin(), blueAutonNames.end());
            break;

            case teamColor::SKILLS:
                autonFunctions = std::make_unique<std::vector<functionPointer>>(skillsAutonFunctions.begin(), skillsAutonFunctions.end());
                autonFunctionNames = std::make_unique<std::vector<std::string>>(skillsAutonNames.begin(), skillsAutonNames.end());
            break;

            case teamColor::TESTING:
                autonFunctions = std::make_unique<std::vector<functionPointer>>(testingAutonFunctions.begin(), testingAutonFunctions.end());
                autonFunctionNames = std::make_unique<std::vector<std::string>>(testingAutonNames.begin(), testingAutonNames.end());
            break;

            default:
                autonFunctions = nullptr;
                autonFunctionNames = nullptr;
            break;
        }
    }