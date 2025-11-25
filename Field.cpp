//
// Created by Grogu on 2025-11-23.
//

#include "Field.h"

#include <sstream>
#include <random>

Field::Field(const int width, const int height, const int bombs, const bool debug) : m_width(width), m_height(height), m_debug(debug) {
    // Create field filled with zeros
    for (int i = 0; i < m_height; i++) {
        m_field.emplace_back(std::vector<Point>(m_width));
    }

    if (m_debug) {
        for (auto& r : m_field) {
            for (auto& p : r) p.visible = true;
        }
    }

    // Add bombs
    int current_bombs = 0;
    while (current_bombs != bombs && current_bombs < 0.5 * m_width * m_height) {
        std::random_device r1;
        std::default_random_engine e1(r1());

        std::random_device r2;
        std::default_random_engine e2(r2());


        std::uniform_int_distribution<int> randomWidthDist(0, m_width - 1);
        std::uniform_int_distribution<int> randomHeightDist(0, m_height - 1);

        const int randomWidth = randomWidthDist(e1);
        const int randomHeight = randomHeightDist(e2);

        if (m_field[randomHeight][randomWidth].value != -1) {
            m_field[randomHeight][randomWidth].value = -1;
            ++current_bombs;
        }
    }


    // Calculate numbers
    auto fieldOnlyBombs = m_field;
    for (auto &row: fieldOnlyBombs) {
        for (auto &number: row) {
            if (number.value == -1) {
                number.value = 1;
            } else {
                number.value = 0;
            }
        }
    }

    // clang-format off
    m_field[0][0].value = m_field[0][0].value == -1 ? -1 : fieldOnlyBombs[0][1].value + fieldOnlyBombs[1][0].value + fieldOnlyBombs[1][1].value; // top-left
    m_field[0][m_width - 1].value = m_field[0][m_width - 1].value == -1 ? -1 : fieldOnlyBombs[0][m_width - 2].value + fieldOnlyBombs[1][m_width - 1].value + fieldOnlyBombs[1][m_width - 2].value; // top-right
    m_field[m_height - 1][0].value = m_field[m_height - 1][0].value == -1 ? -1 : fieldOnlyBombs[m_height - 2][0].value + fieldOnlyBombs[m_height - 1][1].value + fieldOnlyBombs[m_height - 2][1].value; // bottom-left
    m_field[m_height - 1][m_width - 1].value = m_field[m_height - 1][m_width - 1].value == -1 ? -1 : fieldOnlyBombs[m_height - 1][m_width - 2].value + fieldOnlyBombs[m_height - 2][m_width - 1].value + fieldOnlyBombs[m_height - 2][m_width - 2].value; // bottom-right


    // top-middle-row
    for (int i = 1; i < m_width - 1; i++) {
        if (m_field[0][i].value == -1) continue;
        m_field[0][i].value = fieldOnlyBombs[0][i-1].value + fieldOnlyBombs[0][i+1].value + fieldOnlyBombs[1][i-1].value + fieldOnlyBombs[1][i].value + fieldOnlyBombs[1][i+1].value;
    }

    // bottom-middle-row
    for (int i = 1; i < m_width - 1; i++) {
        if (m_field[m_height-1][i].value == -1) continue;
        m_field[m_height-1][i].value = fieldOnlyBombs[m_height-1][i-1].value + fieldOnlyBombs[m_height-1][i+1].value + fieldOnlyBombs[m_height-2][i-1].value + fieldOnlyBombs[m_height-2][i].value + fieldOnlyBombs[m_height-2][i+1].value;
    }

    // left-middle-column
    for (int i = 1; i < m_height - 1; i++) {
        if (m_field[i][0].value == - 1) continue;
        m_field[i][0].value = fieldOnlyBombs[i-1][0].value + fieldOnlyBombs[i+1][0].value + fieldOnlyBombs[i-1][1].value + fieldOnlyBombs[i][1].value + fieldOnlyBombs[i+1][1].value;
    }

    // right-middle-column
    for (int i = 1; i < m_height - 1; i++) {
        if (m_field[i][m_width-1].value == - 1) continue;
        m_field[i][m_width-1].value = fieldOnlyBombs[i-1][m_width-1].value + fieldOnlyBombs[i+1][m_width-1].value + fieldOnlyBombs[i-1][m_width-2].value + fieldOnlyBombs[i][m_width-2].value + fieldOnlyBombs[i+1][m_width-2].value;
    }

    // middle
    for (int j = 1; j < m_height - 1; j++) {
        for (int i = 1; i < m_width - 1; i++) {
            if (m_field[j][i].value == -1) continue;
            m_field[j][i].value =
                fieldOnlyBombs[j-1][i-1].value + fieldOnlyBombs[j-1][i].value + fieldOnlyBombs[j-1][i+1].value +
                fieldOnlyBombs[j+1][i-1].value + fieldOnlyBombs[j+1][i].value + fieldOnlyBombs[j+1][i+1].value +
                fieldOnlyBombs[j][i-1].value + fieldOnlyBombs[j][i+1].value;
        }
    }
    // clang-format on
}


void Field::readFromFile() {
}

void Field::saveToFile() {
}

std::string addInfo(std::string &letters, const std::vector<Point> &row) {
    for (int i = 0; i < row.size(); ++i) {
        const Point& p = row[i];
        if (p.visible) {
            letters[i * 4 + 4] = '0' + p.value;
        }
    }

    return letters;
}

std::ostream &operator<<(std::ostream &os, const Field &field) {
    // definitions

    // top-bottom border
    std::stringstream topBottom;
    topBottom << "  +";
    for (int i = 0; i < field.m_width - 1; i++) {
        topBottom << "----";
    }
    topBottom << "---+";
    const std::string topBottomBorder = topBottom.str();

    // letter-row
    std::stringstream letter;
    letter << "* |";
    for (int i = 0; i < field.m_width; i++) {
        letter << "   |";
    }
    std::string letterString = letter.str();

    // between letters
    std::stringstream betweenLettersBorder;
    betweenLettersBorder << "  |";
    for (int i = 0; i < field.m_width; i++) {
        betweenLettersBorder << "---|";
    }
    const std::string betweenLettersString = betweenLettersBorder.str();

    // drawing
    // first row
    os << "    ";
    for (int i = 0; i < field.m_width; i++) {
        os << i + 1 << "   ";
    }

    // top border
    os << '\n';
    os << topBottomBorder;
    os << '\n';


    // letters from a to *-1
    for (int i = 0; i < field.m_height - 1; i++) {
        const std::vector<Point> &row = field.m_field[i];
        letterString[0] = static_cast<char>(97 + i);
        os << addInfo(letterString, row);
        os << '\n';
        os << betweenLettersString;
        os << '\n';
    }
    // letter *
    letterString[0] = static_cast<char>(97 + field.m_height - 1);
    os << addInfo(letterString, field.m_field.back());

    // bottom border
    os << '\n';
    os << topBottomBorder;


    return os;
}
