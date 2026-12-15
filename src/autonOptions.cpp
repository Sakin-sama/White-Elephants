#include "autonOptions.hpp"

// Auton names
    std::array<std::string, autonCategoryAmounts::redAutonRouteAmount> redAutonNames = {
        "Go right red",
        "N/A 1",
        "N/A 2"
    };

    std::array<std::string, autonCategoryAmounts::blueAutonRouteAmount> blueAutonNames = {
        //Set to name of corresponding function
        "Go right blue",
        "N/A 1",
        "N/A 2"
    };

    std::array<std::string, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonNames = {
        //Set to name of corresponding function
        "Skills full",
        "Skills park",
        "N/A 1"
    };

    std::array<std::string, autonCategoryAmounts::testingAutonRouteAmount> testingAutonNames = {
        //Set to name of corresponding function
        "Testing PID",
        "N/A 1",
        "N/A 2"
    };

// Auton pointers
    std::array<functionPointer, autonCategoryAmounts::redAutonRouteAmount> redAutonFunctions = {
        //Set to name of corresponding function
        goRightRed,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::blueAutonRouteAmount> blueAutonFunctions = {
        //Set to name of corresponding function
        goRightBlue,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonFunctions = {
        //Set to name of corresponding function
        skillsAuton,
        skillsParkAuton,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::testingAutonRouteAmount> testingAutonFunctions = {
        //Set to name of corresponding function
        testingPID,
        nullptr,
        nullptr
    };
