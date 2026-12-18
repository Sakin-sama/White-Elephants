#include "/games/gamesHelpers.hpp"

namespace games {
    int cursorY = 0;
    int cursorX = 0;

    void clearlcdLines (int start, int end) {
        for (int i = std::max(start,0); i <= std::min(end,8); i++) {
            pros::lcd::clear_line(i);
        }
    }

    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType) {
        if (button) {
            if (pressType == ButtonPressTypes::NEW_PRESS) {
                return master.get_digital_new_press(*button);
            }

            if (pressType == ButtonPressTypes::NEW_RELEASE) {
                return master.get_digital_new_release(*button);
            }

            return master.get_digital(*button);
        }

        return false;
    }

    bool buttonStatus(const pros::controller_digital_e_t& button, const enum ButtonPressTypes& pressType) {
            if (pressType == ButtonPressTypes::NEW_PRESS) {
                return master.get_digital_new_press(button);
            }

            if (pressType == ButtonPressTypes::NEW_RELEASE) {
                return master.get_digital_new_release(button);
            }

            return master.get_digital(button);

        return false;
    }

    void moveCursorUp(int lowerBound, int upperBound, bool doesCursorLoop) {
        if (games::cursorY > lowerBound) {
            games::cursorY--;
        } else if (doesCursorLoop) {
            games::cursorY = upperBound;
        }
    }

    void moveCursorDown(int lowerBound, int upperBound, bool doesCursorLoop) {
        if (games::cursorY < upperBound) {
            games::cursorY++;
        } else if (doesCursorLoop) {
            games::cursorY = lowerBound;
        }
    }
}