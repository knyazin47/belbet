#include "session/session.h"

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

void Session::reset() {
    total = 0;
    startBalance = 0;
    stats = {};
}

RoundResult Session::record(RoundResult round) {
    // Баланс до первого раунда нужен и после вытеснения этой записи.
    if (total == 0) {
        startBalance = round.balanceBefore;
    }
    total++;
    round.number = total;

    count(stats.overall, round.stake, round.outcome.payout);
    count(stats.byMode[static_cast<int>(round.outcome.mode)], round.stake, round.outcome.payout);
    stats.netChips = round.balanceAfter - startBalance;

    // После заполнения массива очередной раунд заменяет самый старый.
    history[(total - 1) % kHistoryCapacity] = round;
    return round;
}

int Session::historySize() const {
    if (total < kHistoryCapacity) {
        return static_cast<int>(total);
    }
    return kHistoryCapacity;
}

bool Session::tryGetRecent(int offset, RoundResult& out) const {
    if (offset < 0 || offset >= historySize()) {
        return false;
    }
    // Отсчитываем от последней записи назад. Индекс уже проверен.
    const RoundNumber index = total - 1 - static_cast<RoundNumber>(offset);
    out = history[index % kHistoryCapacity];
    return true;
}

SessionSummary Session::summary() const {
    return stats;
}
