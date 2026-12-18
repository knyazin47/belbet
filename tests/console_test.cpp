#include "tests.h"

#include "console/console.h"
#include "dice/dice.h"
#include "roulette777/roulette777.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <iostream>
#include <limits>
#include <sstream>

// Вводим команды как в консоли и сохраняем весь ответ программы.
static std::string run(const std::string& commands, Wallet& wallet, Session& session,
                       std::mt19937& rng) {
    std::istringstream in(commands);
    std::ostringstream out;
    check(runConsole(in, out, wallet, session, rng) == 0, "exit code");
    return out.str();
}

static void checkRulesAndEmptyWallet() {
    Wallet wallet;
    Session session;
    std::mt19937 rng(777);
    const std::mt19937 initial = rng;

    check(wallet.settleRound(100, 0) == WalletStatus::Ok, "prepare zero balance");
    const std::string text = run("9\n1\n2\n5\n0\n", wallet, session, rng);
    check(text.find("Доступны пункты 3, 4, 5 и 0") != std::string::npos, "available actions");
    check(text.find("Ставка (0") == std::string::npos, "stake without chips");
    check(text.find("Выплата включает ставку") != std::string::npos, "rules");
    check(text.find("Сумма 7") != std::string::npos, "prediction rules");
    check(wallet.balance() == 0 && session.historySize() == 0 && rng == initial,
          "rules or unavailable games changed state");
}

static void checkRoundDisplay() {
    std::ostringstream out;
    printRound({1, 10, 100, 140, evaluate777(10, 7, 7, 7)}, out);
    printRound({2, 20, 140, 140, evaluateDiceDuel(20, 3, 3)}, out);
    const std::string text = out.str();
    check(text.find("Джекпот!") != std::string::npos, "jackpot message");
    check(text.find("100 - 10 + 50 = 140") != std::string::npos, "shown balance");
    check(text.find("Игрок: 3 | Дилер: 3") != std::string::npos, "shown dice");
    check(text.find("Возврат ставки") != std::string::npos, "draw message");
    check(text.find('\033') == std::string::npos, "terminal codes in plain output");
}

static void checkHistoryDisplay(const std::string& text) {
    // Пункт 3 должен показать раунды до возврата в меню. Второй отчёт будет при выходе.
    const std::size_t history = text.find("Последние раунды");
    const std::size_t third = text.find("3   Выше 7", history);
    const std::size_t second = text.find("2   Дуэль", history);
    const std::size_t first = text.find("1   777", history);
    const std::size_t menu = text.find("Ваш выбор", history);
    check(third < second && second < first && first < menu && menu != std::string::npos,
          "history must list all three rounds newest first before the next menu");
}

void testConsole() {
    checkRoundDisplay();
    checkRulesAndEmptyWallet();

    Chips value = 42;
    for (const char* text : {"", " ", "+", "10abc", "1.5", "9223372036854775808",
                             "-9223372036854775809"}) {
        check(!tryParseNumber(text, value) && value == 42, "failed parse changed value");
    }
    check(tryParseNumber("  +10 \t", value) && value == 10, "spaces and sign");
    check(tryParseNumber("9223372036854775807", value) &&
          value == std::numeric_limits<Chips>::max(), "maximum");
    check(tryParseNumber("-9223372036854775808", value) &&
          value == std::numeric_limits<Chips>::min(), "minimum");

    Wallet wallet;
    Session session;
    std::mt19937 rng(777);
    const std::mt19937 initial = rng;

    // Ошибки и отмена не должны даже запускать генератор.
    std::string text = run("abc\n1\n12abc\n99999999999999999999999\n1001\n101\n0\n0\n",
                           wallet, session, rng);
    check(text.find("Введите целое число.") != std::string::npos, "format");
    check(text.find("Число слишком большое") != std::string::npos, "stake overflow");
    check(text.find("Ставка должна быть от") != std::string::npos, "stake range");
    check(text.find("Недостаточно фишек") != std::string::npos, "funds");
    text = run("-9223372036854775809\n0\n", wallet, session, rng);
    check(text.find("Число слишком большое") != std::string::npos, "menu overflow");
    check(text.find("Раундов пока нет") != std::string::npos, "empty history");
    std::cout << "T-08 OK: format, overflow, range, funds\n";

    for (const char* input : {"", "1\n", "2\n", "2\n2\n", "2\n2\n0\n1\n", "2\n2\n1\n0\n0\n"}) {
        text = run(input, wallet, session, rng);
        check(text.find("Итоги сессии") != std::string::npos &&
              text.find("Итоги сессии") == text.rfind("Итоги сессии"), "one final report");
        check(wallet.balance() == 100 && session.historySize() == 0 && rng == initial,
              "invalid input, cancellation or EOF changed state");
    }
    std::cout << "T-09 OK: cancellation and EOF\n";

    text = run("1\n10\n2\n1\n10\n2\n2\n2\n10\n3\n0\n", wallet, session, rng);
    checkHistoryDisplay(text);
    // Вращение барабанов и просмотр истории не должны расходовать случайные числа.
    std::mt19937 expected = initial;
    play777(10, expected);
    playDiceDuel(10, expected);
    playDiceOverUnder(10, DicePrediction::AboveSeven, expected);
    check(rng == expected, "extra random draws");
    check(session.historySize() == 3 && session.summary().overall.played == 3, "three rounds");
    Chips balance = 100;
    for (int i = 0; i < 3; ++i) {
        RoundResult round{};
        check(session.tryGetRecent(2 - i, round), "history");
        check(static_cast<int>(round.outcome.mode) == i && round.stake == 10, "mode and stake");
        check(round.balanceBefore == balance, "balance before round");
        balance = balance - round.stake + round.outcome.payout;
        check(round.balanceAfter == balance, "balance after round");
    }
    check(wallet.balance() == balance && session.summary().netChips == balance - 100, "total");
    run("4\n0\n", wallet, session, rng);
    check(wallet.balance() == 100 && session.historySize() == 0 &&
          session.summary().overall.played == 0, "reset");
    run("1\n10\n0\n", wallet, session, rng);
    RoundResult first{};
    check(session.tryGetRecent(0, first) && first.number == 1, "restart at 1");
    std::cout << "T-07 OK: games, history, reset and restart\n";
}
