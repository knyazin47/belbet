#include "reports/reports.h"  // Просмотр истории и итоговый экран.
#include "cabinet/cabinet.h"  // Поле, кнопки и цветные надписи.
#include "input/input.h"      // Выбор отчёта и перелистывание истории.
#include "session/session.h"  // Счётчики и последние раунды.

#include <iostream>  // Смена фона кнопок.
#include <string>    // Числа и подписи в строках отчёта.

namespace reports {

using namespace cabinet;
using std::string;
using std::to_string;

static constexpr int pageSize = 6;

static const char* resultColor(Chips change) {
    if (change > 0) return mint;
    if (change < 0) return red;
    return gold;
}

static void counters(int row, const string& label, const Counters& count) {
    put(row, 1, white, label);
    put(row, 11, white, to_string(count.played));
    put(row, 19, mint, to_string(count.wins));
    put(row, 28, gold, to_string(count.refunds));
    put(row, 39, red, to_string(count.losses));
}

static void historyRow(int row, const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    string name = "777";
    string values = to_string(game.values[0]) + " " + to_string(game.values[1]);
    if (game.mode == GameMode::Roulette777) {
        values += " " + to_string(game.values[2]);
    } else if (game.mode == GameMode::DiceDuel) {
        name = "Дуэль";
    } else {
        name = game.prediction == DicePrediction::AboveSeven ? "Выше 7" : "Ниже 7";
    }
    const Chips change = game.payout - round.stake;
    put(row, 1, muted, to_string(round.number));
    put(row, 7, white, name);
    put(row, 16, cyan, values);
    put(row, 24, white, to_string(round.stake));
    put(row, 32, resultColor(change), signedChips(change));
    put(row, 41, white, to_string(round.balanceAfter));
}

static void menu(const Session& session, Chips balance) {
    clear(balance);
    const SessionSummary stats = session.summary();
    center(1, gold, "ИТОГИ СЕССИИ");
    center(3, white, "Раундов  " + to_string(stats.overall.played)
        + "       Итог  " + signedChips(stats.netChips));
    center(6, cyan, "ИСТОРИЯ РАУНДОВ");
    center(7, white, "Ставки, результаты и баланс после каждой игры");
    center(10, cyan, "СТАТИСТИКА ПО ИГРАМ");
    center(11, white, "Победы, возвраты и поражения за всю сессию");
    choices("История", "Статистика");
}

static void history(const Session& session, Chips balance, int page) {
    clear(balance);
    center(1, gold, "ИСТОРИЯ РАУНДОВ");
    const int pages = (session.historySize() + pageSize - 1) / pageSize;
    if (pages == 0) {
        center(6, muted, "Раундов пока нет");
    } else {
        put(3, 1, cyan, "№     Игра     Исход   Ставка  Итог     Баланс");
        RoundResult round{};
        for (int i = 0; i < pageSize && session.tryGetRecent(page * pageSize + i, round); ++i) {
            historyRow(5 + i, round);
        }
    }

    std::cout << panel;
    if (pages > 1) center(14, gold, to_string(page + 1) + " / " + to_string(pages));
    if (page > 0) button(1, "2", "Назад", 16);
    menuButton(16);
    if (page + 1 < pages) button(38, "1", "Дальше", 16);
}

static void statistics(const Session& session, Chips balance, bool final) {
    clear(balance);
    const SessionSummary stats = session.summary();
    center(1, gold, final ? "ИТОГИ СЕССИИ" : "СТАТИСТИКА ПО ИГРАМ");
    put(3, 1, cyan, "Игра      Раунды  Победы   Возвраты   Поражения");
    counters(5, "777", stats.byMode[static_cast<int>(GameMode::Roulette777)]);
    counters(6, "Дуэль", stats.byMode[static_cast<int>(GameMode::DiceDuel)]);
    counters(7, "Прогноз", stats.byMode[static_cast<int>(GameMode::DiceOverUnder)]);
    counters(9, "Всего", stats.overall);
    center(11, resultColor(stats.netChips), "Итог сессии   " + signedChips(stats.netChips));
}

bool browse(const Session& session, Chips balance) {
    menu(session, balance);
    const int choice = input::choice(2);
    if (choice <= 0) return choice == 0;
    if (choice == 2) {
        statistics(session, balance, false);
        menuButton(15);
        return input::choice(0) == 0;
    }

    int page = 0;
    while (true) {
        history(session, balance, page);
        const int key = input::choice(2);
        if (key <= 0) return key == 0;
        if (key == 1 && (page + 1) * pageSize < session.historySize()) ++page;
        if (key == 2 && page > 0) --page;
    }
}

void finalScreen(const Session& session, Chips balance, bool waitForExit) {
    if (waitForExit) input::discardKeys();
    statistics(session, balance, true);
    std::cout << panel;
    center(14, white, "Спасибо за игру!");
    if (waitForExit) {
        const string label = "Завершить";
        button((width - 4 - cells(label)) / 2, "0", label, 16);
        input::choice(0);
    }
    moveTo(19, 0);
}

}  // namespace reports
