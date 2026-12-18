#pragma once

using Chips = long long;
using RoundNumber = unsigned long long;

// Номер режима служит индексом в массиве статистики.
enum class GameMode { Roulette777 = 0, DiceDuel = 1, DiceOverUnder = 2 };
inline constexpr int kGameModeCount = 3;

enum class DicePrediction { BelowSeven, AboveSeven, NotApplicable };

// Выплата включает возвращаемую часть ставки. Кубики занимают два места из трёх.
struct GameOutcome {
    GameMode mode;
    Chips payout;
    int values[3];
    DicePrediction prediction;
};

// После расчёта кошелька сессия присваивает раунду порядковый номер.
struct RoundResult {
    RoundNumber number;
    Chips stake;
    Chips balanceBefore;
    Chips balanceAfter;
    GameOutcome outcome;
};
