//
// Created by Grogu on 2025-11-23.
//

#ifndef MINESWEEPER_FIELD_H
#define MINESWEEPER_FIELD_H


#include <ostream>
#include <filesystem>

enum class Difficulty { EASY, MEDIUM, HARD };

struct Point {
    int value{0}; // -1 is bomb
    bool visible{false};

    Point() = default;
    explicit Point(const int value) {
        this->value = value;
    }
};

enum class GameStatus {GAME_OVER, GAME_WON, GAME_RUNNING};

class Field {
    bool m_debug = false;
    bool m_gameOver = false;

    int m_bombs = 0;
    int m_width = 0;
    int m_height = 0;
    int m_numberOfVisible = 0;

    std::vector<std::vector<Point> > m_field;

    void showPartOfField(int x, int y);


    Field(int width, int height, int bombs, bool debug = false);
public:
    explicit Field(const std::vector<std::vector<Point>>& field);
    static Field create(Difficulty difficulty);
    static std::unique_ptr<Field> readFromFile(std::filesystem::path filePath);

    int getWidth() const;
    int getHeight() const;



    void saveToFile(std::filesystem::path filePath);

    void clickOn(int x, int y);
    GameStatus gameStatus();

    friend std::ostream &operator<<(std::ostream &os, const Field &field);
};

std::ostream &operator<<(std::ostream &os, const Field &field);

#endif //MINESWEEPER_FIELD_H
