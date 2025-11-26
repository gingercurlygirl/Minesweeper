//
// Created by Grogu on 2025-11-23.
//

#include "Field.h"

#include <iostream>
#include <sstream>
#include <random>
#include <set>
#include <fstream>

Field::Field(const std::vector<std::vector<Point> > &field) {
    m_field = field;
    m_width = field[0].size();
    m_height = field.size();

    for (auto &row: field) {
        for (auto &point: row) {
            if (point.value == -1) ++m_bombs;
            if (point.visible) ++m_numberOfVisible;
        }
    }
}


Field Field::create(const Difficulty difficulty) {
    switch (difficulty) {
        case Difficulty::EASY: return Field(4, 5, 6);
        case Difficulty::MEDIUM: return Field(6, 8, 16);
        case Difficulty::HARD: return Field(9, 12, 36);
    }
}

Field::Field(const int width, const int height, const int bombs, const bool debug) : m_debug(debug), m_bombs(bombs),
    m_width(width),
    m_height(height) {
    // Create field filled with zeros
    for (int i = 0; i < m_height; i++) {
        m_field.emplace_back(std::vector<Point>(m_width));
    }

    if (m_debug) {
        for (auto &r: m_field) {
            for (auto &p: r) p.visible = true;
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


std::unique_ptr<Field> Field::readFromFile(std::filesystem::path filePath) {
    std::ifstream a(filePath, std::ios::in);
    if (!a.is_open()) { return nullptr; }

    std::string line;
    int height = 0;
    int width = 0;
    std::vector<std::vector<Point> > points;
    while (std::getline(a, line)) {
        if (line.empty()) break;
        ++height;

        std::stringstream ss(line);
        std::vector<Point> rowPoints;
        while (true) {
            std::string value{};
            std::string visibility{};
            ss >> value >> visibility;
            if (value.empty() || visibility.empty()) { break; }
            Point point;
            point.value = std::stoi(value);
            point.visible = visibility == "t";
            rowPoints.push_back(point);
            ++width;
        }

        points.push_back(rowPoints);
    }

    a.close();
    return std::make_unique<Field>(points);
}

void Field::saveToFile(std::filesystem::path filePath) {
    std::ofstream a(filePath);
    if (!a.is_open()) { return; }

    for (auto &row: m_field) {
        for (auto &point: row) {
            const char visibility = point.visible ? 't' : 'f';
            a << point.value << ' ' << visibility << ' ';
        }
        a << '\n';
    }
    a.close();
}

int Field::getWidth() const {
    return m_width;
}

int Field::getHeight() const {
    return m_height;
}

void Field::clickOn(const int x, const int y) {
    Point &p = m_field[y][x];
    if (p.visible) return;
    if (p.value == -1) {
        // bomb!
        m_gameOver = true;
        return;
    }

    showPartOfField(x, y);
}

std::set<std::tuple<int, int> > getSurroundingPoints(const int x, const int y, const int width, const int height) {
    std::set<std::tuple<int, int> > coordinates;


    const int dx_right = x == width - 1 ? 0 : 1;
    const int dx_left = x == 0 ? 0 : -1;
    const int dy_up = y == 0 ? 0 : -1;
    const int dy_down = y == height - 1 ? 0 : 1;

    // clang-format off
    const std::tuple<int, int> upperLeft  {x+dx_left,  y+dy_up};
    const std::tuple<int, int> upperMiddle{x,          y+dy_up};
    const std::tuple<int, int> upperRight {x+dx_right, y+dy_up};

    const std::tuple<int, int> lowerLeft  {x+dx_left,  y+dy_down};
    const std::tuple<int, int> lowerMiddle{x,          y+dy_down};
    const std::tuple<int, int> lowerRight {x+dx_right, y+dy_down};

    const std::tuple<int, int> left{x+dx_left, y};
    const std::tuple<int, int> right{x+dx_right, y};

    // clang-format on
    coordinates.insert(upperLeft);
    coordinates.insert(upperMiddle);
    coordinates.insert(upperRight);
    coordinates.insert(lowerLeft);
    coordinates.insert(lowerMiddle);
    coordinates.insert(lowerRight);
    coordinates.insert(left);
    coordinates.insert(right);
    return coordinates;
}

GameStatus Field::gameStatus() {
    if (m_gameOver) { return GameStatus::GAME_OVER; }
    if (m_numberOfVisible + m_bombs == m_width * m_height) { return GameStatus::GAME_WON; }
    return GameStatus::GAME_RUNNING;
}

void Field::showPartOfField(const int x, const int y) {
    // must not be bomb!

    // find border values of at least 1 and set them to visible
    std::set<std::tuple<int, int> > visitedSurroundingPoints;
    std::queue<std::tuple<int, int> > queue;
    queue.push(std::tuple<int, int>(x, y));

    while (!queue.empty()) {
        std::tuple<int, int> point = queue.front();
        queue.pop();

        if (visitedSurroundingPoints.contains(point)) {
            continue;
        }
        visitedSurroundingPoints.insert(point);

        const int point_x = std::get<0>(point);
        const int point_y = std::get<1>(point);
        if (m_field[point_y][point_x].value >= 1) {
            if (!m_field[point_y][point_x].visible) {
                m_field[point_y][point_x].visible = true;
                ++m_numberOfVisible;
            }
        } else if (m_field[point_y][point_x].value == 0) {
            if (!m_field[point_y][point_x].visible) {
                m_field[point_y][point_x].visible = true;
                ++m_numberOfVisible;
            }
            std::set<std::tuple<int, int> > point_surroundingPoints = getSurroundingPoints(
                point_x, point_y, m_width, m_height);
            for (auto &candidatePoint: point_surroundingPoints) {
                if (visitedSurroundingPoints.contains(candidatePoint)) continue;
                queue.emplace(candidatePoint);
            }
        }
    }
}

std::string addInfo(std::string &letters, const std::vector<Point> &row, const bool gameOver) {
    for (int i = 0; i < row.size(); ++i) {
        const Point &p = row[i];
        if (p.visible || (p.value == -1 && gameOver)) {
            const char symbol = p.value == -1 ? '*' : '0' + p.value;
            letters[i * 4 + 4] = symbol;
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
        std::string letterString = letter.str();
        letterString[0] = static_cast<char>(97 + i);
        os << addInfo(letterString, row, field.m_gameOver);
        os << '\n';
        os << betweenLettersString;
        os << '\n';
    }
    // letter *
    std::string letterString = letter.str();
    letterString[0] = static_cast<char>(97 + field.m_height - 1);
    os << addInfo(letterString, field.m_field.back(), field.m_gameOver);

    // bottom border
    os << '\n';
    os << topBottomBorder;


    return os;
}
