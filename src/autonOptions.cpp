#include "autonOptions.hpp"

// Auton names
    std::vector<std::string> redAutonNames = {
        "Right (3-pin)",
        "Right (2-pin)",
        "Right (1-pin)"
    };

    std::vector<std::string> blueAutonNames = {
        //Set to name of corresponding function
        "Right (3-pin)",
        "Right (2-pin)",
        "Right (1-pin)"
    };

    std::vector<std::string> skillsAutonNames = {
        //Set to name of corresponding function
        "Skills full",
        "N/A 1",
        "N/A 2"
    };

    std::vector<std::string> testingAutonNames = {
        //Set to name of corresponding function
        "N/A",
        "N/A",
        "N/A"
    };

// Auton pointers
    std::vector<functionPointer> redAutonFunctions = {
        //Set to name of corresponding function
        goRightRed,
        nullptr,
        nullptr
    };

    std::vector<functionPointer> blueAutonFunctions = {
        //Set to name of corresponding function
        goRightBlue3Pin,
        goRightBlue2Pin,
        goRightBlue1Pin
    };

    std::vector<functionPointer> skillsAutonFunctions = {
        //Set to name of corresponding function
        skillsAuton,
        nullptr,
        nullptr
    };

    std::vector<functionPointer> testingAutonFunctions = {
        //Set to name of corresponding function
        nullptr,
        nullptr,
        nullptr
    };