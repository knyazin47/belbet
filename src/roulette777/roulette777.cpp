#include "roulette777/roulette777.h"  // Символы барабанов, множители выплат и объявления функций игры.

GameOutcome evaluate777(Chips stake, int first, int second, int third) {
    Chips payout = 0;
    const bool isTriple = first == second && second == third;

    // Тройка тоже содержит пару, поэтому проверяем её первой.
    if (isTriple && first == 7) {
        payout = stake * k777JackpotMultiplier;
    } else if (isTriple) {
        payout = stake * k777TripleMultiplier;
    } else if (first == second || first == third || second == third) {
        payout = stake * k777PairMultiplier;
    }

    return {
        GameMode::Roulette777,
        payout,
        {first, second, third},
        DicePrediction::NotApplicable
    };
}

GameOutcome play777(Chips stake, std::mt19937& rng) {
    // Пасхалка задаёт только символы. Выплата считается по общим правилам.
    constexpr Chips easterEggStake = 67;
    if (stake == easterEggStake) {
        return evaluate777(stake, 7, 7, 7);
    }

    std::uniform_int_distribution<int> pickIndex(0, k777SymbolCount - 1);

    // Выбираем индекс, а не число от 1 до 7. У всех четырёх символов равные шансы.
    const int first = k777Symbols[pickIndex(rng)];
    const int second = k777Symbols[pickIndex(rng)];
    const int third = k777Symbols[pickIndex(rng)];

    return evaluate777(stake, first, second, third);
}
