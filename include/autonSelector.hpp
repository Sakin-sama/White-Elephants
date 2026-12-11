#include "globals.hpp"
#include "helpers.hpp"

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
    extern teamColor selectedTeamColor;
    extern std::array<std::string, 10>* autonFunctionNames;
    extern void (*(*autonFunctions)[])();
//Arrays
    extern std::array<std::string, 5> teamOptions;
    extern std::array<teamColor, 5> teamColors;
    extern std::array<std::string, 10> redAutons;
    extern std::array<std::string, 10> blueAutons;
    extern std::array<std::string, 10> skillsAutons;
    extern std::array<std::string, 10> testingAutons;
    extern void (*autonRedFunctions[])();
    extern void (*autonBlueFunctions[])();
    extern void (*autonSkillsFunctions[])();
    extern void (*autonTestingFunctions[])();
//Structs
    struct autonSelectorOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> moveSelectionUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> moveSelectionDown = std::nullopt;
        std::optional<pros::controller_digital_e_t> select = pros::E_CONTROLLER_DIGITAL_A;
    };
//Functions
    void printTeamSelection ();
    void printAutons(std::array<std::string, 10> autons);
    void teamSelectionUp(bool button);
    void teamSelectionDown(bool button);
    void autonSelectionUp(bool button, std::array<std::string, 10> autons);
    void autonSelectionDown(bool button, std::array<std::string, 10> autons);
    void autonSelector(const struct autonSelectorOptions& options = {});