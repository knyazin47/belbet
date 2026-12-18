#include "session/session.h"  // Класс Session, размер истории и счётчики по режимам.

static void countResult(Counters& counters, Chips stake, Chips payout) {
    counters.played++;
    if (payout > stake) {
        counters.wins++;
    } else if (payout == stake) {
        counters.refunds++;
    } else {
        counters.losses++;
    }
}

void Session::reset() {
    // При нулевом размере старые записи недоступны и будут перезаписаны.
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

    // Один исход учитываем в двух местах — за всю сессию и по режиму игры.
    const int mode = static_cast<int>(round.outcome.mode);
    countResult(stats.overall, round.stake, round.outcome.payout);
    countResult(stats.byMode[mode], round.stake, round.outcome.payout);
    stats.netChips = round.balanceAfter - startBalance;

    // Номера начинаются с 1, индексы с 0. Раунд 21 снова займёт ячейку 0.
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
    // Сначала отсчитываем раунды назад, затем находим ячейку в массиве.
    const RoundNumber index = total - 1 - static_cast<RoundNumber>(offset);
    out = history[index % kHistoryCapacity];
    return true;
}

SessionSummary Session::summary() const {
    return stats;
}
