#include "src/session/session.h"

static RoundResult history[kHistoryCapacity];
static RoundNumber total = 0;     // сколько раундов сыграно
static Chips startBalance = 0;    // баланс до первого раунда
static SessionSummary summary = {};

static void count(Counters& c, Chips stake, Chips payout) {
    c.played++;
    if (payout > stake) {
        c.wins++;
    } else if (payout == stake) {
        c.refunds++;
    } else {
        c.losses++;
    }
}

void sessionReset() {
    total = 0;
    startBalance = 0;
    summary = SessionSummary();
}

RoundResult sessionRecord(RoundResult round) {
    if (total == 0) {
        startBalance = round.balanceBefore;
    }
    total++;
    round.number = total;

    count(summary.overall, round.stake, round.outcome.payout);
    count(summary.byMode[(int)round.outcome.mode], round.stake, round.outcome.payout);
    summary.netChips = round.balanceAfter - startBalance;

    history[(total - 1) % kHistoryCapacity] = round;
    return round;
}

int sessionHistorySize() {
    if (total < kHistoryCapacity) {
        return (int)total;
    }
    return kHistoryCapacity;
}

bool sessionGetRecent(int offset, RoundResult& out) {
    if (offset < 0 || offset >= sessionHistorySize()) {
        return false;
    }
    out = history[(total - 1 - offset) % kHistoryCapacity];
    return true;
}

SessionSummary sessionSummary() {
    return summary;
}
