#include "tests.h"

#include "roulette777/roulette777.h"

#include <iostream>

static void checkOutcome(const GameOutcome& outcome, Chips payout, int first, int second, int third) {
    check(outcome.mode == GameMode::Roulette777, "777 mode");
    check(outcome.payout == payout, "777 payout");
    check(outcome.values[0] == first && outcome.values[1] == second && outcome.values[2] == third,
          "777 reel order");
    check(outcome.prediction == DicePrediction::NotApplicable, "777 prediction");
}

void testRoulette777() {
    constexpr int symbols[] = {1, 2, 3, 7};

    // Считаем повторы, чтобы проверить все 64 комбинации другим способом.
    for (int first : symbols) {
        for (int second : symbols) {
            for (int third : symbols) {
                int counts[8] = {};
                ++counts[first];
                ++counts[second];
                ++counts[third];

                Chips expectedPayout = 0;
                for (int symbol : symbols) {
                    if (counts[symbol] == 3) {
                        expectedPayout = symbol == 7 ? 50 : 30;
                    } else if (counts[symbol] == 2) {
                        expectedPayout = 10;
                    }
                }
                checkOutcome(evaluate777(10, first, second, third), expectedPayout,
                             first, second, third);
            }
        }
    }

    checkOutcome(evaluate777(1000, 7, 7, 7), 5000, 7, 7, 7);

    // Второй генератор с тем же зерном даёт ожидаемые индексы по порядку.
    std::mt19937 rng(777);
    std::mt19937 expectedRng(777);
    std::uniform_int_distribution<int> pickIndex(0, 3);
    for (int spin = 0; spin < 100; ++spin) {
        const int first = symbols[pickIndex(expectedRng)];
        const int second = symbols[pickIndex(expectedRng)];
        const int third = symbols[pickIndex(expectedRng)];
        const GameOutcome expected = evaluate777(25, first, second, third);

        checkOutcome(play777(25, rng), expected.payout, first, second, third);
    }
    std::cout << "T-01 OK: 64 combinations, maximum stake and 100 spins\n";
}
