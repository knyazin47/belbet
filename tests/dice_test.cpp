#include "dice/dice.h"

#include <iostream>

// Проверяем не только выплату, но и данные для консоли и истории.
bool checkOutcome(const GameOutcome& result, GameMode mode, Chips expectedPayout,
                  int first, int second, DicePrediction prediction) {
    if (result.mode != mode || result.payout != expectedPayout ||
        result.values[0] != first || result.values[1] != second ||
        result.values[2] != 0 || result.prediction != prediction) {
        std::cerr << "FAIL: dice " << first << ", " << second
                  << ", expected payout " << expectedPayout
                  << ", actual payout " << result.payout
                  << ". Check mode, dice and prediction too.\n";
        return false;
    }
    return true;
}

int main() {
    const Chips stake = 10;
    const DicePrediction below = DicePrediction::BelowSeven;
    const DicePrediction above = DicePrediction::AboveSeven;

    // T-03. Игрок побеждает, играет вничью или проигрывает.
    const int player[] = {6, 3, 1};
    const int dealer[] = {1, 3, 6};
    const Chips duelPayout[] = {20, 10, 0};

    for (int i = 0; i < 3; ++i) {
        const GameOutcome result = evaluateDiceDuel(stake, player[i], dealer[i]);
        if (!checkOutcome(result, GameMode::DiceDuel, duelPayout[i],
                          player[i], dealer[i], DicePrediction::NotApplicable)) {
            return 1;
        }
    }
    std::cout << "T-03 OK: 3 duel cases\n";

    // T-04. Первый кубик равен 3. Второй даёт суммы 6, 7 и 8.
    const Chips belowPayout[] = {20, 10, 0};
    const Chips abovePayout[] = {0, 10, 20};

    for (int i = 0; i < 3; ++i) {
        const int second = 3 + i;
        const GameOutcome low = evaluateDiceOverUnder(stake, below, 3, second);
        const GameOutcome high = evaluateDiceOverUnder(stake, above, 3, second);
        if (!checkOutcome(low, GameMode::DiceOverUnder, belowPayout[i], 3, second, below) ||
            !checkOutcome(high, GameMode::DiceOverUnder, abovePayout[i], 3, second, above)) {
            return 1;
        }
    }
    std::cout << "T-04 OK: 6 prediction cases\n";

    // Два генератора с одинаковым начальным значением дают одну последовательность.
    // Первый передаём игре, второй нужен для проверки порядка бросков.
    std::mt19937 rng(42);
    std::mt19937 reference(42);
    std::uniform_int_distribution<int> roll(1, 6);

    for (int i = 0; i < 100; ++i) {
        const int first = roll(reference);
        const int second = roll(reference);
        const GameOutcome duel = playDiceDuel(stake, rng);
        const GameOutcome expectedDuel = evaluateDiceDuel(stake, first, second);
        if (!checkOutcome(duel, GameMode::DiceDuel, expectedDuel.payout,
                          first, second, DicePrediction::NotApplicable)) {
            return 1;
        }

        const int a = roll(reference);
        const int b = roll(reference);
        const DicePrediction prediction = (i % 2 == 0) ? below : above;
        const GameOutcome forecast = playDiceOverUnder(stake, prediction, rng);
        const GameOutcome expected = evaluateDiceOverUnder(stake, prediction, a, b);
        if (!checkOutcome(forecast, GameMode::DiceOverUnder, expected.payout, a, b, prediction)) {
            return 1;
        }
    }
    std::cout << "RNG OK: 100 duels + 100 predictions\n";
    return 0;
}
