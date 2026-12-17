#include "globals.hpp"

//Classes
    template<typename T, size_t rows, size_t columns>
    class Matrix {
        private:
            std::array<std::array<T, columns>, rows> data = {};

        public:
            Matrix() = default;

            Matrix(std::array<std::array<T, columns>, rows> values) : data(values) {}

            constexpr size_t size() const {
                return columns * rows;
            }

            std::array<T, columns> getRow(size_t rowNumber) const {
                return data[rowNumber];
            }

            std::array<T, rows> getColumn(size_t columnNumber) const {
                std::array<T, rows> column = {};
                for (size_t i = 0; i < rows; i++) {
                    column[i] = data[i][columnNumber];
                }
                return column;
            }

            T getValue(size_t row, size_t column) const {
                return data[row][column];
            }

            void setRow(size_t rowNumber, const std::array<T, columns>& newData) {
                data[rowNumber] = newData;
            }

            void setColumn(size_t columnNumber, const std::array<T, rows>& newData) {
                for (size_t i = 0; i < rows; i++) {
                    data[i][columnNumber] = newData[i];
                }
            }

            void setValue(size_t row, size_t column, T value) {
                data[row][column] = value;
            }
    };

    enum class ButtonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };

//Variables
    extern float drivetrainVelocityConstant;
    extern float currentDriveVelocityMultiplier;
    extern const std::array<int, 2> clawPositions;
    extern int clawStage;
//Structs
    struct motorControlOptions {
        /*
        Do NOT touch the assigned type   |           | change amount and  | do not change
                                         v           v names as needed    v given value
        */
        std::optional<pros::controller_digital_e_t> intakeForward = std::nullopt;
        std::optional<pros::controller_digital_e_t> intakeBackward = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> liftDown = std::nullopt;
        std::optional<pros::controller_digital_e_t> clawUp = std::nullopt;
        std::optional<pros::controller_digital_e_t> clawDown = std::nullopt;
        std::optional<pros::controller_digital_e_t> clawIn = std::nullopt;
        std::optional<pros::controller_digital_e_t> clawOut = std::nullopt;
    };
    struct motorVoltageOptions {
        double intakeVoltage = 100;
        double liftVoltage = 100;
        double clawRotationVoltage = 100;
        double clawIntakeVoltage = 100;
    };
    struct motorVelocityOptions {
        double intakeVelocity = 200;
        double liftVelocity = 200;
        double clawRotationVelocity = 200;
        double clawIntakeVelocity = 200;
    };
    
//Functions (can make own, ask for help as needed)
    //Miscellaneous helpers
        double motorVoltage(double givenVoltage);
        float drivetrainVelocityModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt);
        bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType = ButtonPressTypes::HELD);
    //Related to motors (use motorControls, do not remove it)
        void motorControls(const struct motorControlOptions& options = {}, const struct motorVoltageOptions& voltageOptions = {}, const struct motorVelocityOptions& velocityOptions = {});
        void intakeControl(bool forward, bool backward, double intakeVoltage, double clawIntakeVoltage);
        void liftControl(bool up, bool down, double liftVelocity, double liftVoltage);
        void clawControl(bool up, bool down, bool in, bool out, double clawRotationVelocity, double clawIntakeVelocity, double liftVelocity, double clawRotationVoltage, double clawIntakeVoltage, double liftVoltage);
    //Macro
        void macroManager();
        void macro();
        bool checkMacroStatus();
