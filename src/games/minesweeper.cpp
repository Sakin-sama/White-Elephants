#include "/games/minesweeper.hpp"

namespace minesweeper {

    const std::array<int, 2> maxGridSize = {7, 15};
    const std::array<int, 2> minGridSize = {2, 2};
    std::array<int, 2> gridSize = {7, 15};
    int mineCount = 16;
    minesweeperDifficulty difficulty = minesweeperDifficulty::MEDIUM;

    const Matrix<int, 3, 3> minesweeperTemplateDifficulties = {
        {7,15,16},
        {7,15,16},
        {7,15,16}
    };

    const minesweeperControls controls = {
        .moveUp = pros::E_CONTROLLER_DIGITAL_UP,
        .moveDown = pros::E_CONTROLLER_DIGITAL_DOWN,
        .select = pros::E_CONTROLLER_DIGITAL_A,
        .incrementer = pros::E_CONTROLLER_DIGITAL_RIGHT,
        .decrementer = pros::E_CONTROLLER_DIGITAL_LEFT
    };

    const std::map<minesweeperDifficulty, std::string> difficultyToStringMap = {
        {minesweeperDifficulty::EASY, "Easy"},
        {minesweeperDifficulty::MEDIUM, "Medium"},
        {minesweeperDifficulty::HARD, "Hard"},
        {minesweeperDifficulty::CUSTOM, "Custom"}
    };

    void minesweeperCode() {
        minesweeper::startMenu();
    }

    void startMenu() {
        games::cursorY = 7;
        while (true) {
            games::clearlcdLines();
            pros::lcd::print(0, "Minesweeper");
            pros::lcd::print(6, " Settings");
            pros::lcd::print(7, " Start game");
            for (int i = 6; i <= 7; i++) {
                if (i == games::cursorY) {
                pros::lcd::print(i, ">");
                } else {
                    pros::lcd::print(i, " ");
                }
            }
            if (games::buttonStatus(minesweeper::controls.moveUp)) games::moveCursorUp(6, 7);
            if (games::buttonStatus(minesweeper::controls.moveDown)) games::moveCursorDown(6, 7);
            if (games::buttonStatus(minesweeper::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
                switch (games::cursorY) {
                    case 6:
                        minesweeper::openSettings();
                    break;

                    case 7:
                        return;
                }
            }
        }
    }

    void openSettings() {
        games::cursorY = 2;
        while (true) {
            games::clearlcdLines();
            pros::lcd::print(0, "Minesweeper settings");
            pros::lcd::print(2, " Difficulty: %s", difficultyToStringMap.at(minesweeper::difficulty).c_str());
            pros::lcd::print(3, " Grid dimensions: %dx%d", minesweeper::gridSize[0], minesweeper::gridSize[1]);
            pros::lcd::print(4, " Mine amount: %d", minesweeper::mineCount);
            pros::lcd::print(5, " Back to menu");
            if (games::buttonStatus(minesweeper::controls.moveUp, games::ButtonPressTypes::NEW_RELEASE)) games::moveCursorUp(2, 5);
            if (games::buttonStatus(minesweeper::controls.moveDown, games::ButtonPressTypes::NEW_RELEASE)) games::moveCursorDown(2, 5);
            if (games::buttonStatus(minesweeper::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
                switch (games::cursorY) {
                    case 2:
                        minesweeper::difficultySelection();
                    break;

                    case 3:
                        minesweeper::gridSizeSelection();
                    break;

                    case 4:
                        minesweeper::mineCountSelection();
                    break;

                    case 5:
                        return;
                }
            }
        }
    }

    void difficultySelection() {
        while (!games::buttonStatus(minesweeper::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
            if (games::buttonStatus(minesweeper::controls.incrementer, games::ButtonPressTypes::NEW_RELEASE)) {
                switch (minesweeper::difficulty) {
                    case minesweeper::minesweeperDifficulty::EASY:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::MEDIUM);
                    break;
                    
                    case minesweeper::minesweeperDifficulty::MEDIUM:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::HARD);
                    break;
                    
                    case minesweeper::minesweeperDifficulty::HARD:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::EASY);
                    break;

                    case minesweeper::minesweeperDifficulty::CUSTOM:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::MEDIUM);
                    break;
                }
                games::clearlcdLines(2, 4);
                pros::lcd::print(2, ">Difficulty: %s", difficultyToStringMap.at(minesweeper::difficulty).c_str());
                pros::lcd::print(3, " Grid dimensions: %dx%d", minesweeper::gridSize[0], minesweeper::gridSize[1]);
                pros::lcd::print(4, " Mine amount: %d", minesweeper::mineCount);
            }
            if (games::buttonStatus(minesweeper::controls.decrementer, games::ButtonPressTypes::NEW_RELEASE)) {
                switch (minesweeper::difficulty) {
                    case minesweeper::minesweeperDifficulty::EASY:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::HARD);
                    break;

                    case minesweeper::minesweeperDifficulty::MEDIUM:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::EASY);
                    break;
                    
                    case minesweeper::minesweeperDifficulty::HARD:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::MEDIUM);
                    break;

                    case minesweeper::minesweeperDifficulty::CUSTOM:
                        applyDifficultyTemplate(minesweeper::minesweeperDifficulty::MEDIUM);
                    break;
                }
                games::clearlcdLines(2, 4);
                pros::lcd::print(2, ">Difficulty: %s", difficultyToStringMap.at(minesweeper::difficulty).c_str());
                pros::lcd::print(3, " Grid dimensions: %dx%d", minesweeper::gridSize[0], minesweeper::gridSize[1]);
                pros::lcd::print(4, " Mine amount: %d", minesweeper::mineCount);
            }
            pros::delay(25);
        }
    }

    void gridSizeSelection() {
        minesweeper::difficulty = minesweeper::minesweeperDifficulty::CUSTOM;
        pros::lcd::print(2, " Difficulty: %s", difficultyToStringMap.at(minesweeper::difficulty).c_str());
        while (!games::buttonStatus(minesweeper::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
            if (games::buttonStatus(minesweeper::controls.moveUp, games::ButtonPressTypes::NEW_RELEASE)) gridSize[0] = std::min(++gridSize[0], maxGridSize[0]);
            if (games::buttonStatus(minesweeper::controls.moveDown, games::ButtonPressTypes::NEW_RELEASE)) gridSize[0] = std::max(--gridSize[0], minGridSize[0]);
            if (games::buttonStatus(minesweeper::controls.incrementer, games::ButtonPressTypes::NEW_RELEASE)) gridSize[1] = std::min(++gridSize[1], maxGridSize[1]);
            if (games::buttonStatus(minesweeper::controls.decrementer, games::ButtonPressTypes::NEW_RELEASE)) gridSize[1] = std::max(--gridSize[1], minGridSize[1]);
            minesweeper::mineCount = std::min(minesweeper::mineCount, (gridSize[0] * gridSize[1]) - 1);
            pros::lcd::print(3, ">Grid dimensions: %dx%d", minesweeper::gridSize[0], minesweeper::gridSize[1]);
            pros::lcd::print(4, " Mine amount: %d", minesweeper::mineCount);
            pros::delay(25);
        }
    }

    void mineCountSelection() {
        minesweeper::difficulty = minesweeper::minesweeperDifficulty::CUSTOM;
        pros::lcd::print(2, " Difficulty: %s", difficultyToStringMap.at(minesweeper::difficulty).c_str());
        while (!games::buttonStatus(minesweeper::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
            if (games::buttonStatus(minesweeper::controls.incrementer, games::ButtonPressTypes::NEW_RELEASE)) minesweeper::mineCount = std::min(++minesweeper::mineCount, (gridSize[0] * gridSize[1]) - 1);
            if (games::buttonStatus(minesweeper::controls.decrementer, games::ButtonPressTypes::NEW_RELEASE)) minesweeper::mineCount = std::max(--minesweeper::mineCount, 1);
            pros::lcd::print(4, ">Mine amount: %d", minesweeper::mineCount);
            pros::delay(25);
        }
    }

    void applyDifficultyTemplate(minesweeper::minesweeperDifficulty newDifficulty) {
        minesweeper::difficulty = newDifficulty;
        int row;
        switch (minesweeper::difficulty) {
            case minesweeper::minesweeperDifficulty::EASY:
                row = 0;
            break;

            case minesweeper::minesweeperDifficulty::MEDIUM:
                row = 1;
            break;

            case minesweeper::minesweeperDifficulty::HARD:
                row = 2;
            break;
        }
        gridSize = {minesweeperTemplateDifficulties.getRow(row)[0], minesweeperTemplateDifficulties.getRow(row)[1]};
        minesweeper::mineCount = minesweeperTemplateDifficulties.getRow(row)[2];
    }
}