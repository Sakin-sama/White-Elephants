#include "autonOptions.hpp"

// Auton names
    std::array<std::string, autonCategoryAmounts::redAutonRouteAmount> redAutonNames = {
        "Go right red",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 3"
    };

    std::array<std::string, autonCategoryAmounts::blueAutonRouteAmount> blueAutonNames = {
        //Set to name of corresponding function
        "Go right blue",
        "N/A 1",
        "N/A 2",
        "N/A 3",
        "N/A 4",
        "N/A 5",
        "N/A 6",
        "N/A 7",
        "N/A 8",
        "N/A 9",
        "N/A 10",
        "N/A 11",
        "N/A 12",
        "N/A 13",
        "N/A 14"
    };

    std::array<std::string, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonNames = {
        //Set to name of corresponding function
        "Skills full"
    };

    std::array<std::string, autonCategoryAmounts::testingAutonRouteAmount> testingAutonNames = {
        //Set to name of corresponding function

    };

// Auton pointers
    std::array<functionPointer, autonCategoryAmounts::redAutonRouteAmount> redAutonFunctions = {
        //Set to name of corresponding function
        goRightRed,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::blueAutonRouteAmount> blueAutonFunctions = {
        //Set to name of corresponding function
        goRightBlue,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr,
        nullptr
    };

    std::array<functionPointer, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonFunctions = {
        //Set to name of corresponding function
        skillsAuton
    };

    std::array<functionPointer, autonCategoryAmounts::testingAutonRouteAmount> testingAutonFunctions = {
        //Set to name of corresponding function
        
    };
