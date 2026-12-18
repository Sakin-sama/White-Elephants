#include "/games/gamesHelpers.hpp"

namespace snake {
    struct snakeControls {
        pros::controller_digital_e_t moveUp;
        pros::controller_digital_e_t moveDown;
        pros::controller_digital_e_t moveRight;
        pros::controller_digital_e_t moveLeft;
        pros::controller_digital_e_t select;
    };

    extern const snakeControls controls;
    extern Matrix<int, 8, 16> snakeMap;
    extern std::vector<games::point> snakeBodyLocations;
    extern std::array<int, 2> snakeDirection;
    extern bool snakeGrows;
    extern bool snakeDead;
    extern bool snakeWon;
    extern int score;

    void snakeCode();
    void snakeMenu();
    void runSnake();
    void moveSnake();
    void manageFood();
    void checkSnakeDirection();
    void drawRow(int row);
}