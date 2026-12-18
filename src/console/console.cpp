#include "console/console.h"
#include "dice/dice.h"
#include "roulette777/roulette777.h"
#include "session/session.h"
#include "wallet/wallet.h"
#include <cctype>
#include <istream>
#include <ostream>
#include <stdexcept>

// Меню и ставка должны различать ошибку записи числа и переполнение.
enum class ParseStatus { Ok, Invalid, Overflow };

static ParseStatus parseNumber(const std::string& line, Chips& out) {
    try {
        std::size_t end = 0;
        const Chips number = std::stoll(line, &end, 10);

        // stoll прочитает 10 даже из "10abc". Проверяем остаток строки.
        for (std::size_t i = end; i < line.size(); ++i) {
            if (!std::isspace(static_cast<unsigned char>(line[i]))) {
                return ParseStatus::Invalid;
            }
        }
        out = number;
        return ParseStatus::Ok;
    } catch (const std::invalid_argument&) {
        return ParseStatus::Invalid;
    } catch (const std::out_of_range&) {
        return ParseStatus::Overflow;
    }
}

bool tryParseNumber(const std::string& line, Chips& out) {
    return parseNumber(line, out) == ParseStatus::Ok;
}

static bool readNumber(std::istream& in, std::ostream& out, const char* prompt, Chips& value) {
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) {
            return false;
        }
        const ParseStatus status = parseNumber(line, value);
        if (status == ParseStatus::Ok) {
            return true;
        }
        if (status == ParseStatus::Overflow) {
            out << "Число слишком большое по модулю. Введите меньше цифр.\n";
        } else {
            out << "Введите целое число.\n";
        }
    }
}

void printMenu(Chips balance, std::ostream& out) {
    out << "\n=== BELBET ===   Баланс: " << balance << '\n';
    if (balance < kMinStake) {
        out << "Для игры нужна новая сессия (пункт 4).\n";
    } else {
        out << "1. Рулетка 777\n2. Кости\n";
    }
    out << "3. История и статистика\n4. Новая сессия\n0. Выход\n";
}

static const char* modeName(GameMode mode) {
    switch (mode) {
        case GameMode::Roulette777: return "Рулетка 777";
        case GameMode::DiceDuel: return "Дуэль";
        case GameMode::DiceOverUnder: return "Выше или ниже семи";
    }
    return "Неизвестный режим";
}

void printRound(const RoundResult& round, std::ostream& out) {
    const GameOutcome& game = round.outcome;
    const int first = game.values[0];
    const int second = game.values[1];
    out << "\nРаунд №" << round.number << " | " << modeName(game.mode) << '\n';

    if (game.mode == GameMode::Roulette777) {
        out << "Барабаны: " << first << ' ' << second << ' ' << game.values[2] << '\n';
        if (first == 7 && second == 7 && game.values[2] == 7) {
            out << "Джекпот!\n";
        }
    } else if (game.mode == GameMode::DiceDuel) {
        out << "Игрок: " << first << " | Дилер: " << second << '\n';
    } else {
        out << "Прогноз: "
            << (game.prediction == DicePrediction::BelowSeven ? "ниже" : "выше")
            << " семи | Кубики: " << first << " и " << second
            << " | Сумма: " << first + second << '\n';
    }

    if (game.payout > round.stake) {
        out << "Выигрыш";
    } else if (game.payout == round.stake) {
        out << "Возврат";
    } else {
        out << "Проигрыш";
    }
    out << " | Ставка: " << round.stake << " | Выплата: " << game.payout
        << " | Баланс: " << round.balanceAfter << '\n';
}

static void printCounters(const char* name, const Counters& c, std::ostream& out) {
    out << name << " | Раундов: " << c.played << " | Побед: " << c.wins
        << " | Возвратов: " << c.refunds << " | Поражений: " << c.losses << '\n';
}

void printSessionReport(const Session& session, Chips balance, std::ostream& out) {
    const SessionSummary stats = session.summary();
    out << "\n=== Итоги сессии ===\nБаланс: " << balance << " | Чистый итог: ";
    if (stats.netChips > 0) {
        out << '+';
    }
    out << stats.netChips << '\n';
    printCounters("Всего", stats.overall, out);
    for (int i = 0; i < kGameModeCount; ++i) {
        printCounters(modeName(static_cast<GameMode>(i)), stats.byMode[i], out);
    }

    if (session.historySize() == 0) {
        out << "Раундов пока нет\n";
        return;
    }
    // Смещение 0 соответствует последнему раунду.
    out << "История от новых к старым (до " << kHistoryCapacity << " раундов)\n";
    RoundResult round{};
    for (int i = 0; i < session.historySize(); ++i) {
        if (session.tryGetRecent(i, round)) {
            printRound(round, out);
        }
    }
}

// false означает конец ввода. Ноль оставляем отдельной командой пользователя.
static bool readChoice(std::istream& in, std::ostream& out, const char* prompt,
                       Chips maximum, Chips& choice) {
    while (readNumber(in, out, prompt, choice)) {
        if (choice >= 0 && choice <= maximum) {
            return true;
        }
        out << "Выберите пункт от 0 до " << maximum << ".\n";
    }
    return false;
}

static void printRules(GameMode mode, std::ostream& out) {
    out << '\n' << modeName(mode) << ". Выплата включает ставку.\n";
    if (mode == GameMode::Roulette777) {
        out << "7 7 7 — x" << k777JackpotMultiplier << ", другая тройка — x"
            << k777TripleMultiplier << ", пара — x" << k777PairMultiplier
            << ", все разные — проигрыш.\n";
    } else if (mode == GameMode::DiceDuel) {
        out << "Ваш кубик больше — x" << kDiceWinMultiplier
            << ", равен — возврат, меньше — проигрыш.\n";
    } else {
        out << "Угадали, выше сумма или ниже семи — x" << kDiceWinMultiplier
            << ", сумма 7 — возврат, ошиблись — проигрыш.\n";
    }
}

static void printWalletError(WalletStatus status, std::ostream& out) {
    switch (status) {
        case WalletStatus::StakeOutOfRange:
            out << "Ставка должна быть от " << kMinStake << " до " << kMaxStake << ".\n";
            break;
        case WalletStatus::InsufficientFunds:
            out << "Недостаточно фишек.\n";
            break;
        case WalletStatus::InvalidPayout:
            out << "Ошибка игры. Выплата не может быть отрицательной.\n";
            break;
        case WalletStatus::BalanceOverflow:
            out << "Выплата превысит допустимый баланс.\n";
            break;
        case WalletStatus::Ok:
            break;
    }
}

static bool readStake(std::istream& in, std::ostream& out, const Wallet& wallet, Chips& stake) {
    out << "Баланс: " << wallet.balance() << " | Ставки от " << kMinStake
        << " до " << kMaxStake << " в пределах баланса.\n";
    while (readNumber(in, out, "Ставка (0 — назад): ", stake)) {
        if (stake == 0) {
            return true;
        }
        const WalletStatus status = wallet.checkStake(stake);
        if (status == WalletStatus::Ok) {
            return true;
        }
        printWalletError(status, out);
    }
    return false;
}

int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng) {
    while (true) {
        printMenu(wallet.balance(), out);
        Chips choice = 0;
        if (!readChoice(in, out, "Ваш выбор: ", 4, choice) || choice == 0) {
            break;
        }
        if (choice == 3) {
            printSessionReport(session, wallet.balance(), out);
            continue;
        }
        if (choice == 4) {
            wallet.reset();
            session.reset();
            out << "Новая сессия началась.\n";
            continue;
        }
        if (!wallet.canPlay()) {
            continue;
        }

        GameMode mode = GameMode::Roulette777;
        DicePrediction prediction = DicePrediction::NotApplicable;
        if (choice == 2) {
            out << "1. Дуэль\n2. Выше или ниже семи\n0. Назад\n";
            if (!readChoice(in, out, "Режим: ", 2, choice)) {
                break;
            }
            if (choice == 0) {
                continue;
            }
            mode = (choice == 1) ? GameMode::DiceDuel : GameMode::DiceOverUnder;
        }

        printRules(mode, out);
        if (mode == GameMode::DiceOverUnder) {
            if (!readChoice(in, out, "1 — ниже, 2 — выше, 0 — назад: ", 2, choice)) {
                break;
            }
            if (choice == 0) {
                continue;
            }
            prediction = (choice == 1) ? DicePrediction::BelowSeven : DicePrediction::AboveSeven;
        }

        Chips stake = 0;
        if (!readStake(in, out, wallet, stake)) {
            break;
        }
        if (stake == 0) {
            continue;
        }

        // Игра определяет выплату. Баланс изменяет только кошелёк.
        const Chips before = wallet.balance();
        GameOutcome game{};
        if (mode == GameMode::Roulette777) {
            game = play777(stake, rng);
        } else if (mode == GameMode::DiceDuel) {
            game = playDiceDuel(stake, rng);
        } else {
            game = playDiceOverUnder(stake, prediction, rng);
        }

        const WalletStatus status = wallet.settleRound(stake, game.payout);
        if (status != WalletStatus::Ok) {
            printWalletError(status, out);
            continue;
        }
        // Номер выдаёт сессия, только когда расчёт прошёл успешно.
        const RoundResult round = session.record({0, stake, before, wallet.balance(), game});
        printRound(round, out);
    }

    // Сюда попадаем и по команде 0, и при конце ввода на любом шаге.
    printSessionReport(session, wallet.balance(), out);
    return 0;
}
