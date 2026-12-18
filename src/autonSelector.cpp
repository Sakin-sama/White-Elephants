#include "autonSelector.hpp"
#include "helpers.hpp"
#include "pros/misc.h"

//Variables
    int autonSelection = 0;
    int autonSelectionScrollAmount = 0;
    int teamSelection = 0;
    bool autonSelected = false;
    const int GAMES_SELECTED = -1;
    std::vector<autonCategoryStruct> autonCategoryOptions = {
        {"Red", teamColor::RED, redAutonNames, redAutonFunctions},
        {"Blue", teamColor::BLUE, blueAutonNames, blueAutonFunctions},
        {"Skills", teamColor::SKILLS, skillsAutonNames, skillsAutonFunctions},
        {"Testing", teamColor::TESTING, testingAutonNames, testingAutonFunctions},
        {"None", teamColor::NONE, {}, {}},
    };

/*
Removes elements as needed to fit autonSelector
*/
    void fitAutonCategoriesToTemplate(pros::controller_digital_e_t button) {
        for (int autonCategoryNumber = 0; autonCategoryNumber < autonCategoryOptions.size() - 1; autonCategoryNumber++) {
            clearlcdLines();
            std::vector<std::string>& name = autonCategoryOptions[autonCategoryNumber].autonCategoryNames;
            std::vector<functionPointer>& function = autonCategoryOptions[autonCategoryNumber].autonCategoryFunctions;
            if (name.size() > function.size()) {
                name.resize(function.size());
                pros::lcd::print(0, "WARNING:");
                pros::lcd::print(1, "Too many names provided within:");
                pros::lcd::print(2, "%s", autonCategoryOptions[autonCategoryNumber].name.c_str());
                pros::lcd::print(6, "Names have been cut to match function pointer amount");
                pros::lcd::print(7, "press select button to continue");
                while (!buttonStatus(button, ButtonPressTypes::NEW_RELEASE)) {pros::delay(25);}
            }
            if (function.size() > name.size()) {
                function.resize(name.size());
                pros::lcd::print(0, "WARNING:");
                pros::lcd::print(1, "Too many functions provided within:");
                pros::lcd::print(2, "%s", autonCategoryOptions[autonCategoryNumber].name.c_str());
                pros::lcd::print(6, "Functions have been cut to match name amount");
                pros::lcd::print(7, "press select button to continue");
                while (!buttonStatus(button, ButtonPressTypes::NEW_RELEASE)) {pros::delay(25);}
            }
        }
    }

/*
Clears out any options with no autons
*/
    void clear0AutonCategories() {
        for (int i = 0; i < autonCategoryOptions.size();) {
            if (autonCategoryOptions[i].autonCategoryFunctions.size() == 0 && autonCategoryOptions[i].color != teamColor::NONE) {
                autonCategoryOptions.erase(autonCategoryOptions.begin() + i);
            } else {
                i++;
            }
        }
    }

/*
Prints team selection
*/
    void printTeamSelection() {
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
        fitAutonCategoriesToTemplate(options.select);
        clear0AutonCategories();
        while (!autonSelected) {
            teamSelection = 0;
            autonSelection = 0;
            autonSelectionScrollAmount = 0;
            while (!buttonStatus(options.select, ButtonPressTypes::NEW_RELEASE)) {
                printTeamSelection();
                teamSelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS));
                teamSelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS));
                if (buttonStatus(options.gamesButton)) {
                    teamSelection = GAMES_SELECTED;
                    break;
                }
                //Breaks function when auton is selected
                pros::delay(50);
            }
            clearlcdLines();
            if (teamSelection == GAMES_SELECTED) {
                while (!buttonStatus(options.backOut)) {
                    autonCategorySelectionMenu(options, gameNames);
                    if (buttonStatus(options.select)) {
                        autonSelected = true;
                        break;
                    }
                }
            } else if (autonCategoryOptions[teamSelection].color != teamColor::NONE) {
                while (!buttonStatus(options.backOut)) {
                    autonCategorySelectionMenu(options, autonCategoryOptions[teamSelection].autonCategoryNames);
                    if (buttonStatus(options.select)) {
                        autonSelected = true;
                        break;
                    }
                }
            } else {
                break;
            }
            clearlcdLines();
        }
	}

    void autonCategorySelectionMenu(const struct autonSelectorOptions& options, std::vector<std::string>& names) {
        printAutons(names);
        autonSelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS), names);
        autonSelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS), names);
        pros::delay(50);
    }