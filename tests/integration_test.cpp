#include "wallet/wallet.h"
#include "roulette777/roulette777.h"
#include "dice/dice.h"
#include "session/session.h"
#include <cstdlib>
#include <iostream>

static void check(bool passed, const char* message) {
    if (!passed) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

// Контрольный раунд с уже заданным исходом. Генератор для него не нужен.
static void play(Wallet& wallet, Session& session, Chips stake, GameOutcome result) {
    const Chips before = wallet.balance();
    check(wallet.checkStake(stake) == WalletStatus::Ok, "stake");
    check(wallet.settleRound(stake, result.payout) == WalletStatus::Ok, "settlement");
    session.record({0, stake, before, wallet.balance(), result});
}

int main() {
    Wallet wallet;
    Session session;
    check(wallet.checkStake(9) == WalletStatus::StakeOutOfRange, "minimum");
    check(wallet.checkStake(1001) == WalletStatus::StakeOutOfRange, "maximum");
    check(wallet.checkStake(101) == WalletStatus::InsufficientFunds, "funds");
    check(wallet.settleRound(10, -1) == WalletStatus::InvalidPayout, "negative payout");
    check(wallet.balance() == 100, "balance after invalid input");
    std::cout << "T-02 OK: balance 100\n";

    play(wallet, session, 10, evaluate777(10, 7, 7, 7));
    check(wallet.balance() == 140, "jackpot");
    play(wallet, session, 20, evaluateDiceDuel(20, 3, 3));
    const SessionSummary stats = session.summary();
    check(wallet.balance() == 140 && session.historySize() == 2, "balance after draw");
    check(stats.overall.wins == 1 && stats.overall.refunds == 1 && stats.netChips == 40, "summary");
    std::cout << "T-06 OK: 140 chips, 2 rounds, +40\n";
}
