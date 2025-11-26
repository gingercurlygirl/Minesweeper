//
// Created by Grogu on 2025-11-25.
//

#include "Game.h"

#include <iostream>

bool stringContainsOnlyDigits(const std::string& str) {
    for (char c : str) {
        if (!std::isdigit(c)) {
            return false;
        }
    }
    return true;
}

std::tuple<int, int> askForCoordinates(const int height, const int width) {
    int x, y;
    while (true) {
        std::cout << "Enter coordinates (x y): ";
        std::string input;
        std::vector<std::string> inputs;
        while (std::cin >> input) {
            inputs.push_back(input);
            if (inputs.size() == 2) break;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (!stringContainsOnlyDigits(inputs[0])) {
            std::cout << "x coordinate must be positive number, try again.\n";
            continue;
        }

        int x_input = std::stoi(inputs[0]);
        x_input -= 1;


        if (inputs[1].size() != 1) {
            std::cout << "y coordinate must be exactly 1 character, try again.\n";
            continue;
        }
        if (!std::islower(inputs[1][0])) {
            std::cout << "y coordinate must be alphanumeric character [a-z], try again.\n";
            continue;
        }
        const int y_input = static_cast<int>(inputs[1][0]) - 97;

        if (y_input < 0 || y_input >= height || x_input < 0 || x_input >= width) {
            std::cout << "Wrong coordinates, try again.\n";
            continue;
        }

        x = x_input;
        y = y_input;
        break;
    }

    return std::tuple<int, int>{ x, y };
}

void Game::run() {
    const int height = 3;
    const int width = 3;
    const int bombs = 2;
    Field field(width, height, bombs, false);
    std::cout << field << '\n';

    while (m_running) {
        std::tuple<int, int> coordinates = askForCoordinates(height, width);
        const int x = std::get<0>(coordinates);
        const int y = std::get<1>(coordinates);

        field.clickOn(x, y);

        std::cout << field << '\n';

        switch (field.gameStatus()) {
            case GameStatus::GAME_WON: {
                std::cout << "Game won!\n";
                m_running = false;
                break;
            }
            case GameStatus::GAME_OVER: {
                std::cout << "Game over!\n";
                m_running = false;
                break;
            }
            case GameStatus::GAME_RUNNING: {
            }
        }
    }
}
