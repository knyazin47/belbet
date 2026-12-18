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
    const Chips limit = wallet.balance() < kMaxStake ? wallet.balance() : kMaxStake;
    out << "\n    Баланс: " << wallet.balance() << "    Ставка от " << kMinStake
        << " до " << limit << " фишек.\n";
    while (readNumber(in, out, "  Ставка (0 — назад) > ", stake)) {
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

// Ноль отменяет выбор, а конец ввода завершает всю программу.
static bool playRound(std::istream& in, std::ostream& out, Wallet& wallet,
                      Session& session, std::mt19937& rng, GameMode mode) {
    printRules(mode, out);
    DicePrediction prediction = DicePrediction::NotApplicable;
    if (mode == GameMode::DiceOverUnder) {
        Chips choice = 0;
        if (!readChoice(in, out, "  [1] Ниже   [2] Выше   [0] Назад  > ", 2, choice)) {
            return false;
        }
        if (choice == 0) {
            return true;
        }
        prediction = (choice == 1) ? DicePrediction::BelowSeven : DicePrediction::AboveSeven;
    }

    Chips stake = 0;
    if (!readStake(in, out, wallet, stake)) {
        return false;
    }
    if (stake == 0) {
        return true;
    }

    // До проверки ставки генератор не используется. Отмена не меняет следующий бросок.
    const Chips before = wallet.balance();
    GameOutcome game{};
    if (mode == GameMode::Roulette777) {
        game = play777(stake, rng);
    } else if (mode == GameMode::DiceDuel) {
        game = playDiceDuel(stake, rng);
    } else {
        game = playDiceOverUnder(stake, prediction, rng);
    }

    // Обе игры передают выплату кошельку. В историю попадает только успешный расчёт.
    const WalletStatus status = wallet.settleRound(stake, game.payout);
    if (status != WalletStatus::Ok) {
        printWalletError(status, out);
        return true;
    }
    const RoundResult round = session.record({0, stake, before, wallet.balance(), game});
    printRound(round, out);
    return true;
}

int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng) {
    printWelcome(out);
    while (true) {
        printMenu(wallet.balance(), out);
        Chips choice = 0;
        if (!readNumber(in, out, "  Ваш выбор > ", choice) || choice == 0) {
            break;
        }
        if (choice < 0 || choice > 5) {
            if (wallet.canPlay()) {
                out << "  Выберите пункт от 0 до 5.\n";
            } else {
                out << "  Доступны пункты 3, 4, 5 и 0.\n";
            }
            continue;
        }
        startScreen(out);
        if (choice == 3) {
            printSessionReport(session, wallet.balance(), out);
            continue;
        }
        if (choice == 4) {
            wallet.reset();
            session.reset();
            out << "\n  Новая сессия началась.\n";
            continue;
        }
        if (choice == 5) {
            out << "\n  Ставки от " << kMinStake << " до " << kMaxStake
                << " фишек в пределах баланса.\n  Выплата включает ставку. Возврат сохраняет баланс.\n";
            printRules(GameMode::Roulette777, out);
            printRules(GameMode::DiceDuel, out);
            printRules(GameMode::DiceOverUnder, out);
            continue;
        }
        if (!wallet.canPlay()) {
            out << "  Недостаточно фишек. Доступны пункты 3, 4, 5 и 0.\n";
            continue;
        }

        GameMode mode = GameMode::Roulette777;
        if (choice == 2) {
            out << "\n  [1] Дуэль    [2] Выше или ниже семи    [0] Назад\n";
            if (!readChoice(in, out, "  Режим > ", 2, choice)) {
                break;
            }
            if (choice == 0) {
                continue;
            }
            mode = (choice == 1) ? GameMode::DiceDuel : GameMode::DiceOverUnder;
        }
        if (!playRound(in, out, wallet, session, rng, mode)) {
            break;
        }
    }

    // Выход через меню и конец ввода ведут к одному и тому же итогу.
    printSessionReport(session, wallet.balance(), out);
    out << "\n  Спасибо за игру! До встречи в Belbet.\n";
    return 0;
}
