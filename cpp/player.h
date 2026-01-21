#ifndef PLAYER_H
#define PLAYER_H

#include <string>

/**
 * Player Class
 * Responsibility: Represent a player with their position and identity
 *
 * Each player has:
 * - A name (Player 1 or Player 2)
 * - A position on the board (1-100)
 * - Methods to move and check if they won
 */
class Player {
private:
    std::string name;
    int position;      // Current position on board (1-100)
    bool hasStarted;   // Has player rolled 1 or 6 to start?

public:
    /**
     * Constructor
     * @param playerName Name of the player (e.g., "Player 1")
     */
    Player(std::string playerName);

    /**
     * Move the player by adding diceValue to position
     * @param diceValue The value rolled on the dice (1-6)
     */
    void move(int diceValue);

    /**
     * Set player position directly (used when landing on snake/ladder)
     * @param newPosition New position on the board
     */
    void setPosition(int newPosition);

    /**
     * Get current position
     */
    int getPosition() const;

    /**
     * Get player name
     */
    std::string getName() const;

    /**
     * Check if player has won (reached position 100)
     */
    bool hasWon() const;

    /**
     * Check if player has started (rolled 1 or 6)
     */
    bool isStarted() const;

    /**
     * Mark player as started
     */
    void start();

    /**
     * Reset player to starting position
     */
    void reset();
};

#endif
