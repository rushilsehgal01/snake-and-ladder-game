#ifndef DICE_H
#define DICE_H

/**
 * Dice Class
 * Responsibility: Generate random dice rolls (1-6)
 *
 * This class encapsulates dice rolling logic.
 * It's simple but demonstrates the Single Responsibility Principle.
 */
class Dice {
private:
    int value;  // Current dice value

public:
    /**
     * Constructor
     */
    Dice();

    /**
     * Roll the dice
     * Returns a random number between 1 and 6
     */
    int roll();

    /**
     * Get the current dice value
     */
    int getValue() const;
};

#endif
