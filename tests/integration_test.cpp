#include "tests.h"

#include "dice/dice.h"
#include "roulette777/roulette777.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <iostream>

// Контрольный раунд с уже заданным исходом. Генератор для него не нужен.
static void play(Wallet& wallet, Session& session, Chips stake, GameOutcome result) {
    const Chips before = wallet.balance();
    check(wallet.checkStake(stake) == WalletStatus::Ok, "stake");
    check(wallet.settleRound(stake, result.payout) == WalletStatus::Ok, "settlement");
    session.record({0, stake, before, wallet.balance(), result});
}

void testIntegration() {
    Wallet wallet;
    Session session;

    play(wallet, session, 10, evaluate777(10, 7, 7, 7));
    check(wallet.balance() == 140, "jackpot");
    play(wallet, session, 20, evaluateDiceDuel(20, 3, 3));
    const SessionSummary stats = session.summary();
    check(wallet.balance() == 140 && session.historySize() == 2, "balance after draw");
    check(stats.overall.wins == 1 && stats.overall.refunds == 1 && stats.netChips == 40, "summary");
    std::cout << "T-06 OK: 140 chips, 2 rounds, +40\n";
}
