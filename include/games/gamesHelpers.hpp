#pragma once
#include "globals.hpp"
#include <array>
#include <stdexcept>
#include <string>
#include <algorithm>
#include <optional>
#include <initializer_list>
#include <map>

template<typename T, int columns, int rows>
class Matrix {
    private:
    std::array<std::array<T, columns>, rows> data;

    public:
    Matrix () : data({}) {}

    Matrix (const std::initializer_list<std::initializer_list<T>>& initialData)
    : data({})
    {
        if (initialData.size() != rows) {
            throw std::invalid_argument("Incorrect row count");
        }

        int i = 0;
        for (const std::initializer_list<T>& row : initialData) {
            if (row.size() != columns) {
                throw std::invalid_argument("Incorrect column count");
            }
            int j = 0;
            for (const T& value : row) {
                data[i][j] = value;
                j++;
            }
            i++;
        }
    }

    std::array<T, columns> getRow(int rowNumber) const {
        return data[rowNumber];
    }

    std::array<T, rows> getColumn(int columnNumber) const {
        std::array<T, rows> column = {};
        for (int i = 0; i < rows; i++) {
            column[i] = data[i][columnNumber];
        }
        return column;
    }

    T getValue(int rowNumber, int columnNumber) const {
        return data[rowNumber][columnNumber];
    }

    void setRow(int rowNumber, const std::array<T, columns>& row) {
        data[rowNumber] = row;
    }

    void setColumn(int columnNumber, const std::array<T, rows>& column) {
        for (int i = 0; i < rows; i++) {
            data[i][columnNumber] = column[i];
        }
    }

    void setValue(int rowNumber, int columnNumber, const T& value) {
        data[rowNumber][columnNumber] = value;
    }
};

namespace games {
    enum class ButtonPressTypes {
        HELD,
        NEW_PRESS,
        NEW_RELEASE
    };

    struct point {
        int x;
        int y;
    };

    extern int cursorY;
    extern int cursorX;
    
    void clearlcdLines(int start = 0, int end = 7);
    void moveCursorUp(int lowerBound, int upperBound, bool doesCursorLoop = false);
    void moveCursorDown(int lowerBound, int upperBound, bool doesCursorLoop = false);
    bool buttonStatus(const std::optional<pros::controller_digital_e_t>& button, const enum games::ButtonPressTypes& pressType = games::ButtonPressTypes::HELD);
    bool buttonStatus(const pros::controller_digital_e_t& button, const enum games::ButtonPressTypes& pressType = games::ButtonPressTypes::HELD);
}