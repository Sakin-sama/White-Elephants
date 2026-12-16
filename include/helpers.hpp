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

    enum class ThreadStatus {
        RUNNING,
        STOPPING,
        NOT_RUNNING
    };
//Variables
    extern float drivetrainSpeedConstant;
    extern float currentDriveSpeedMultiplier;
    extern const std::array<int, 2> clawPositions;
    extern int clawStage;
    extern std::array<std::atomic<ThreadStatus>, 22> motorPIDThreadTracker;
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
        double intakeVoltage = 127;
        double liftVoltage = 127;
        double clawRotationVoltage = 127;
        double clawIntakeVoltage = 127;
    };
    struct motorVelocityOptions {
        double intakeVelocity = 0;
        double liftVelocity = 0;
        double clawRotationVelocity = 0;
        double clawIntakeVelocity = 0;
    };
    

    struct motorPIDValues {
        double kP = 1;
        double kI = 0;
        double kD = 0.1;
        double maxVelocity = 127.0;
        double minVelocity = 0.0;
    };

    struct buttonInput {
        pros::controller_digital_e_t button;
        ButtonPressTypes pressType = ButtonPressTypes::HELD;
    };

    struct motorPIDConditions {
        bool isAnyExitCondition = true;
        std::optional<double> errorExitCondition = 5;
        std::optional<int> timeoutExitCondition = 10000;
        std::vector<buttonInput> buttonsExitCondition = {};
    };

    struct motorPIDSensor {
        pros::Rotation *rotationSensor = nullptr;
        pros::Motor *motorSensor = nullptr;
    };

    struct motorGroupPIDSensor {
        pros::Rotation *rotationSensor = nullptr;
        pros::MotorGroup *motorGroupSensor = nullptr;
    };
//Functions (can make own, ask for help as needed)
    //Miscellaneous helpers
        double motorVoltage(double givenVoltage);
        float drivetrainVelocityModifier(const std::optional<pros::controller_digital_e_t>& button = std::nullopt);
        bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum ButtonPressTypes& pressType = ButtonPressTypes::HELD);
        bool exitConditionPID(const double currentPosition, const double desiredPosition, const int time, const motorPIDConditions exitConditions);
        double returnP(const double desiredPosition, const double currentPosition);
        double returnI(const double previousI, const double previousPosition, const double currentPosition, const double desiredPosition);
        double returnD(const double currentPosition, const double previousPosition);
        void motorPID(pros::Motor& motor, const double desiredPosition, motorPIDSensor sensor = {}, const struct motorPIDValues PID = {}, const struct motorPIDConditions exitConditions = {});
        void motorPID(pros::MotorGroup& motor, const double desiredPosition, motorGroupPIDSensor sensor = {}, const struct motorPIDValues PID = {}, const struct motorPIDConditions exitConditions = {});
    //Related to motors (use motorControls, do not remove it)
        void motorControls(const struct motorControlOptions& options = {}, const struct motorVoltageOptions& voltageOptions = {}, const struct motorVelocityOptions& velocityOptions = {});
        void intakeControl(bool forward, bool backward, double velocity);
        void liftControl(bool up, bool down, double liftVelocity);
        void clawControl(bool up, bool down, bool in, bool out, double clawRotationVelocity, double clawIntakeVelocity, double liftVelocity);
    //Macro
        void macroManager();
        void macro();
        bool checkMacroStatus();
