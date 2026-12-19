#pragma once

#include "common/types.h"  // Типы ставки, прогноза и результата броска.

#include <random>  // Генератор mt19937 и равновероятный выбор грани от 1 до 6.

// Победителю возвращается двойная ставка, включая саму ставку.
inline constexpr Chips kDiceWinMultiplier = 2;

// Консоль передаёт проверенную ставку и общий генератор сессии.
GameOutcome playDiceDuel(Chips stake, std::mt19937& rng);
GameOutcome playDiceOverUnder(Chips stake, DicePrediction prediction, std::mt19937& rng);

// Эти функции считают выплату по уже известным броскам от 1 до 6.
GameOutcome evaluateDiceDuel(Chips stake, int playerDie, int dealerDie);
GameOutcome evaluateDiceOverUnder(Chips stake, DicePrediction prediction, int first, int second);
