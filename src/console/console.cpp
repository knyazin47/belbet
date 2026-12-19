#include "console/console.h"          // Точка входа в главное меню.
#include "dice/dice.h"                // Дуэль и прогноз суммы кубиков.
#include "game/game.h"                // Игровые экраны и анимация.
#include "input/input.h"              // Чтение команд и ставки.
#include "reports/reports.h"          // История и статистика.
#include "roulette777/roulette777.h"  // Розыгрыш трёх символов.
#include "session/session.h"          // Запись результатов и сброс сессии.
#include "wallet/wallet.h"            // Проверка ставки и расчёт баланса.

#include <random>  // Один генератор случайных чисел для обеих игр.
#include <string>  // Сообщения игроку.

static std::string walletError(WalletStatus status) {
    switch (status) {
        case WalletStatus::StakeOutOfRange:
            return "Ставка должна быть от " + std::to_string(kMinStake)
                + " до " + std::to_string(kMaxStake) + ".";
        case WalletStatus::InsufficientFunds:
            return "Недостаточно фишек.";
        case WalletStatus::InvalidPayout:
            return "Ошибка выплаты. Ставка возвращена.";
        case WalletStatus::BalanceOverflow:
            return "Слишком большая выплата. Ставка возвращена.";
        case WalletStatus::InvalidRoundState:
            return "Нарушен порядок расчёта раунда.";
        case WalletStatus::Ok:
            return "";
    }
    return "Ошибка кошелька.";
}

// Ноль возвращает в меню, отрицательный код завершает программу.
static int readPrediction(Chips balance, DicePrediction& prediction) {
    game::stake(GameMode::DiceOverUnder, DicePrediction::NotApplicable, balance, "");
    const int key = input::choice(2);
    if (key == 1) prediction = DicePrediction::BelowSeven;
    if (key == 2) prediction = DicePrediction::AboveSeven;
    return key;
}

static Chips readStake(const Wallet& wallet, GameMode mode, DicePrediction prediction) {
    std::string error;
    while (true) {
        game::stake(mode, prediction, wallet.balance(), error);
        Chips stake = 0;
        if (!input::readAmount(stake, error)) return -1;
        if (!error.empty()) continue;
        if (stake == 0) return 0;
        error = walletError(wallet.checkStake(stake));
        if (error.empty()) return stake;
    }
}

static GameOutcome draw(GameMode mode, Chips stake, DicePrediction prediction, std::mt19937& rng) {
    if (mode == GameMode::Roulette777) return play777(stake, rng);
    if (mode == GameMode::DiceDuel) return playDiceDuel(stake, rng);
    return playDiceOverUnder(stake, prediction, rng);
}

static WalletStatus playRound(Wallet& wallet, Session& session, std::mt19937& rng,
                              GameMode mode, Chips stake, DicePrediction prediction) {
    const Chips before = wallet.balance();
    WalletStatus status = wallet.beginRound(stake);
    if (status != WalletStatus::Ok) return status;

    // Исход выбирается один раз. Во время анимации уже виден остаток после ставки.
    const GameOutcome outcome = draw(mode, stake, prediction, rng);
    game::animate(outcome, session.nextRoundNumber(), stake, wallet.balance());

    status = wallet.finishRound(outcome.payout);
    if (status != WalletStatus::Ok) return status;

    const RoundResult round = session.record({0, stake, before, wallet.balance(), outcome});
    game::result(round);
    return WalletStatus::Ok;
}

static int nextAction(const Wallet& wallet, Chips stake) {
    int key;
    do {
        key = input::choice(wallet.canPlay() ? 2 : 0);
    } while (key == 1 && wallet.balance() < stake);
    return key;
}

static bool playTable(Wallet& wallet, Session& session, std::mt19937& rng,
                      GameMode mode, std::string& message) {
    DicePrediction prediction = DicePrediction::NotApplicable;
    Chips stake = 0;
    bool repeat = false;
    while (true) {
        if (!repeat) {
            if (mode == GameMode::DiceOverUnder) {
                const int key = readPrediction(wallet.balance(), prediction);
                if (key <= 0) return key == 0;
            }
            stake = readStake(wallet, mode, prediction);
            if (stake <= 0) return stake == 0;
        }

        const WalletStatus status = playRound(wallet, session, rng, mode, stake, prediction);
        if (status != WalletStatus::Ok) {
            message = walletError(status);
            return true;
        }

        const int action = nextAction(wallet, stake);
        if (action <= 0) return action == 0;
        repeat = action == 1;  // Повтор сохраняет и ставку, и прогноз.
    }
}

void runConsole() {
    Wallet wallet;
    Session session;
    std::random_device seed;
    std::mt19937 rng(seed());
    std::string message;
    bool first = true;
    bool waitForExit = false;
    while (true) {
        game::menu(wallet.balance(), first, message);
        first = false;
        message.clear();
        const int key = input::choice(5);
        if (key <= 0) {
            // При конце ввода ждать ещё одну клавишу нельзя.
            waitForExit = key == 0;
            break;
        }

        if (key == 3) {
            if (!reports::browse(session, wallet.balance())) break;
        } else if (key == 4) {
            wallet.reset();
            session.reset();
            message = "Новая сессия началась.";
        } else if (key == 5) {
            game::rules(wallet.balance());
            if (input::choice(0) < 0) break;
        } else if (wallet.canPlay()) {
            GameMode mode = GameMode::Roulette777;
            if (key == 2) {
                game::chooseDice(wallet.balance());
                const int choice = input::choice(2);
                if (choice < 0) break;
                if (choice == 0) continue;
                mode = choice == 1 ? GameMode::DiceDuel : GameMode::DiceOverUnder;
            }
            if (!playTable(wallet, session, rng, mode, message)) break;
        }
    }
    reports::finalScreen(session, wallet.balance(), waitForExit);
}
