//
// Created by Grogu on 2025-11-23.
//

#ifndef MINESWEEPER_FIELD_H
#define MINESWEEPER_FIELD_H


#include <ostream>

struct Point {
    int value{0}; // -1 is bomb
    bool visible{false};

    Point() = default;
    explicit Point(const int value) {
        this->value = value;
    }
};

class Field {
    bool m_debug = false;
    bool m_gameOver = false;

    int m_width = 0;
    int m_height = 0;

    std::vector<std::vector<Point> > m_field;

    void showPartOfField(int x, int y);

public:
    Field(int width, int height, int bombs, bool debug = false);

    void readFromFile();

    void saveToFile();

    bool clickOn(int x, int y);

    friend std::ostream &operator<<(std::ostream &os, const Field &field);
};

std::ostream &operator<<(std::ostream &os, const Field &field);

#endif //MINESWEEPER_FIELD_H
