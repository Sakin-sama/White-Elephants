#include "autonOptions.hpp"
#include "autons.hpp"
#include <array>

// Auton names
    std::array<std::string, autonCategoryAmounts::redAutonRouteAmount> redAutons = {
        "Go right red",
        "N/A 1",
        "N/A 2"
    };

    std::array<std::string, autonCategoryAmounts::blueAutonRouteAmount> blueAutons = {
        //Set to name of corresponding function
        "Go right blue",
        "N/A 1",
        "N/A 2"
    };

    std::array<std::string, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutons = {
        //Set to name of corresponding function
        "Skills full",
        "Skills park",
        "N/A 1"
    };

    std::array<std::string, autonCategoryAmounts::testingAutonRouteAmount> testingAutons = {
        //Set to name of corresponding function
        "Testing PID",
        "N/A 1",
        "N/A 2"
    };

// Auton pointers
    std::array<functionPointer, autonCategoryAmounts::redAutonRouteAmount> autonRedFunctions = {
        //Set to name of corresponding function
        goRightRed,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::blueAutonRouteAmount> autonBlueFunctions = {
        //Set to name of corresponding function
        goRightBlue,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::skillsAutonRouteAmount> autonSkillsFunctions = {
        //Set to name of corresponding function
        skillsAuton,
        skillsParkAuton,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::testingAutonRouteAmount> autonTestingFunctions = {
        //Set to name of corresponding function
        testingPID,
        nullptr,
        nullptr
    };
