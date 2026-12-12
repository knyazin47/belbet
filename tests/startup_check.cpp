#include "roulette777/roulette777.h"
#include "wallet/wallet.h"

#include <iostream>

// Пока нет src/main.cpp, проверяем связь двух готовых модулей без меню.
int main() {
    Wallet wallet;
    const Chips stake = 10;

    if (wallet.balance() != 100 || wallet.checkStake(stake) != WalletStatus::Ok) {
        std::cerr << "FAIL: starting balance or stake\n";
        return 1;
    }

    // Задаём комбинацию явно, чтобы проверка не зависела от случайности.
    const GameOutcome outcome = evaluate777(stake, 7, 7, 7);
    if (outcome.payout != 50 || wallet.settleRound(stake, outcome.payout) != WalletStatus::Ok
        || wallet.balance() != 140) {
        std::cerr << "FAIL: expected payout 50 and final balance 140\n";
        return 1;
    }

    std::cout << "OK: 777 + wallet, 100 - 10 + 50 = " << wallet.balance() << '\n';
    return 0;
}
