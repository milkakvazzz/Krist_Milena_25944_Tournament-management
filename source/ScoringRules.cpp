#include "ScoringRules.hpp"

int ThreePointRules::pointsForWin() const {
    return 3;
}

int ThreePointRules::pointsForDraw() const {
    return 1;
}

int ThreePointRules::pointsForLoss() const {
    return 0;
}

int TwoPointRules::pointsForWin() const {
    return 2;
}

int TwoPointRules::pointsForDraw() const {
    return 1;
}

int TwoPointRules::pointsForLoss() const {
    return 0;
}
