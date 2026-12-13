#pragma once

class ScoringRules {
public:
    virtual ~ScoringRules() = default;
    virtual int pointsForWin() const = 0;
    virtual int pointsForDraw() const = 0;
    virtual int pointsForLoss() const = 0;
};

class ThreePointRules : public ScoringRules {
public:
    int pointsForWin() const override;
    int pointsForDraw() const override;
    int pointsForLoss() const override;
};

class TwoPointRules : public ScoringRules {
public:
    int pointsForWin() const override;
    int pointsForDraw() const override;
    int pointsForLoss() const override;
};
