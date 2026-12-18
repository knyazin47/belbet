#pragma once

#include "common/types.h"

#include <random>

// Победителю возвращается двойная ставка, включая саму ставку.
inline constexpr Chips kDiceWinMultiplier = 2;

// Консоль передаёт проверенную ставку и общий генератор сессии.
GameOutcome playDiceDuel(Chips stake, std::mt19937& rng);
GameOutcome playDiceOverUnder(Chips stake, DicePrediction prediction, std::mt19937& rng);

// Эти функции считают выплату по уже известным броскам от 1 до 6.
GameOutcome evaluateDiceDuel(Chips stake, int playerDie, int dealerDie);
GameOutcome evaluateDiceOverUnder(Chips stake, DicePrediction prediction, int first, int second);
