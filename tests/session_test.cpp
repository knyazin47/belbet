#include "session/session.h"

#include <cstdlib>
#include <iostream>

// Останавливаемся на первой ошибке. Проверки работают и в Release.
void check(bool ok, const char* message) {
    if (!ok) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

bool sameRound(const RoundResult& a, const RoundResult& b) {
    return a.number == b.number && a.stake == b.stake &&
           a.balanceBefore == b.balanceBefore && a.balanceAfter == b.balanceAfter &&
           a.outcome.mode == b.outcome.mode && a.outcome.payout == b.outcome.payout &&
           a.outcome.prediction == b.outcome.prediction &&
           a.outcome.values[0] == b.outcome.values[0] &&
           a.outcome.values[1] == b.outcome.values[1] &&
           a.outcome.values[2] == b.outcome.values[2];
}

bool counts(const Counters& c, RoundNumber wins, RoundNumber refunds, RoundNumber losses) {
    return c.played == wins + refunds + losses &&
           c.wins == wins && c.refunds == refunds && c.losses == losses;
}

void checkInvalidIndex(const Session& session, int offset) {
    // Если записи нет, функция должна оставить результат без изменений.
    const RoundResult original = {42, 10, 100, 140,
        {GameMode::Roulette777, 50, {7, 7, 7}, DicePrediction::NotApplicable}};
    RoundResult out = original;
    check(!session.tryGetRecent(offset, out), "invalid index accepted");
    check(sameRound(out, original), "invalid index changed output");
}

void checkEmpty(const Session& session) {
    const SessionSummary stats = session.summary();
    check(session.historySize() == 0, "history must be empty");
    check(stats.netChips == 0, "empty session net must be 0");
    check(counts(stats.overall, 0, 0, 0), "overall counters must be zero");
    for (int i = 0; i < kGameModeCount; ++i) {
        check(counts(stats.byMode[i], 0, 0, 0), "mode counters must be zero");
    }
    checkInvalidIndex(session, -1);
    checkInvalidIndex(session, 0);
}

int main() {
    Session session;
    checkEmpty(session);
    std::cout << "OK: empty session\n";

    // T-05. Ставка 10, при ничьей возвращается 10. Баланс остаётся 100.
    const RoundResult draw = {0, 10, 100, 100,
        {GameMode::DiceDuel, 10, {3, 3, 0}, DicePrediction::NotApplicable}};

    for (int i = 1; i <= 21; ++i) {
        const RoundResult saved = session.record(draw);
        check(saved.number == static_cast<RoundNumber>(i), "record: wrong round number");
        const int expectedSize = (i <= 20) ? i : 20;
        check(session.historySize() == expectedSize, "wrong history size");
    }

    // Индекс 0 соответствует последнему раунду, индекс 19 — второму.
    for (int i = 0; i < 20; ++i) {
        RoundResult actual = {};
        check(session.tryGetRecent(i, actual), "missing history entry");
        RoundResult expected = draw;
        expected.number = static_cast<RoundNumber>(21 - i);
        if (!sameRound(actual, expected)) {
            std::cerr << "FAIL: offset " << i << ", expected round " << expected.number
                      << ", got " << actual.number << ". Check order and saved fields.\n";
            return 1;
        }
    }
    checkInvalidIndex(session, -1);
    checkInvalidIndex(session, 20);
    const SessionSummary totals = session.summary();
    check(counts(totals.overall, 0, 21, 0), "expected 21 refunds, including oldest round");
    check(totals.netChips == 0, "21 refunds must give net 0");
    std::cout << "T-05 OK: history 21..2, played 21, refunds 21, net 0\n";

    // Проверяем независимость сессий и второй оборот кольцевого массива.
    Session other;
    checkEmpty(other);
    for (int i = 0; i < 20; ++i) {
        session.record(draw);
    }
    checkEmpty(other);
    other.reset();
    RoundResult recent = {};
    check(session.tryGetRecent(0, recent) && recent.number == 41, "expected round 41");
    check(session.tryGetRecent(19, recent) && recent.number == 22, "expected round 22");
    check(counts(session.summary().overall, 0, 41, 0), "expected 41 refunds");

    // Смешанный пример. Первая победа уйдёт из истории, но останется в итоге.
    session.reset();
    checkEmpty(session);
    const RoundResult win = {0, 10, 150, 190,
        {GameMode::Roulette777, 50, {7, 7, 7}, DicePrediction::NotApplicable}};
    const RoundResult loss = {0, 10, 190, 180,
        {GameMode::DiceDuel, 0, {1, 6, 0}, DicePrediction::NotApplicable}};
    const RoundResult seven = {0, 10, 180, 180,
        {GameMode::DiceOverUnder, 10, {3, 4, 0}, DicePrediction::AboveSeven}};
    check(session.record(win).number == 1, "first round after reset must be 1");
    session.record(loss);
    for (int i = 0; i < 19; ++i) {
        session.record(seven);
    }

    const SessionSummary mixed = session.summary();
    check(counts(mixed.overall, 1, 19, 1), "expected 1 win, 19 refunds, 1 loss");
    check(counts(mixed.byMode[static_cast<int>(GameMode::Roulette777)], 1, 0, 0), "777: expected one win");
    check(counts(mixed.byMode[static_cast<int>(GameMode::DiceDuel)], 0, 0, 1), "duel: expected one loss");
    check(counts(mixed.byMode[static_cast<int>(GameMode::DiceOverUnder)], 0, 19, 0), "over/under: expected 19 refunds");
    check(mixed.netChips == 30, "net must be 180 - 150 = 30");
    RoundResult oldest = {};
    check(session.tryGetRecent(19, oldest), "oldest visible round missing");
    RoundResult expectedLoss = loss;
    expectedLoss.number = 2;
    check(sameRound(oldest, expectedLoss), "oldest visible round must be the lost duel");
    std::cout << "OK: all 3 modes, net +30\n";

    session.reset();
    checkEmpty(session);
    check(session.record(draw).number == 1, "round number after reset must be 1");
    std::cout << "OK: reset and restart at round 1\nALL TESTS PASSED\n";
    return 0;
}
