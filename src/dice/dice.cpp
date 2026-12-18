#include "dice/dice.h"  // Объявления функций игры в кости и множитель выигрыша.

GameOutcome evaluateDiceDuel(Chips stake, int playerDie, int dealerDie) {
    Chips payout = 0;

    if (playerDie > dealerDie) {
        payout = stake * kDiceWinMultiplier;
    } else if (playerDie == dealerDie) {
        payout = stake;  // При ничьей игрок получает ставку обратно.
    }

    // В общем массиве три места. Для костей нужны только первые два.
    return {
        GameMode::DiceDuel,
        payout,
        {playerDie, dealerDie, 0},
        DicePrediction::NotApplicable
    };
}

GameOutcome playDiceDuel(Chips stake, std::mt19937& rng) {
    std::uniform_int_distribution<int> roll(1, 6);
    // Порядок важен для дуэли. Первый бросок принадлежит игроку.
    const int playerDie = roll(rng);
    const int dealerDie = roll(rng);

    return evaluateDiceDuel(stake, playerDie, dealerDie);
}

GameOutcome evaluateDiceOverUnder(Chips stake, DicePrediction prediction, int first, int second) {
    const int sum = first + second;
    Chips payout = 0;

    // Ровно семь даёт возврат при любом из двух прогнозов.
    if (sum == 7) {
        payout = stake;
    } else if ((prediction == DicePrediction::BelowSeven && sum < 7) ||
               (prediction == DicePrediction::AboveSeven && sum > 7)) {
        payout = stake * kDiceWinMultiplier;
    }

    return {
        GameMode::DiceOverUnder,
        payout,
        {first, second, 0},
        prediction
    };
}

GameOutcome playDiceOverUnder(Chips stake, DicePrediction prediction, std::mt19937& rng) {
    std::uniform_int_distribution<int> roll(1, 6);
    const int first = roll(rng);
    const int second = roll(rng);

    return evaluateDiceOverUnder(stake, prediction, first, second);
}
