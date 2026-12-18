#include "/games/gameOptions.hpp"

std::vector<std::string> gameNames = {
    "minesweeper",
    "Snake"
};

std::vector<functionPointer> gameFunctions = {
    minesweeper::minesweeperCode,
    snake::snakeCode
};