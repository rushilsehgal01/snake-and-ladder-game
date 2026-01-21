#ifndef BOARD_H
#define BOARD_H

/**
 * Board Class
 * Responsibility: Manage snakes and ladders on the board
 *
 * The board stores all snakes and ladders with their start and end positions.
 * It provides methods to check if a position has a snake or ladder,
 * and returns the new position after encountering one.
 */
class Board {
private:
    // Standard snake and ladder positions
    // Key: starting position, Value: ending position
    int snakes[20][2];     // Array to store snakes
    int ladders[20][2];    // Array to store ladders
    int snakeCount;        // Number of snakes
    int ladderCount;       // Number of ladders

    /**
     * Initialize random snakes and ladders
     */
    void initializeSnakesAndLadders();

    /**
     * Check if position is already taken by another snake/ladder
     */
    bool isPositionTaken(int position);

public:
    /**
     * Constructor - sets up the board with snakes and ladders
     */
    Board();

    /**
     * Check if a position has a snake
     * @param position The position to check
     * @return The position after snake (if snake exists), otherwise -1
     */
    int getSnakeEnd(int position);

    /**
     * Check if a position has a ladder
     * @param position The position to check
     * @return The position after ladder (if ladder exists), otherwise -1
     */
    int getLadderEnd(int position);

    /**
     * Get total snakes on board
     */
    int getSnakeCount() const;

    /**
     * Get total ladders on board
     */
    int getLadderCount() const;
};

#endif
