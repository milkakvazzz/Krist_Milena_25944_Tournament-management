#pragma once
#include <string>

class Player{
private:
    std::string name;
    int id;

public:
    Player(std::string n, int i);
    std::string getName() const;
    int getId() const;
};