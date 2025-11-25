//
// Created by Grogu on 2025-11-25.
//

#include "Game.h"

#include <iostream>

void Game::run() {
    const int height = 8;
    const int width = 8;
    const int bombs = 8;
    Field field(width, height, bombs, false);
    std::cout << field << '\n';

    while (m_running) {

        std::cout << "Enter coordinates (x y): ";
        int x;
        char y_char;
        std::cin >> x >> y_char;
        x-=1;

        const int y = static_cast<int>(y_char) - 97;
        if (y < 0 || y >= height || x < 0 || x >= width) { std::cout << "Wrong coordinates, try again.\n"; continue;}

        const bool bombTriggered = field.clickOn(x, y);

        std::cout << field << '\n';

        if (bombTriggered) {
            m_running = false;
            std::cout << "Game Over!" << std::endl;
        }
    }
}
