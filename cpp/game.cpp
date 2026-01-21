#include "game.h"
#include <sstream>

/**
 * Game Implementation
 */

Game::Game()
    : player1("Player 1"), player2("Player 2"),
      gameOver(false), winner(nullptr) {
    currentPlayer = &player1;
    otherPlayer = &player2;
}

void Game::switchTurn() {
    Player* temp = currentPlayer;
    currentPlayer = otherPlayer;
    otherPlayer = temp;
}

int Game::processSnakeOrLadder(int position) {
    // Check for snake
    int snakeEnd = board.getSnakeEnd(position);
    if (snakeEnd != -1) {
        lastMessage += " -> Oops! Snake! ";
        lastMessage += std::to_string(position);
        lastMessage += " -> ";
        lastMessage += std::to_string(snakeEnd);
        return snakeEnd;
    }

    // Check for ladder
    int ladderEnd = board.getLadderEnd(position);
    if (ladderEnd != -1) {
        lastMessage += " -> Great! Ladder! ";
        lastMessage += std::to_string(position);
        lastMessage += " -> ";
        lastMessage += std::to_string(ladderEnd);
        return ladderEnd;
    }

    return position;  // No snake or ladder
}

int Game::playTurn() {
    if (gameOver) {
        lastMessage = "Game is already over!";
        return -1;
    }

    // Roll dice
    int diceValue = dice.roll();

    // Build message
    lastMessage = currentPlayer->getName();
    lastMessage += " rolled: ";
    lastMessage += std::to_string(diceValue);

    // Check if player hasn't started yet
    if (!currentPlayer->isStarted()) {
        // Player needs to roll 1 or 6 to start
        if (diceValue != 1 && diceValue != 6) {
            lastMessage += " -> Need to roll 1 or 6 to start! Try again.";
            switchTurn();  // Let other player try
            return diceValue;
        } else {
            // Player rolled 1 or 6, they can start!
            currentPlayer->start();
            lastMessage += " -> Great! You rolled a " + std::to_string(diceValue) + " and started!";
        }
    }

    // Move player
    int oldPosition = currentPlayer->getPosition();
    currentPlayer->move(diceValue);
    int newPosition = currentPlayer->getPosition();

    lastMessage += " (";
    lastMessage += std::to_string(oldPosition);
    lastMessage += " -> ";
    lastMessage += std::to_string(newPosition);
    lastMessage += ")";

    // Check for snake or ladder
    if (newPosition < 100) {
        newPosition = processSnakeOrLadder(newPosition);
        currentPlayer->setPosition(newPosition);
    }

    // Check for win
    if (currentPlayer->hasWon()) {
        gameOver = true;
        winner = currentPlayer;
        lastMessage += " -> " + currentPlayer->getName() + " WINS!";
    } else {
        // Switch turn
        switchTurn();
    }

    return diceValue;
}

Player* Game::getCurrentPlayer() {
    return currentPlayer;
}

Player* Game::getOtherPlayer() {
    return otherPlayer;
}

bool Game::isGameOver() const {
    return gameOver;
}

Player* Game::getWinner() {
    return winner;
}

std::string Game::getLastMessage() const {
    return lastMessage;
}

void Game::reset() {
    player1.reset();
    player2.reset();
    currentPlayer = &player1;
    otherPlayer = &player2;
    gameOver = false;
    winner = nullptr;
    lastMessage = "";
}

Board* Game::getBoard() {
    return &board;
}
