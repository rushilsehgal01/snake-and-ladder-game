#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "board.h"
#include "dice.h"
#include <string>

/**
 * Game Class
 * Responsibility: Orchestrate the entire game flow
 *
 * This is the main controller that:
 * - Manages players
 * - Manages the board
 * - Manages dice
 * - Controls turn-taking
 * - Processes each move
 * - Determines the winner
 */
class Game {
private:
    Player player1;
    Player player2;
    Board board;
    Dice dice;
    Player* currentPlayer;     // Pointer to current player
    Player* otherPlayer;       // Pointer to other player
    bool gameOver;
    Player* winner;            // Pointer to winner
    std::string lastMessage;   // Message from last move

    /**
     * Switch turn to the other player
     */
    void switchTurn();

    /**
     * Process snake or ladder at a position
     * @param position Current position
     * @return New position after snake/ladder
     */
    int processSnakeOrLadder(int position);

public:
    /**
     * Constructor - Initialize game with two players
     */
    Game();

    /**
     * Execute one turn:
     * 1. Roll dice
     * 2. Move player
     * 3. Check for snake/ladder
     * 4. Check for win
     * 5. Switch turn
     *
     * @return The dice value rolled
     */
    int playTurn();

    /**
     * Get current player
     */
    Player* getCurrentPlayer();

    /**
     * Get other player
     */
    Player* getOtherPlayer();

    /**
     * Check if game is over
     */
    bool isGameOver() const;

    /**
     * Get winner (only valid if game is over)
     */
    Player* getWinner();

    /**
     * Get last move message (for UI to display)
     * Contains: dice roll, position, snake/ladder info, etc.
     */
    std::string getLastMessage() const;

    /**
     * Reset game to initial state
     */
    void reset();

    /**
     * Get board reference (for UI to display board info)
     */
    Board* getBoard();
};

#endif
