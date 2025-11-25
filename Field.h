//
// Created by Grogu on 2025-11-23.
//

#ifndef MINESWEEPER_FIELD_H
#define MINESWEEPER_FIELD_H


#include <ostream>

class Field {
    bool debug = true;

    int m_width = 0;
    int m_height = 0;

    std::vector<std::vector<int>> m_field;
public:
    Field(int width, int height, int bombs);

    void readFromFile();

    void saveToFile();

    friend std::ostream& operator<<(std::ostream& os, const Field& field);
};

std::ostream& operator<<(std::ostream& os, const Field& field);

#endif //MINESWEEPER_FIELD_H
