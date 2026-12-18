#include "/games/gamesHelpers.hpp"

namespace minesweeper {
    struct minesweeperControls {
        pros::controller_digital_e_t moveUp;
        pros::controller_digital_e_t moveDown;
        pros::controller_digital_e_t select;
        pros::controller_digital_e_t incrementer;
        pros::controller_digital_e_t decrementer;
    };

    enum class minesweeperDifficulty {
        EASY,
        MEDIUM,
        HARD,
        CUSTOM
    };

    extern const std::array<int, 2> minGridSize;
    extern const std::array<int, 2> maxGridSize;
    extern std::array<int, 2> gridSize;
    extern int mineCount;
    extern const std::map<minesweeperDifficulty, std::string> difficultyToStringMap;
    extern const Matrix<int, 3, 3> minesweeperTemplateDifficulties;
    extern minesweeperDifficulty difficulty;
    extern const minesweeperControls controls;

    void minesweeperCode();
    void startMenu();
    void openSettings();
    void difficultySelection();
    void gridSizeSelection();
    void mineCountSelection();
    void applyDifficultyTemplate(minesweeper::minesweeperDifficulty newDifficulty);
}