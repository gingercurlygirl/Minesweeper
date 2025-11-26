//
// Created by Grogu on 2025-11-25.
//

#include "Game.h"

#include <iostream>

void Game::run() {
    const int height = 3;
    const int width = 3;
    const int bombs = 2;
    Field field(width, height, bombs, false);
    std::cout << field << '\n';

    while (m_running) {
        int x, y;
        while (true) {
            std::cout << "Enter coordinates (x y): ";
            int x_input{};
            char y_char_input{};
            std::cin >> x_input >> y_char_input;
            x_input -= 1;

            const int y_input = static_cast<int>(y_char_input) - 97;
            if (y_input < 0 || y_input >= height || x_input < 0 || x_input >= width) {
                std::cout << "Wrong coordinates, try again.\n";
                continue;
            }

            x = x_input;
            y = y_input;
            break;
        }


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
            case GameStatus::GAME_RUNNING: {}
        }
    }
}
