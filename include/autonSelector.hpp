#include "globals.hpp"
#include "helpers.hpp"
#include <array>
#include <string>
#include <variant>

using functionPointer = void(*)();
//Classes
    enum class teamColor {
        RED,
        BLUE,
        SKILLS,
        TESTING,
        NONE
    };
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
    struct autonCategoryAmount {
        static constexpr int blueAutonAmount = 5;
        static constexpr int redAutonAmount = 5;
        static constexpr int skillsAutonAmount = 2;
        static constexpr int testingAutonAmount = 3;
    };
//Variables
    extern int autonSelection;
    extern int autonSelectionScrollAmount;
    extern int teamSelection;
    extern teamColor selectedTeamColor;
//Auton category amounts decided
    const autonCategoryAmount givenAutonCategoryAmount = {
        
    };
//Arrays
    extern std::array<std::string, 5> teamOptions;
    extern std::array<teamColor, 5> teamColors;
    extern std::array<std::string, givenAutonCategoryAmount.redAutonAmount> redAutonNames;
    extern std::array<functionPointer, givenAutonCategoryAmount.redAutonAmount> autonRedFunctions;
    extern std::array<std::string, givenAutonCategoryAmount.blueAutonAmount> blueAutonNames;
    extern std::array<functionPointer, givenAutonCategoryAmount.blueAutonAmount> autonBlueFunctions;
    extern std::array<std::string, givenAutonCategoryAmount.skillsAutonAmount> skillsAutonNames;
    extern std::array<functionPointer, givenAutonCategoryAmount.skillsAutonAmount> autonSkillsFunctions;
    extern std::array<std::string, givenAutonCategoryAmount.testingAutonAmount> testingAutonNames;
    extern std::array<functionPointer, givenAutonCategoryAmount.testingAutonAmount> autonTestingFunctions;
//Variant pointers
    extern std::variant<std::array<std::string, givenAutonCategoryAmount.redAutonAmount>*,
                 std::array<std::string, givenAutonCategoryAmount.blueAutonAmount>*,
                 std::array<std::string, givenAutonCategoryAmount.skillsAutonAmount>*,
                 std::array<std::string, givenAutonCategoryAmount.testingAutonAmount>*,
                 std::monostate
                 > autonFunctionNames;
    extern std::variant<std::array<functionPointer, givenAutonCategoryAmount.redAutonAmount>*,
                 std::array<functionPointer, givenAutonCategoryAmount.blueAutonAmount>*,
                 std::array<functionPointer, givenAutonCategoryAmount.skillsAutonAmount>*,
                 std::array<functionPointer, givenAutonCategoryAmount.testingAutonAmount>*,
                 std::monostate
                 > autonFunctions;
//Functions
    void printTeamSelection ();
    void printAutons(std::array<std::string, 10> autons);
    void teamSelectionUp(bool button);
    void teamSelectionDown(bool button);
    void autonSelectionUp(bool button, std::array<std::string, 10> autons);
    void autonSelectionDown(bool button, std::array<std::string, 10> autons);
    void autonSelector(const struct autonSelectorOptions& options = {});