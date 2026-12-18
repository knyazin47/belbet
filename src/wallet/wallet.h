#pragma once

#include "common/types.h"  // Тип Chips для баланса, ставки и выплаты.

inline constexpr Chips kStartingBalance = 100;
inline constexpr Chips kMinStake = 10;
inline constexpr Chips kMaxStake = 1000;

enum class WalletStatus {
    Ok,
    StakeOutOfRange,
    InsufficientFunds,
    InvalidPayout,
    BalanceOverflow
};

class Wallet {
public:
    Wallet();
    Chips balance() const;
    bool canPlay() const;

    // Проверить ставку можно до броска. Баланс меняется только при расчёте.
    WalletStatus checkStake(Chips stake) const;
    WalletStatus settleRound(Chips stake, Chips payout);
    void reset();

private:
    Chips balance_;
};
