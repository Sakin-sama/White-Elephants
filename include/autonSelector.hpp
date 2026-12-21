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
    extern int teamSelection;
    extern bool autonSelected;
    extern const int GAMES_SELECTED;
//Structs
    struct autonSelectorOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> moveSelectionUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> moveSelectionDown = std::nullopt;
        pros::controller_digital_e_t select = pros::E_CONTROLLER_DIGITAL_A;
        std::optional<pros::controller_digital_e_t> backOut = std::nullopt;
        std::optional<pros::controller_digital_e_t> gamesButton = std::nullopt;
    };
    struct autonCategoryStruct {
        std::string name;
        teamColor color;
        std::vector<std::string> autonCategoryNames;
        std::vector<functionPointer> autonCategoryFunctions;
    };
//Vectors
    extern std::vector<autonCategoryStruct> autonCategoryOptions;
//Functions
    void clear0AutonCategories ();
    void printCategorySelection ();
    void categorySelectionUp(bool button);
    void categorySelectionDown(bool button);
    void categorySelectionMenu(const struct autonSelectorOptions& options, std::vector<std::string>& names);
    void printAutons(std::vector<std::string>& autons);
    void autonSelectionUp(bool button, std::vector<std::string>& autons);
    void autonSelectionDown(bool button, std::vector<std::string>& autons);
    void autonSelector(const struct autonSelectorOptions& options = {});
    void autonSelectionMenu(const struct autonSelectorOptions& options, std::vector<std::string>& names);