#pragma once

#include "common/types.h"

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

void sessionReset();
RoundResult sessionRecord(RoundResult round);
int sessionHistorySize();
bool sessionGetRecent(int offset, RoundResult& out);
SessionSummary sessionSummary();
