#include "dice.h"
#include <cstdlib>
#include <ctime>

/**
 * Dice Implementation
 */

Dice::Dice() : value(0) {
    srand(time(0));
}

int Dice::roll() {
    value = (rand() % 6) + 1;  // Random number 1-6
    return value;
}

int Dice::getValue() const {
    return value;
}
