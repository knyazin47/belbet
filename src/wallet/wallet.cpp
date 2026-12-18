#include "wallet/wallet.h"  // Класс Wallet, ограничения ставки и статусы расчёта.

#include <limits>  // Максимум типа Chips для проверки переполнения баланса.

Wallet::Wallet() : balance_(kStartingBalance) {}

Chips Wallet::balance() const {
    return balance_;
}

bool Wallet::canPlay() const {
    return pendingStake_ == 0 && balance_ >= kMinStake;
}

WalletStatus Wallet::checkStake(Chips stake) const {
    if (pendingStake_ != 0) {
        return WalletStatus::InvalidRoundState;
    }
    if (stake < kMinStake || stake > kMaxStake) {
        return WalletStatus::StakeOutOfRange;
    }
    if (stake > balance_) {
        return WalletStatus::InsufficientFunds;
    }
    return WalletStatus::Ok;
}

WalletStatus Wallet::beginRound(Chips stake) {
    const WalletStatus status = checkStake(stake);
    if (status != WalletStatus::Ok) {
        return status;
    }
    balance_ -= stake;
    pendingStake_ = stake;
    return WalletStatus::Ok;
}

WalletStatus Wallet::finishRound(Chips payout) {
    if (pendingStake_ == 0) {
        return WalletStatus::InvalidRoundState;
    }

    WalletStatus status = WalletStatus::Ok;
    if (payout < 0) {
        status = WalletStatus::InvalidPayout;
    } else if (payout > std::numeric_limits<Chips>::max() - balance_) {
        status = WalletStatus::BalanceOverflow;
    }

    // Выплата уже включает ставку. При ошибке отменяем только исходное списание.
    balance_ += status == WalletStatus::Ok ? payout : pendingStake_;
    pendingStake_ = 0;
    return status;
}

WalletStatus Wallet::settleRound(Chips stake, Chips payout) {
    const WalletStatus status = beginRound(stake);
    return status == WalletStatus::Ok ? finishRound(payout) : status;
}

void Wallet::reset() {
    balance_ = kStartingBalance;
    pendingStake_ = 0;
}
