#pragma once

#include "common/types.h"  // Номер раунда, результат, фишки и количество режимов.

inline constexpr int kHistoryCapacity = 20;

struct Counters {
    RoundNumber played;
    RoundNumber wins;
    RoundNumber refunds;
    RoundNumber losses;
};

struct SessionSummary {
    Counters overall;
    Counters byMode[kGameModeCount];
    Chips netChips;
};

class Session {
public:
    Session() = default;
    void reset();
    RoundResult record(RoundResult round);

    int historySize() const;
    // Смещение 0 даёт последний раунд, 1 — предыдущий.
    bool tryGetRecent(int offset, RoundResult& out) const;
    SessionSummary summary() const;

private:
    RoundResult history[kHistoryCapacity] = {};
    RoundNumber total = 0;
    Chips startBalance = 0;
    SessionSummary stats = {};
};
