#include "player.h"

/**
 * Player Implementation
 */

Player::Player(std::string playerName)
    : name(playerName), position(1), hasStarted(false) {
}

void Player::move(int diceValue) {
    position += diceValue;

    // Can't go beyond board
    if (position > 100) {
        position = 100;
    }
}

void Player::setPosition(int newPosition) {
    if (newPosition >= 1 && newPosition <= 100) {
        position = newPosition;
    }
}

int Player::getPosition() const {
    return position;
}

std::string Player::getName() const {
    return name;
}

bool Player::hasWon() const {
    return position == 100;
}

bool Player::isStarted() const {
    return hasStarted;
}

void Player::start() {
    hasStarted = true;
}

void Player::reset() {
    position = 1;
    hasStarted = false;
}
