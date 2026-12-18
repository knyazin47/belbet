#include "console/console.h"          // Объявления runConsole и tryParseNumber, функции текстового вывода.
#include "console/arcade.h"           // Экраны автомата и анимация результата.
#include "console/terminal.h"         // Проверка режима ввода и чтение команды без Enter.
#include "dice/dice.h"                // Броски в дуэли и в игре на сумму кубиков.
#include "roulette777/roulette777.h"  // Розыгрыш трёх символов через play777.
#include "session/session.h"          // Запись раундов, просмотр и сброс истории.
#include "wallet/wallet.h"            // Проверка ставки, расчёт баланса и обработка ошибок.

#include <cctype>     // Проверка пробельных символов после числа через isspace.
#include <istream>    // Входной поток istream и проверка его состояния после чтения.
#include <ostream>    // Вывод меню и сообщений в выходной поток.
#include <stdexcept>  // Исключения stoll при неверной записи и переполнении.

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

static std::string numberError(ParseStatus status) {
    return status == ParseStatus::Overflow ? "Число слишком большое. Введите меньше цифр."
                                           : "Введите целое число.";
}

// false означает конец ввода. Ноль оставляем отдельной командой пользователя.
static bool readChoice(std::istream& in, std::ostream& out, const char* prompt,
                       Chips maximum, Chips& choice) {
    if (terminal::interactive()) {
        out << prompt;
        do {
            choice = terminal::readDigit();
        } while (choice > maximum);
        return choice >= 0;
    }
    std::string line;
    while (true) {
        out << prompt;
        if (!std::getline(in, line)) return false;
        const ParseStatus status = parseNumber(line, choice);
        if (status != ParseStatus::Ok) {
            out << numberError(status) << '\n';
        } else if (choice >= 0 && choice <= maximum) {
            return true;
        } else {
            out << "Выберите пункт от 0 до " << maximum << ".\n";
        }
    }
}

static std::string walletError(WalletStatus status) {
    switch (status) {
        case WalletStatus::StakeOutOfRange:
            return "Ставка должна быть от " + std::to_string(kMinStake)
                + " до " + std::to_string(kMaxStake) + ".";
        case WalletStatus::InsufficientFunds:
            return "Недостаточно фишек.";
        case WalletStatus::InvalidPayout:
            return "Ошибка игры. Выплата не может быть отрицательной.";
        case WalletStatus::BalanceOverflow:
            return "Выплата превысит допустимый баланс.";
        case WalletStatus::InvalidRoundState:
            return "Нарушен порядок расчёта раунда.";
        case WalletStatus::Ok:
            return "";
    }
    return "";
}

static bool readStake(std::istream& in, std::ostream& out, const Wallet& wallet,
                      GameMode mode, DicePrediction prediction, Chips& stake) {
    const Chips limit = wallet.balance() < kMaxStake ? wallet.balance() : kMaxStake;
    std::string error;
    while (true) {
        if (arcade::available()) {
            arcade::stake(mode, prediction, wallet.balance(), error);
        } else {
            if (!error.empty()) out << error << '\n';
            out << "\n    Баланс: " << wallet.balance() << "    Ставка от " << kMinStake
                << " до " << limit << " фишек.\n  Ставка (0 — назад) > ";
        }
        std::string line;
        if (!std::getline(in, line)) {
            return false;
        }
        const ParseStatus status = parseNumber(line, stake);
        if (status != ParseStatus::Ok) {
            error = numberError(status);
            continue;
        }
        const WalletStatus check = wallet.checkStake(stake);
        if (stake == 0 || check == WalletStatus::Ok) return true;
        error = walletError(check);
    }
}

static bool playTable(std::istream& in, std::ostream& out, Wallet& wallet,
                      Session& session, std::mt19937& rng, GameMode mode, std::string& message) {
    DicePrediction prediction = DicePrediction::NotApplicable;
    Chips stake = 0;
    Chips action = 2;
    while (wallet.canPlay()) {
        // При повторе сохраняем и сумму, и прогноз. Ноль на любом шаге отменяет выбор.
        if (action == 2) {
            const bool screen = arcade::available();
            if (!screen) printRules(mode, out);
            if (mode == GameMode::DiceOverUnder) {
                if (screen) arcade::stake(mode, DicePrediction::NotApplicable, wallet.balance(), "");
                Chips choice = 0;
                if (!readChoice(in, out, screen ? "" : "  [1] Ниже   [2] Выше   [0] Назад  > ", 2, choice)) {
                    return false;
                }
                if (choice == 0) return true;
                prediction = choice == 1 ? DicePrediction::BelowSeven : DicePrediction::AboveSeven;
            }
            if (!readStake(in, out, wallet, mode, prediction, stake)) return false;
            if (stake == 0) return true;
        }

        // И первая ставка, и повтор списываются до розыгрыша.
        const Chips before = wallet.balance();
        WalletStatus status = wallet.beginRound(stake);
        if (status != WalletStatus::Ok) {
            message = walletError(status);
            return true;
        }

        GameOutcome game{};
        if (mode == GameMode::Roulette777) {
            game = play777(stake, rng);
        } else if (mode == GameMode::DiceDuel) {
            game = playDiceDuel(stake, rng);
        } else {
            game = playDiceOverUnder(stake, prediction, rng);
        }

        const bool screen = arcade::available();
        if (screen) {
            arcade::animate(game, session.summary().overall.played + 1, stake, wallet.balance());
        }

        // До остановки на табло виден остаток. В историю идёт только завершённый раунд.
        status = wallet.finishRound(game.payout);
        if (status != WalletStatus::Ok) {
            message = walletError(status);
            return true;
        }
        const RoundResult round = session.record({0, stake, before, wallet.balance(), game});
        if (screen) {
            arcade::result(round);
        } else {
            printRound(round, out);
            if (!terminal::interactive()) return true;
            if (wallet.balance() >= stake) out << "  [1] Повторить";
            if (wallet.canPlay()) out << "  [2] Изменить";
            out << "  [0] В меню\n";
        }

        // После проигрыша фишек может хватать только на меньшую ставку.
        do {
            if (!readChoice(in, out, "", wallet.canPlay() ? 2 : 0, action)) return false;
        } while (action == 1 && wallet.checkStake(stake) != WalletStatus::Ok);
        if (action == 0) return true;
    }
    return true;
}

static bool showReports(std::istream& in, std::ostream& out, const Session& session, Chips balance) {
    if (arcade::available()) {
        arcade::reports(session, balance);
        Chips choice = 0;
        if (!readChoice(in, out, "", 2, choice)) return false;
        if (choice == 0) return true;

        int page = 0;
        while (arcade::available()) {
            if (choice == 2) {
                arcade::statistics(session, balance, false);
                return readChoice(in, out, "", 0, choice);
            }
            arcade::history(session, balance, page);
            const int key = terminal::readDigit();
            if (key <= 0) return key == 0;
            if (key == 1 && (page + 1) * arcade::pageSize < session.historySize()) ++page;
            if (key == 2 && page > 0) --page;
        }
    }
    printSessionReport(session, balance, out);
    return true;
}

int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng) {
    bool first = true;
    std::string message;
    while (true) {
        const bool screen = arcade::available();
        if (screen) {
            arcade::menu(wallet.balance(), first, message);
        } else {
            if (!message.empty()) out << message << '\n';
            printMenu(wallet.balance(), out);
        }
        first = false;
        message.clear();
        Chips choice = 0;
        if (!readChoice(in, out, screen ? "" : "  Ваш выбор > ", 5, choice) || choice == 0) {
            break;
        }
        if (choice == 3) {
            if (!showReports(in, out, session, wallet.balance())) break;
            continue;
        }
        if (choice == 4) {
            wallet.reset();
            session.reset();
            message = "Новая сессия началась.";
            continue;
        }
        if (choice == 5) {
            if (arcade::available()) {
                arcade::rules(wallet.balance());
                if (!readChoice(in, out, "", 0, choice)) break;
            } else {
                out << "\n  Ставки от " << kMinStake << " до " << kMaxStake
                    << " фишек в пределах баланса.\n  Выплата включает ставку. Возврат сохраняет баланс.\n";
                printRules(GameMode::Roulette777, out);
                printRules(GameMode::DiceDuel, out);
                printRules(GameMode::DiceOverUnder, out);
            }
            continue;
        }
        if (!wallet.canPlay()) {
            message = "Недостаточно фишек. Доступны пункты 3, 4, 5 и 0.";
            continue;
        }

        GameMode mode = GameMode::Roulette777;
        if (choice == 2) {
            const bool diceScreen = arcade::available();
            if (diceScreen) {
                arcade::chooseDice(wallet.balance());
            } else {
                out << "\n  [1] Дуэль    [2] Выше или ниже семи    [0] Назад\n";
            }
            if (!readChoice(in, out, diceScreen ? "" : "  Режим > ", 2, choice)) break;
            if (choice == 0) continue;
            mode = (choice == 1) ? GameMode::DiceDuel : GameMode::DiceOverUnder;
        }
        if (!playTable(in, out, wallet, session, rng, mode, message)) break;
    }

    if (arcade::available()) {
        arcade::statistics(session, wallet.balance(), true);
    } else {
        printSessionReport(session, wallet.balance(), out);
        out << "\n  Спасибо за игру! До встречи в Belbet.\n";
    }
    return 0;
}
