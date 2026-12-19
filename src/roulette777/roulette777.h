#pragma once

#include "common/types.h"  // Типы ставки и результата вращения.

#include <random>  // Генератор mt19937 и равновероятный выбор индекса символа.

// Игра и анимация показывают одни и те же четыре символа.
inline constexpr int k777SymbolCount = 4;
inline constexpr int k777Symbols[k777SymbolCount] = {1, 2, 3, 7};
inline constexpr Chips k777DemoStake = 67;

// Консоль использует эти множители, когда показывает правила игры.
inline constexpr Chips k777JackpotMultiplier = 5;
inline constexpr Chips k777TripleMultiplier = 3;
inline constexpr Chips k777PairMultiplier = 1;

// play777 выбирает символы, evaluate777 позволяет проверить заданную комбинацию.
GameOutcome play777(Chips stake, std::mt19937& rng);
GameOutcome evaluate777(Chips stake, int first, int second, int third);
