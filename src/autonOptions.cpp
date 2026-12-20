#include "autonOptions.hpp"

// Auton names
    std::vector<std::string> redAutonNames = {
        "Right red",
        "N/A 1",
        "N/A 2"
    };

    std::vector<std::string> blueAutonNames = {
        //Set to name of corresponding function
        "Right blue (3-pin)",
        "Right blue (2-pin)",
        "N/A 2"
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
        nullptr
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