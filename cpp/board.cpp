#include "board.h"
#include <cstdlib>
#include <ctime>

/**
 * Board Implementation
 */

Board::Board() : snakeCount(0), ladderCount(0) {
    srand(time(0) + rand());  // Seed random number generator
    initializeSnakesAndLadders();
}

bool Board::isPositionTaken(int position) {
    // Check if position is start of any snake
    for (int i = 0; i < snakeCount; i++) {
        if (snakes[i][0] == position || snakes[i][1] == position) {
            return true;
        }
    }
    // Check if position is start of any ladder
    for (int i = 0; i < ladderCount; i++) {
        if (ladders[i][0] == position || ladders[i][1] == position) {
            return true;
        }
    }
    return false;
}

void Board::initializeSnakesAndLadders() {
    snakeCount = 0;
    ladderCount = 0;

    // Generate 6 random snakes
    while (snakeCount < 6) {
        int snakeStart = (rand() % 80) + 20;  // 20-99
        int snakeEnd = (rand() % (snakeStart - 1)) + 1;  // Less than snakeStart

        // Make sure no overlap
        if (!isPositionTaken(snakeStart) && snakeStart != snakeEnd) {
            snakes[snakeCount][0] = snakeStart;
            snakes[snakeCount][1] = snakeEnd;
            snakeCount++;
        }
    }

    // Generate 7 random ladders
    while (ladderCount < 7) {
        int ladderStart = (rand() % 80) + 1;  // 1-80
        int ladderEnd = (rand() % (100 - ladderStart)) + ladderStart + 1;  // Greater than ladderStart

        // Make sure no overlap
        if (!isPositionTaken(ladderStart) && ladderStart != ladderEnd) {
            ladders[ladderCount][0] = ladderStart;
            ladders[ladderCount][1] = ladderEnd;
            ladderCount++;
        }
    }
}

int Board::getSnakeEnd(int position) {
    for (int i = 0; i < snakeCount; i++) {
        if (snakes[i][0] == position) {
            return snakes[i][1];
        }
    }
    return -1;  // No snake at this position
}

int Board::getLadderEnd(int position) {
    for (int i = 0; i < ladderCount; i++) {
        if (ladders[i][0] == position) {
            return ladders[i][1];
        }
    }
    return -1;  // No ladder at this position
}

int Board::getSnakeCount() const {
    return snakeCount;
}

int Board::getLadderCount() const {
    return ladderCount;
}
