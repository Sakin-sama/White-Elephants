#include "globals.hpp"
#include "helpers.hpp"
#include "autonOptions.hpp"

//Classes
    enum class teamColor {
        RED,
        BLUE,
        SKILLS,
        TESTING,
        NONE
    };
//Variables
    extern int autonSelection;
    extern int autonSelectionScrollAmount;
    extern int teamSelection;
    extern bool autonSelected;
    extern teamColor selectedTeamColor;
//Structs
    struct autonSelectorOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> moveSelectionUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> moveSelectionDown = std::nullopt;
        std::optional<pros::controller_digital_e_t> select = pros::E_CONTROLLER_DIGITAL_A;
        std::optional<pros::controller_digital_e_t> backOut = std::nullopt;
    };
    struct autonCategoryStruct {
        std::string name;
        teamColor color;
        int amount;
        std::vector<std::string> autonCategoryNames;
        std::vector<functionPointer> autonCategoryFunctions;
    };
//Vectors
    extern std::vector<autonCategoryStruct> autonCategoryOptions;
//Functions
    void clear0AutonCategories ();
    void printTeamSelection ();
    void teamSelectionUp(bool button);
    void teamSelectionDown(bool button);
    void printAutons(std::vector<std::string>& autons);
    void autonSelectionUp(bool button, std::vector<std::string>& autons);
    void autonSelectionDown(bool button, std::vector<std::string>& autons);
    void autonSelector(const struct autonSelectorOptions& options = {});