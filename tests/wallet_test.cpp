#include "tests.h"

#include "wallet/wallet.h"

#include <iostream>
#include <limits>

void testWallet() {
    Wallet wallet;
    check(wallet.balance() == 100 && wallet.canPlay(), "initial balance");
    check(wallet.checkStake(9) == WalletStatus::StakeOutOfRange, "minimum stake");
    check(wallet.checkStake(1001) == WalletStatus::StakeOutOfRange, "maximum stake");
    check(wallet.checkStake(101) == WalletStatus::InsufficientFunds, "funds");
    check(wallet.settleRound(101, 202) == WalletStatus::InsufficientFunds, "invalid settlement");
    check(wallet.settleRound(10, -1) == WalletStatus::InvalidPayout, "negative payout");
    check(wallet.balance() == 100, "invalid input changed balance");

    // При ставке 10 останется 90. С максимальной выплатой сумма уже не поместится.
    const Chips limit = std::numeric_limits<Chips>::max();
    check(wallet.settleRound(10, limit) == WalletStatus::BalanceOverflow, "overflow");
    check(wallet.balance() == 100, "overflow changed balance");
    check(wallet.settleRound(10, limit - 90) == WalletStatus::Ok, "exact balance limit");
    check(wallet.balance() == limit, "maximum balance");
    check(wallet.checkStake(1000) == WalletStatus::Ok, "maximum stake must be accepted");

    wallet.reset();
    check(wallet.settleRound(90, 0) == WalletStatus::Ok, "lose 90");
    check(wallet.balance() == 10 && wallet.canPlay(), "minimum playable balance");
    check(wallet.settleRound(10, 0) == WalletStatus::Ok, "lose last 10");
    check(wallet.balance() == 0 && !wallet.canPlay(), "empty wallet");
    wallet.reset();
    check(wallet.balance() == 100 && wallet.canPlay(), "reset wallet");

    std::cout << "T-02 OK: limits, overflow, zero balance and reset\n";
}
