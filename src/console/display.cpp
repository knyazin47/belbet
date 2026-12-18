#include "console/display.h"
#include "dice/dice.h"
#include "roulette777/roulette777.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <chrono>
#include <iomanip>
#include <ostream>
#include <thread>

// Команды терминала меняют цвет последующего текста. В конце блока возвращаем обычный.
static const char gold[] = "\033[1;33m";
static const char green[] = "\033[1;32m";
static const char red[] = "\033[1;31m";
static const char normal[] = "\033[0m";
static const char line[] = "  ------------------------------------------------------\n";

static bool effects = false;

void enableEffects() {
    effects = true;
}

static void color(std::ostream& out, const char* code) {
    if (effects) {
        out << code;
    }
}

static void waitFrame(std::ostream& out, int milliseconds) {
    out.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

void startScreen(std::ostream& out) {
    // Очищаем только видимую область перед новым действием. После раунда
    // меню появится ниже, и результат останется перед глазами.
    if (effects) {
        out << "\033[2J\033[H";
    }
}

void printWelcome(std::ostream& out) {
    if (!effects) {
        return;
    }
    startScreen(out);
    const char* logo[] = {
        "████   █████  █      ████   █████  █████",
        "█   █  █      █      █   █  █        █  ",
        "████   ████   █      ████   ████     █  ",
        "█   █  █      █      █   █  █        █  ",
        "████   █████  █████  ████   █████    █  "
    };

    color(out, gold);
    out << "\n    *    *    *    *    *    *    *    *    *    *    *\n\n";
    for (const char* row : logo) {
        out << "         " << row << '\n';
        waitFrame(out, 80);
    }
    color(out, red);
    out << "\n                   ";
    for (int i = 0; i < 3; ++i) {
        out << " [ 7 ] ";
        waitFrame(out, 170);
    }
    color(out, normal);
    out << "\n\n               Добро пожаловать в Belbet!\n";
}

void printMenu(Chips balance, std::ostream& out) {
    color(out, gold);
    out << "\n  ==========  B E L B E T  ==========    Баланс: " << balance << '\n';
    color(out, normal);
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
    color(out, gold);
    out << "\n  " << modeName(mode) << '\n';
    color(out, normal);
    if (mode == GameMode::Roulette777) {
        out << "    777 — x" << k777JackpotMultiplier << ", другая тройка — x"
            << k777TripleMultiplier << ", пара — x" << k777PairMultiplier
            << ".\n    Три разных символа — проигрыш.\n";
    } else if (mode == GameMode::DiceDuel) {
        out << "    Ваш кубик больше — x" << kDiceWinMultiplier
            << ", равен — возврат.\n    Меньше — проигрыш.\n";
    } else {
        out << "    Угадали, выше сумма или ниже 7 — x" << kDiceWinMultiplier
            << ". Сумма 7 — возврат.\n    Неверный прогноз — проигрыш.\n";
    }
}

static void showReels(const GameOutcome& game, std::ostream& out) {
    // Значения уже выпали. Для промежуточных кадров просто перебираем символы.
    out << "               +-------+-------+-------+\n";
    if (effects) {
        for (int frame = 0; frame < 12; ++frame) {
            out << "\r           >>> |";
            for (int reel = 0; reel < 3; ++reel) {
                // На кадрах 4 и 8 останавливаются первые два барабана.
                const bool stopped = frame >= (reel + 1) * 4;
                const int value = stopped ? game.values[reel] : k777Symbols[(frame + reel) % k777SymbolCount];
                out << "   " << value << "   |";
            }
            out << " <<<";
            waitFrame(out, 65);
        }
        out << '\r';
    }
    color(out, gold);
    out << "           >>> |   " << game.values[0] << "   |   " << game.values[1]
        << "   |   " << game.values[2] << "   | <<<\n";
    color(out, normal);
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
    if (effects) {
        for (int frame = 0; frame < 7; ++frame) {
            drawDice(frame % 6 + 1, (frame * 5 + 2) % 6 + 1, out);
            waitFrame(out, 80);
            // Возвращаем курсор к первой из пяти строк рисунка.
            out << "\033[5A";
        }
    }
    color(out, gold);
    drawDice(first, second, out);
    color(out, normal);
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
        showReels(game, out);
    } else {
        showDice(game, out);
    }

    out << "\n    ";
    if (game.payout > round.stake) {
        color(out, green);
        if (game.mode == GameMode::Roulette777 && game.payout == k777JackpotMultiplier * round.stake) {
            out << "Джекпот! ";
        }
        out << "Выигрыш  +" << game.payout - round.stake;
    } else if (game.payout == round.stake) {
        color(out, gold);
        out << "Возврат ставки";
    } else {
        color(out, red);
        out << "Проигрыш  " << game.payout - round.stake;
    }
    color(out, normal);
    out << "\n    Ставка: " << round.stake << "    Выплата: " << game.payout
        << "\n    Баланс: " << round.balanceBefore << " - " << round.stake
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
        out << "777       " << game.values[0] << ' ' << game.values[1] << ' ' << game.values[2];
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
    color(out, gold);
    out << "\n  ================== Итоги сессии ======================\n";
    color(out, normal);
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
