#include "wallet/wallet.h"
#include <limits>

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
    WalletStatus status = checkStake(stake);
    if (status != WalletStatus::Ok) {
        return status;
    }

    if (payout < 0) {
        return WalletStatus::InvalidPayout;
    }

    const Chips remainder = balance_ - stake;
    const Chips maxChips = std::numeric_limits<Chips>::max();

    if (payout > maxChips - remainder) {
        return WalletStatus::BalanceOverflow;
    }

    balance_ = remainder + payout;
    return WalletStatus::Ok;
}

void Wallet::reset() {
    balance_ = kStartingBalance;
}

/*• Защита от переполнения (BalanceOverflow): В методе settleRound проверка выполняется строго до сложения через сравнение payout с разницей между максимумом типа Chips (std::numeric_limits<Chips>::max()) и остатком balance_ - stake.
• Атомарность при ошибках: Любой возврат статуса ошибки (StakeOutOfRange, InsufficientFunds, InvalidPayout, BalanceOverflow) происходит до изменения поля balance_, поэтому исходный баланс гарантированно сохраняется.
• Обработка крайних случаев: При проигрыше (payout == 0) баланс корректно уменьшается на размер ставки (вплоть до 0), а при возврате (payout == stake) — остаётся неизменным.*/