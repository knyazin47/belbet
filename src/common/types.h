#pragma once
using Chips = long long;
using RoundNumber = unsigned long long;

enum class GameMode { Roulette777 = 0, DiceDuel = 1, DiceOverUnder = 2 };
inline constexpr int kGameModeCount = 3;

enum class DicePrediction { BelowSeven, AboveSeven, NotApplicable };

struct GameOutcome {
    GameMode mode;
    Chips payout;
    int values[3];
    DicePrediction prediction;
};

struct RoundResult {
    RoundNumber number;
    Chips stake;
    Chips balanceBefore;
    Chips balanceAfter;
    GameOutcome outcome;
};