#include "console/display.h"          // Объявления функций текстового меню и отчёта.
#include "dice/dice.h"                // Множитель выигрыша в правилах костей.
#include "roulette777/roulette777.h"  // Множители выплат и проверка джекпота.
#include "session/session.h"          // Счётчики и последние раунды для отчёта.
#include "wallet/wallet.h"            // Минимальная ставка для доступа к играм.

#include <iomanip>  // Выравнивание столбцов отчёта через setw.
#include <ostream>  // Запись текста и чисел в поток через оператор <<.

// Вывод без позиционирования курсора для маленьких окон и перенаправления в файл.
static const char line[] = "  ------------------------------------------------------\n";

void printMenu(Chips balance, std::ostream& out) {
    out << "\n  ==========  B E L B E T  ==========    Баланс: " << balance << '\n';
    if (balance >= kMinStake) {
        out << "    [1] Рулетка 777             [2] Кости\n";
    } else {
        out << "    Для игры нужна новая сессия (пункт 4).\n";
    }
    out << "    [3] История и статистика    [4] Новая сессия\n"
        << "    [5] Правила                 [0] Выход\n" << line;
}

static const char* modeName(GameMode mode) {
    switch (mode) {
        case GameMode::Roulette777: return "Рулетка 777";
        case GameMode::DiceDuel: return "Дуэль";
        case GameMode::DiceOverUnder: return "Выше или ниже семи";
    }
    return "Неизвестный режим";
}

void printRules(GameMode mode, std::ostream& out) {
    out << "\n  " << modeName(mode) << '\n';
    if (mode == GameMode::Roulette777) {
        out << "    777 — x" << k777JackpotMultiplier << ", другая тройка — x"
            << k777TripleMultiplier << ", пара — x" << k777PairMultiplier
            << ".\n    Три разных символа — проигрыш.\n"
            << "    Демо: ставка " << k777DemoStake << " гарантирует 777.\n";
    } else if (mode == GameMode::DiceDuel) {
        out << "    Ваш кубик больше — x" << kDiceWinMultiplier
            << ", равен — возврат.\n    Меньше — проигрыш.\n";
    } else {
        out << "    Угадали, выше сумма или ниже 7 — x" << kDiceWinMultiplier
            << ". Сумма 7 — возврат.\n    Неверный прогноз — проигрыш.\n";
    }
}

static void showReels(const GameOutcome& game, std::ostream& out) {
    out << "               +-------+-------+-------+\n";
    out << "           >>> |   " << game.values[0] << "   |   " << game.values[1]
        << "   |   " << game.values[2] << "   | <<<\n";
    out << "               +-------+-------+-------+\n";
}

// Расположение точек в верхней, средней и нижней строках грани.
static void drawDice(int first, int second, std::ostream& out) {
    const char* top[]    = {"", "     ", "o    ", "o    ", "o   o", "o   o", "o   o"};
    const char* middle[] = {"", "  o  ", "     ", "  o  ", "     ", "  o  ", "o   o"};
    const char* bottom[] = {"", "     ", "    o", "    o", "o   o", "o   o", "o   o"};

    out << "              +-------+           +-------+\n"
        << "              | " << top[first]    << " |           | " << top[second]    << " |\n"
        << "              | " << middle[first] << " |           | " << middle[second] << " |\n"
        << "              | " << bottom[first] << " |           | " << bottom[second] << " |\n"
        << "              +-------+           +-------+\n";
}

static void showDice(const GameOutcome& game, std::ostream& out) {
    const int first = game.values[0];
    const int second = game.values[1];
    if (game.mode == GameMode::DiceDuel) {
        out << "                Игрок               Дилер\n";
    } else {
        out << "    Прогноз: "
            << (game.prediction == DicePrediction::BelowSeven ? "ниже" : "выше")
            << " семи\n";
    }
    drawDice(first, second, out);
    if (game.mode == GameMode::DiceDuel) {
        out << "    Игрок: " << first << " | Дилер: " << second << '\n';
    } else {
        out << "    Кубики: " << first << " и " << second << " | Сумма: " << first + second << '\n';
    }
}

void printRound(const RoundResult& round, std::ostream& out) {
    const GameOutcome& game = round.outcome;
    out << '\n' << line << "    Раунд №" << round.number << " | " << modeName(game.mode) << "\n\n";
    if (game.mode == GameMode::Roulette777) {
        if (round.stake == k777DemoStake) out << "    ДЕМО\n";
        showReels(game, out);
    } else {
        showDice(game, out);
    }

    out << "\n    ";
    if (game.payout > round.stake) {
        if (game.mode == GameMode::Roulette777 && game.payout == k777JackpotMultiplier * round.stake) {
            out << "Джекпот!";
        } else {
            out << "Выигрыш";
        }
        out << " | +" << game.payout;
    } else if (game.payout == round.stake) {
        out << "Возврат ставки | +" << game.payout;
    } else {
        out << "Проигрыш | " << game.payout - round.stake;
    }
    out << "\n    Баланс: " << round.balanceBefore << " - " << round.stake
        << " + " << game.payout << " = " << round.balanceAfter << '\n';
}

static void printCounters(const char* name, const Counters& c, std::ostream& out) {
    out << "    " << name << std::setw(8) << c.played << std::setw(9) << c.wins
        << std::setw(12) << c.refunds << std::setw(11) << c.losses << '\n';
}

static void printHistoryRow(const RoundResult& round, std::ostream& out) {
    const GameOutcome& game = round.outcome;
    out << "    " << std::setw(3) << round.number << "   ";
    if (game.mode == GameMode::Roulette777) {
        out << (round.stake == k777DemoStake ? "777 демо  " : "777       ")
            << game.values[0] << ' ' << game.values[1] << ' ' << game.values[2];
    } else {
        if (game.mode == GameMode::DiceDuel) {
            out << "Дуэль     ";
        } else {
            out << (game.prediction == DicePrediction::BelowSeven ? "Ниже 7    " : "Выше 7    ");
        }
        out << game.values[0] << " : " << game.values[1];
    }
    const Chips change = game.payout - round.stake;
    out << std::setw(9) << round.stake;
    if (change > 0) {
        out << std::showpos;
    }
    out << std::setw(9) << change
        << std::noshowpos << ' ' << std::setw(10) << round.balanceAfter << '\n';
}

void printSessionReport(const Session& session, Chips balance, std::ostream& out) {
    const SessionSummary stats = session.summary();
    out << "\n  ================== Итоги сессии ======================\n";
    out << "    Баланс: " << balance << "    Чистый итог: ";
    if (stats.netChips > 0) {
        out << '+';
    }
    out << stats.netChips << '\n';
    if (session.historySize() == 0) {
        out << "    Раундов пока нет\n";
        return;
    }

    out << "\n    Игра         Раундов    Побед   Возвратов  Поражений\n";
    printCounters("777         ", stats.byMode[static_cast<int>(GameMode::Roulette777)], out);
    printCounters("Дуэль       ", stats.byMode[static_cast<int>(GameMode::DiceDuel)], out);
    printCounters("Прогноз     ", stats.byMode[static_cast<int>(GameMode::DiceOverUnder)], out);
    printCounters("Всего       ", stats.overall, out);

    out << '\n' << line << "    Последние раунды (до " << kHistoryCapacity << ")\n"
        << "      №   Игра      Исход   Ставка     Итог     Баланс\n";
    RoundResult round{};
    for (int i = 0; i < session.historySize(); ++i) {
        if (session.tryGetRecent(i, round)) {
            printHistoryRow(round, out);
        }
    }
}
