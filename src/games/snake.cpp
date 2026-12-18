#include "games/snake.hpp"
#include "games/gamesHelpers.hpp"
#include "globals.hpp"
#include "pros/llemu.hpp"

namespace snake {
    const snakeControls controls = {
        .moveUp = pros::E_CONTROLLER_DIGITAL_UP,
        .moveDown = pros::E_CONTROLLER_DIGITAL_DOWN,
        .moveRight = pros::E_CONTROLLER_DIGITAL_RIGHT,
        .moveLeft = pros::E_CONTROLLER_DIGITAL_LEFT,
        .select = pros::E_CONTROLLER_DIGITAL_A
    };

    std::array<int, 2> snakeDirection;
    std::vector<games::point> snakeBodyLocations;
    Matrix<int, 8, 16> snakeMap;
    bool snakeGrows = false;
    bool snakeDead = false;
    bool snakeWon = false;
    int score = 2;

    void snakeCode() {
        snake::snakeMenu();
        snake::runSnake();
    }

    void snakeMenu() {
        games::cursorY = 7;
        while (true) {
            pros::lcd::print(0, "Snake");
            pros::lcd::print(7, " Start game");
            for (int i = 7; i <= 7; i++) {
                if (i == games::cursorY) {
                pros::lcd::print(i, ">");
                } else {
                    pros::lcd::print(i, " ");
                }
            }
            if (games::buttonStatus(snake::controls.moveUp)) games::moveCursorUp(7, 7);
            if (games::buttonStatus(snake::controls.moveDown)) games::moveCursorDown(7, 7);
            if (games::buttonStatus(snake::controls.select, games::ButtonPressTypes::NEW_RELEASE)) {
                switch (games::cursorY) {
                    case 7:
                        return;
                }
            }
            pros::delay(50);
        }
    }

    void runSnake() {
        snake::snakeMap.setValue(4, 6, 1);
        snake::snakeMap.setValue(4, 7, 1);
        snake::snakeMap.setValue(4, 12, 2);
        snake::snakeBodyLocations = {{6,4},{7,4}};
        snake::snakeDirection = {1,0};
        for (int row = 0; row < 8; row++) {
            drawRow(row);
        }
        while (!snake::snakeDead && !snake::snakeWon) {
            snake::checkSnakeDirection();
            snake::manageFood();
            snake::moveSnake();
            if (snake::score == 128) {
                snake::snakeWon = true;
            }
            pros::delay(400);
        }
        games::clearlcdLines();
        if (snake::snakeWon) {
            pros::lcd::print(0, "You win!");
        } else if (snake::snakeDead) {
            pros::lcd::print (0, "You lose!");
        } else {
            pros::lcd::print(0, "ERROR: Game end case unknown");
        }
        pros::lcd::print(1, "Score: %d", snake::score);
    }

    void moveSnake() {
        if (!snake::snakeGrows) {
            snake::snakeMap.setValue(snake::snakeBodyLocations.front().y, snake::snakeBodyLocations.front().x, 0);
            snake::snakeBodyLocations.erase(snake::snakeBodyLocations.begin());
            drawRow(snake::snakeBodyLocations.front().y);
        }
        snake::snakeBodyLocations.push_back({snake::snakeBodyLocations.back().x + snake::snakeDirection[0], snake::snakeBodyLocations.back().y + snake::snakeDirection[1]});
        if (snake::snakeMap.getValue(snake::snakeBodyLocations.back().y, snake::snakeBodyLocations.back().x) == 1 ||
            std::clamp(snake::snakeBodyLocations.back().y, 0 ,7) != snake::snakeBodyLocations.back().y ||
            std::clamp(snake::snakeBodyLocations.back().x, 0 ,15) != snake::snakeBodyLocations.back().x) {snake::snakeDead = true; return;}
        if (snake::snakeMap.getValue(snake::snakeBodyLocations.back().y, snake::snakeBodyLocations.back().x) == 2) snake::snakeGrows = true;
        snake::snakeMap.setValue(snake::snakeBodyLocations.back().y, snake::snakeBodyLocations.back().x, 1);
        drawRow(snake::snakeBodyLocations.back().y);
    }

    void manageFood() {
        if (!snake::snakeGrows) {
            return;
        }
        snake::score++;
        snake::snakeGrows = false;
        int x;
        int y;
        do {
            x = rand() % 16;
            y = rand() % 8;
        } while (snake::snakeMap.getValue(y, x) != 0);
        snake::snakeMap.setValue(y, x, 2);
        drawRow(y);
    }

    void checkSnakeDirection() {
        if (games::buttonStatus(snake::controls.moveUp) && snake::snakeDirection[1] != 1) snake::snakeDirection = {0, -1};
        if (games::buttonStatus(snake::controls.moveDown) && snake::snakeDirection[1] != -1) snake::snakeDirection = {0, 1};
        if (games::buttonStatus(snake::controls.moveRight) && snake::snakeDirection[0] != -1) snake::snakeDirection = {1, 0};
        if (games::buttonStatus(snake::controls.moveLeft) && snake::snakeDirection[0] != 1) snake::snakeDirection = {-1, 0};
    }

    void drawRow(int row) {
        std::string output = "";
        for (int column = 0; column < 16; column++) {
            int value = snake::snakeMap.getValue(row, column);
            if (value == 1) {
                output += "#";
            }
            else if (value == 2) {
                output += "*";
            }
            else {
                output += " ";
            }
        }
        pros::lcd::print(row, "%s", output.c_str());
    }
}