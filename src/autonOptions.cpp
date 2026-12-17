#include "autonOptions.hpp"

// Auton names
    std::vector<std::string> redAutonNames = {
        "Go right red",
        "N/A 1",
        "N/A 2"
    };

    std::vector<std::string> blueAutonNames = {
        //Set to name of corresponding function
        "Go right blue",
        "N/A 1",
        "N/A 2"
    };

    std::vector<std::string> skillsAutonNames = {
        //Set to name of corresponding function
        "Skills full",
        "Skills park",
        "N/A 1"
    };

    std::vector<std::string> testingAutonNames = {
        //Set to name of corresponding function
        "Testing PID",
        "N/A 1",
        "N/A 2"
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
        goRightBlue,
        nullptr,
        nullptr
    };

    std::vector<functionPointer> skillsAutonFunctions = {
        //Set to name of corresponding function
        skillsAuton,
        skillsParkAuton,
        nullptr
    };

    std::vector<functionPointer> testingAutonFunctions = {
        //Set to name of corresponding function
        testingPID,
        nullptr,
        nullptr
    };