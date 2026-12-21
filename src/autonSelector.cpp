#include "autonSelector.hpp"
#include "helpers.hpp"
#include "pros/misc.h"

//Variables    
    int categorySelection = 0;
    int categorySelectionScrollAmount = 0;
    int autonSelection = 0;
    int autonSelectionScrollAmount = 0;
    bool autonSelected = false;
    std::vector<autonCategoryStruct> autonCategoryOptions = {
        {"Red", redAutonNames, redAutonFunctions},
        {"Blue", blueAutonNames, blueAutonFunctions},
        {"Skills", skillsAutonNames, skillsAutonFunctions},
        {"Testing", testingAutonNames, testingAutonFunctions},
        {"None", {}, {}, true},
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
                pros::lcd::print(6, "Names cut to match function pointer amount");
                pros::lcd::print(7, "press select button to continue");
                while (!buttonStatus(button, ButtonPressTypes::NEW_RELEASE)) {pros::delay(25);}
            }
            if (function.size() > name.size()) {
                function.resize(name.size());
                pros::lcd::print(0, "WARNING:");
                pros::lcd::print(1, "Too many functions provided within:");
                pros::lcd::print(2, "%s", autonCategoryOptions[autonCategoryNumber].name.c_str());
                pros::lcd::print(6, "Functions cut to match name amount");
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
            if (autonCategoryOptions[i].autonCategoryFunctions.size() == 0 && autonCategoryOptions[i].keepWhenEmpty == false) {
                autonCategoryOptions.erase(autonCategoryOptions.begin() + i);
            } else {
                i++;
            }
        }
    }

/*
Prints team selection
*/
    void printCategorySelection() {
        pros::lcd::print(0, "Select auton category!");
        pros::lcd::print(1, ":D");
        for (int i = 0; i <= std::min(size_t(5), autonCategoryOptions.size() - 1); i++) {
            if (i == categorySelection) {
                pros::lcd::print(i + 2, ">%s", autonCategoryOptions[i + categorySelectionScrollAmount].name.c_str());
            } else {
                pros::lcd::print(i + 2, " %s", autonCategoryOptions[i + categorySelectionScrollAmount].name.c_str());
            }
        }
    }

/*
Move team selection up
*/
    void categorySelectionUp(bool button) {
        if (button) {
            if (categorySelection > 0) {categorySelection--; return;}
            if (categorySelectionScrollAmount > 0) {categorySelectionScrollAmount--; return;}
            categorySelection = std::min(5, int(autonCategoryOptions.size()) - 1);
            categorySelectionScrollAmount = std::max(0, int(autonCategoryOptions.size()) - 6);
        }
    }

/*
Move team selection down
*/
    void categorySelectionDown(bool button) {
        if (button) {
            if (categorySelection < std::min(size_t(5), autonCategoryOptions.size() - 1)) {categorySelection++; return;}
            if (categorySelectionScrollAmount < std::max(0, int(autonCategoryOptions.size()) - 6)) {categorySelectionScrollAmount++; return;}
            categorySelection = 0;
            categorySelectionScrollAmount = 0;
        }
    }

/*
Print available autons
*/
    void printAutons(std::vector<std::string>& autons) {
        pros::lcd::print(0, "Auton programs!");
        pros::lcd::print(1, ":D");
        for (int i = 0; i <= std::min(size_t(5), autons.size() - 1); i++) {
            if (i == autonSelection) {
                pros::lcd::print(i + 2, ">%s", autons[i + autonSelectionScrollAmount].c_str());
            } else {
                pros::lcd::print(i + 2, " %s", autons[i + autonSelectionScrollAmount].c_str());
            }
        }
    }

/*
Move auton selection up
*/
    void autonSelectionUp(bool button, std::vector<std::string>& autons) {
        if (button) {
            if (autonSelection > 0) {autonSelection--; return;}
            if (autonSelectionScrollAmount > 0) {autonSelectionScrollAmount--; return;}
            autonSelection = std::min(5, int(autons.size()) - 1);
            autonSelectionScrollAmount = std::max(0, int(autons.size()) - 6);
        }
    }

/*
Move auton selection down
*/
    void autonSelectionDown(bool button, std::vector<std::string>& autons) {
        if (button) {
            if (autonSelection < std::min(size_t(5), autons.size() - 1)) {autonSelection++; return;}
            if (autonSelectionScrollAmount < std::max(0, int(autons.size()) - 6)) {autonSelectionScrollAmount++; return;}
            autonSelection = 0;
            autonSelectionScrollAmount = 0;
        }
    }

    void categorySelectionMenu(const struct autonSelectorOptions& options) {
        printCategorySelection();
        categorySelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS));
        categorySelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS));
        pros::delay(50);
    }

    void autonSelectionMenu(const struct autonSelectorOptions& options, std::vector<std::string>& names) {
        printAutons(names);
        autonSelectionUp(buttonStatus(options.moveSelectionUp, ButtonPressTypes::NEW_PRESS), names);
        autonSelectionDown(buttonStatus(options.moveSelectionDown, ButtonPressTypes::NEW_PRESS), names);
        pros::delay(50);
    }

/*
Auton selector
put auton names and functions in arrays at top of file
make sure names match with function placement in arrays
*/
	void autonSelector(const struct autonSelectorOptions& options) {
        fitAutonCategoriesToTemplate(options.select);
        clear0AutonCategories();
        while (autonCategoryOptions.size() > 0 && !autonSelected) {
            categorySelection = 0;
            categorySelectionScrollAmount = 0;
            autonSelection = 0;
            autonSelectionScrollAmount = 0;
            while (!buttonStatus(options.select, ButtonPressTypes::NEW_RELEASE)) {
                categorySelectionMenu(options);
            }
            clearlcdLines();
            if (autonCategoryOptions[categorySelection + categorySelectionScrollAmount].keepWhenEmpty == false || autonCategoryOptions[categorySelection + categorySelectionScrollAmount].autonCategoryFunctions.size() > 0) {
                while (!buttonStatus(options.backOut)) {
                    autonSelectionMenu(options, autonCategoryOptions[categorySelection + categorySelectionScrollAmount].autonCategoryNames);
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