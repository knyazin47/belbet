#include "wallet/wallet.h"  // Класс Wallet, ограничения ставки и статусы расчёта.

#include <limits>  // Максимум типа Chips для проверки переполнения баланса.

Wallet::Wallet() : balance_(kStartingBalance) {}

Chips Wallet::balance() const {
    return balance_;
}

bool Wallet::canPlay() const {
    return balance_ >= kMinStake;
}

WalletStatus Wallet::checkStake(Chips stake) const {
    if (stake < kMinStake || stake > kMaxStake) {
        return WalletStatus::StakeOutOfRange;
    }
    if (stake > balance_) {
        return WalletStatus::InsufficientFunds;
    }
    return WalletStatus::Ok;
}

WalletStatus Wallet::settleRound(Chips stake, Chips payout) {
    const WalletStatus status = checkStake(stake);
    if (status != WalletStatus::Ok) {
        return status;
    }

    if (payout < 0) {
        return WalletStatus::InvalidPayout;
    }

    // Ставка уже входит в выплату, поэтому сначала вычитаем её из баланса.
    const Chips remainder = balance_ - stake;
    const Chips maxChips = std::numeric_limits<Chips>::max();

    // Проверяем, поместится ли выплата в Chips, до сложения.
    if (payout > maxChips - remainder) {
        return WalletStatus::BalanceOverflow;
    }

    balance_ = remainder + payout;
    return WalletStatus::Ok;
}

void Wallet::reset() {
    balance_ = kStartingBalance;
}
