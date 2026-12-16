#include "autonSelector.hpp"

//Variables
    int autonSelection = 0;
    int autonSelectionScrollAmount = 0;
    int teamSelection = 0;
    bool autonSelected = false;
    teamColor selectedTeamColor = teamColor::NONE;
    std::vector<autonCategoryStruct> autonCategoryOptions = {
        {"Red", teamColor::RED, autonCategoryAmounts::redAutonRouteAmount, {redAutonNames.begin(), redAutonNames.end()}, {redAutonFunctions.begin(), redAutonFunctions.end()}},
        {"Blue", teamColor::BLUE, autonCategoryAmounts::blueAutonRouteAmount, {blueAutonNames.begin(), blueAutonNames.end()}, {blueAutonFunctions.begin(), blueAutonFunctions.end()}},
        {"Skills", teamColor::SKILLS, autonCategoryAmounts::skillsAutonRouteAmount, {skillsAutonNames.begin(), skillsAutonNames.end()}, {skillsAutonFunctions.begin(), skillsAutonFunctions.end()}},
        {"Testing", teamColor::TESTING, autonCategoryAmounts::testingAutonRouteAmount, {testingAutonNames.begin(), testingAutonNames.end()}, {testingAutonFunctions.begin(), testingAutonFunctions.end()}},
        {"None", teamColor::NONE, 0, {}, {}}
    };

/*
Clears out any options with no autons
*/
    void clear0AutonCategories () {
        for (int i = 0; i < autonCategoryOptions.size();) {
            if (autonCategoryOptions[i].amount == 0 && autonCategoryOptions[i].color != teamColor::NONE) {
                autonCategoryOptions.erase(autonCategoryOptions.begin() + i);
            } else {
                i++;
            }
        }
    }
/*
Prints team selection
*/
    void printTeamSelection () {
        pros::lcd::print(0, "Select team color");
        for (int i = 0; i < autonCategoryOptions.size(); i++) {
            if (teamSelection == i) {
                pros::lcd::print(i + 1, ">%s", autonCategoryOptions[i].name.c_str());
            } else {
                pros::lcd::print(i + 1, " %s", autonCategoryOptions[i].name.c_str());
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
                teamSelection = autonCategoryOptions.size() - 1;
            }
        }
    }

/*
Move team selection down
*/
    void teamSelectionDown(bool button) {
        if (button) {
            if (teamSelection < autonCategoryOptions.size() - 1) {
                teamSelection++;
            } else {
                teamSelection = 0;
            }
        }
    }

/*
Print available autons
*/
	void printAutons(std::vector<std::string>& autons) {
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
Move auton selection up
*/
	void autonSelectionUp(bool button, std::vector<std::string>& autons) {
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
	void autonSelectionDown(bool button, std::vector<std::string>& autons) {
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
        clear0AutonCategories();
        while (!autonSelected) {
            teamSelection = 0;
            autonSelection = 0;
            autonSelectionScrollAmount = 0;
            while (!buttonStatus(options.select)) {
                printTeamSelection();
                teamSelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS));
                teamSelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS));
                //Breaks function when auton is selected
                pros::delay(50);
            }
            while (buttonStatus(options.select)) {
                pros::delay(25);
            }
            for (int i = 0; i < 8; i++) {
                pros::lcd::clear_line(i);
            }
            if (autonCategoryOptions[teamSelection].color != teamColor::NONE) {
                while (!buttonStatus(options.backOut)) {
                    printAutons(autonCategoryOptions[teamSelection].autonCategoryNames);
                    autonSelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS), autonCategoryOptions[teamSelection].autonCategoryNames);
                    autonSelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS), autonCategoryOptions[teamSelection].autonCategoryNames);
                    if (buttonStatus(options.select)) {
                        autonSelected = true;
                        break;
                    }
                    pros::delay(50);
                }
            } else {
                break;
            }
            for (int i = 0; i < 8; i++) {
                pros::lcd::clear_line(i);
            }
        }
	}
