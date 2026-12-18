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
    BalanceOverflow,
    InvalidRoundState
};

class Wallet {
public:
    Wallet();
    Chips balance() const;
    bool canPlay() const;

    WalletStatus checkStake(Chips stake) const;
    WalletStatus beginRound(Chips stake);
    WalletStatus finishRound(Chips payout);
    WalletStatus settleRound(Chips stake, Chips payout);
    void reset();

private:
    Chips balance_;
    Chips pendingStake_ = 0;  // Между раундами ставка равна нулю.
};
