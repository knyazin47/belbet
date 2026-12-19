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
    startBalance = 0;
    stats = {};
}

RoundNumber Session::nextRoundNumber() const {
    return stats.overall.played + 1;
}

RoundResult Session::record(RoundResult round) {
    round.number = nextRoundNumber();
    // Баланс до первого раунда нужен и после вытеснения этой записи.
    if (round.number == 1) {
        startBalance = round.balanceBefore;
    }

    // Один исход учитываем в двух местах — за всю сессию и по режиму игры.
    const int mode = static_cast<int>(round.outcome.mode);
    countResult(stats.overall, round.stake, round.outcome.payout);
    countResult(stats.byMode[mode], round.stake, round.outcome.payout);
    stats.netChips = round.balanceAfter - startBalance;

    // Номера начинаются с 1, индексы с 0. Раунд 21 снова займёт ячейку 0.
    history[(round.number - 1) % kHistoryCapacity] = round;
    return round;
}

int Session::historySize() const {
    if (stats.overall.played < kHistoryCapacity) {
        return stats.overall.played;
    }
    return kHistoryCapacity;
}

bool Session::tryGetRecent(int offset, RoundResult& out) const {
    if (offset < 0 || offset >= historySize()) {
        return false;
    }
    // Сначала отсчитываем раунды назад, затем находим ячейку в массиве.
    const int index = stats.overall.played - 1 - offset;
    out = history[index % kHistoryCapacity];
    return true;
}

SessionSummary Session::summary() const {
    return stats;
}
