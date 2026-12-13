#include "globals.hpp"
#include "autons.hpp"

// Auton selection amount
    struct autonCategoryAmounts {
        static constexpr int redAutonRouteAmount = 3;
        static constexpr int blueAutonRouteAmount = 3;
        static constexpr int skillsAutonRouteAmount = 3;
        static constexpr int testingAutonRouteAmount = 3;
    };
// Arrays
    extern std::array<std::string, autonCategoryAmounts::redAutonRouteAmount> redAutonNames;
    extern std::array<std::string, autonCategoryAmounts::blueAutonRouteAmount> blueAutonNames;
    extern std::array<std::string, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonNames;
    extern std::array<std::string, autonCategoryAmounts::testingAutonRouteAmount> testingAutonNames;
    using functionPointer = void(*)();
    extern std::array<functionPointer, autonCategoryAmounts::redAutonRouteAmount> redAutonFunctions;
    extern std::array<functionPointer, autonCategoryAmounts::blueAutonRouteAmount> blueAutonFunctions;
    extern std::array<functionPointer, autonCategoryAmounts::skillsAutonRouteAmount> skillsAutonFunctions;
    extern std::array<functionPointer, autonCategoryAmounts::testingAutonRouteAmount> testingAutonFunctions;