//
// Created by Grogu on 2025-11-25.
//

#include "Game.h"

#include <iostream>

bool stringContainsOnlyDigits(const std::string &str) {
    for (char c: str) {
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

    return std::tuple<int, int>{x, y};
}

enum class MenuOption { NEW_GAME, LOAD_GAME, EXIT };

int askForIntChoice(const int min, const int max) {
    std::cout << "Choice: ";
    std::string input;
    while (std::cin >> input) {
        if (stringContainsOnlyDigits(input)) {
            const int choice = std::stoi(input);
            if (choice >= min && choice <= max) {
                return choice;
            }
        }

        std::cout << "Please enter a valid number (" << min << ", " << max << ")\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    return askForIntChoice(min, max);
}

MenuOption menu() {
    std::cout << "\n===== MINESWEEPER MENU =====\n";
    std::cout << "1. New Game\n";
    std::cout << "2. Load Game\n";
    std::cout << "3. Exit\n";

    switch (askForIntChoice(1, 3)) {
        case 1: return MenuOption::NEW_GAME;
        case 2: return MenuOption::LOAD_GAME;
        case 3: return MenuOption::EXIT;
        default: return MenuOption::NEW_GAME;
    }
}


Difficulty askForDifficulty() {
    std::cout << "\n===== DIFFICULTY MENU =====\n";
    std::cout << "1. Easy\n";
    std::cout << "2. Medium\n";
    std::cout << "3. Hard\n";

    switch (askForIntChoice(1, 3)) {
        case 1: return Difficulty::EASY;
        case 2: return Difficulty::MEDIUM;
        case 3: return Difficulty::HARD;
        default: return Difficulty::EASY;
    }
}

void Game::run() {
    std::unique_ptr<Field> field;

    // Menu
    MenuOption menuOption = menu();
    switch (menuOption) {
        case MenuOption::NEW_GAME: {
            const Difficulty difficulty = askForDifficulty();
            field = std::make_unique<Field>(Field::create(difficulty));
            break;
        }
        case MenuOption::LOAD_GAME: {
            field = std::make_unique<Field>(Field::readFromFile("/tmp/level.txt"));
            break;
        }
        case MenuOption::EXIT: {
            return;
        }
    }

    std::cout << *field << std::endl;
    while (m_running) {
        // Game logic
        std::tuple<int, int> coordinates = askForCoordinates(field->getHeight(), field->getWidth());
        const int x = std::get<0>(coordinates);
        const int y = std::get<1>(coordinates);

        field->clickOn(x, y);

        switch (field->gameStatus()) {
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
                std::cout << "Write 'save' to save and quit the game: \n";
                std::string input;
                std::cin >> input;
                if (input == "save") {
                    field->saveToFile("/tmp/level.txt");
                    m_running = false;
                }
            }
        }
        // Show field
        std::cout << *field << std::endl;
    }
}
