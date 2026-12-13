#include "Player.hpp"

Player::Player(std::string n, int i) : name(n), id(i) {}

std::string Player::getName() const {
    return name;
}

int Player::getId() const {
    return id;
}