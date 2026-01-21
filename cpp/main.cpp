#include "game.h"
#include <iostream>
#include <string>

/**
 * Main Entry Point - Console Version of Snake and Ladder Game
 *
 * This is a simple console interface to test the game logic.
 * The actual web UI is in the /ui folder.
 */

void displayGameStatus(Game& game) {
    std::cout << "\n========== GAME STATUS ==========" << std::endl;
    std::cout << "Player 1 Position: " << game.getOtherPlayer()->getPosition() << std::endl;
    std::cout << "Player 2 Position: " << game.getCurrentPlayer()->getPosition() << std::endl;
    std::cout << "Current Player: " << game.getCurrentPlayer()->getName() << std::endl;
    std::cout << "Last Message: " << game.getLastMessage() << std::endl;
    std::cout << "================================" << std::endl;
}

int main() {
    std::cout << "Welcome to Snake and Ladder Game!" << std::endl;
    std::cout << "================================" << std::endl;

    Game game;

    while (!game.isGameOver()) {
        std::string input;
        std::cout << "\n" << game.getCurrentPlayer()->getName() << ", press Enter to roll dice: ";
        getline(std::cin, input);

        game.playTurn();
        displayGameStatus(game);
    }

    std::cout << "\n🎉 " << game.getWinner()->getName() << " WINS! 🎉" << std::endl;

    return 0;
}
