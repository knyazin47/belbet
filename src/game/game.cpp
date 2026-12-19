#include "game/game.h"                // Экраны выбора игры, ставки и результата.
#include "game/animation.h"           // Рисунки семёрок, движение барабанов и бросок костей.
#include "cabinet/cabinet.h"          // Поле автомата, кнопки и подсветка.
#include "input/input.h"              // Очистка нажатий во время анимации.
#include "dice/dice.h"                // Множитель выплаты в правилах костей.
#include "roulette777/roulette777.h"  // Символы, множители выплат и проверка джекпота.
#include "wallet/wallet.h"            // Ограничения ставки.

#include <iostream>  // Цвет фона и курсор ввода ставки.
#include <string>    // Подписи и значения на табло.

namespace game {

using namespace cabinet;
using std::string;
using std::to_string;

static string gameName(GameMode mode, DicePrediction prediction) {
    if (mode == GameMode::Roulette777) return "РУЛЕТКА 777";
    if (mode == GameMode::DiceDuel) return "ДУЭЛЬ";
    if (prediction == DicePrediction::BelowSeven) return "НИЖЕ 7";
    if (prediction == DicePrediction::AboveSeven) return "ВЫШЕ 7";
    return "ПРОГНОЗ";
}

static void meter(int column, const char* color, const string& label, Chips number) {
    const string value = to_string(number);
    put(0, column, color, "\033[7m " + label + " \033[27m");
    const int padding = 12 - cells(label) - cells(value);
    std::cout << panel << white << string(padding > 0 ? padding : 1, ' ')
              << value << ' ' << glass;
}

static void scoreboard(const string& title, RoundNumber number, Chips stake) {
    meter(0, cyan, "РАУНД", number);
    center(0, white, title);
    meter(34, gold, "СТАВКА", stake);
}

// В каждой строке слева условие, справа выплата вместе со ставкой.
static void rule(int row, const string& condition, const char* color, const string& payout) {
    put(row, 3, white, condition);
    put(row, 28, muted, "→");
    put(row, 32, color, payout);
}

static void payouts(GameMode mode, int row) {
    if (mode == GameMode::Roulette777) {
        rule(row,     "Три семёрки", violet, "Ставка ×" + to_string(k777JackpotMultiplier));
        rule(row + 1, "Другая тройка", mint, "Ставка ×" + to_string(k777TripleMultiplier));
        rule(row + 2, "Две одинаковые цифры", gold, "Возврат");
        rule(row + 3, "Все цифры разные", red, "Проигрыш");
    } else if (mode == GameMode::DiceDuel) {
        rule(row,     "У вас больше очков", mint, "Ставка ×" + to_string(kDiceWinMultiplier));
        rule(row + 1, "Ничья", gold, "Возврат");
        rule(row + 2, "У дилера больше очков", red, "Проигрыш");
    } else {
        rule(row,     "Прогноз верный", mint, "Ставка ×" + to_string(kDiceWinMultiplier));
        rule(row + 1, "Сумма равна 7", gold, "Возврат");
        rule(row + 2, "Прогноз неверный", red, "Проигрыш");
    }
}

void menu(Chips balance, bool first, const string& message) {
    clear(balance);
    center(1, white, "Добро пожаловать в Belbet");
    for (int i = 0; i < 3; ++i) {
        const char* color = i == 1 ? gold : red;
        for (int row = 0; row < 7; ++row) {
            put(3 + row, 8 + 12 * i, color, animation::digit(7, row));
        }
        if (first) waitFrame(115);
    }
    put(6, 3, gold, "+");
    put(6, 45, gold, "+");
    if (balance >= kMinStake) {
        button(0, "1", "Рулетка 777", 14);
        button(18, "2", "Кости", 14);
        button(35, "3", "Итоги", 14);
        button(0, "4", "Новая сессия", 16);
        button(18, "5", "Правила", 16);
        button(35, "0", "Выход", 16);
    } else {
        button(5, "3", "Итоги", 14);
        button(26, "4", "Новая сессия", 14);
        button(5, "5", "Правила", 16);
        button(26, "0", "Выход", 16);
    }
    if (balance < kMinStake) {
        center(12, red, "Мало фишек. Начните новую сессию");
    } else if (!message.empty()) {
        center(12, white, message);
    }
}

static void ruleTitle(int row, const string& title) {
    put(row, 0, panel, string(width, ' '));
    center(row, cyan, title);
    std::cout << glass;
}

void rules(Chips balance) {
    clear(balance);
    ruleTitle(0, "РУЛЕТКА 777");
    payouts(GameMode::Roulette777, 1);
    ruleTitle(5, "КОСТИ   /   ДУЭЛЬ");
    payouts(GameMode::DiceDuel, 6);
    ruleTitle(9, "КОСТИ   /   ВЫШЕ ИЛИ НИЖЕ 7");
    payouts(GameMode::DiceOverUnder, 10);
    std::cout << panel;
    center(14, white, "Ставка " + to_string(kMinStake) + "–" + to_string(kMaxStake)
        + ". Выплата включает ставку.");
    menuButton(16);
}

void chooseDice(Chips balance) {
    clear(balance);
    scoreboard("КОСТИ", 0, 0);
    animation::drawTable(GameMode::DiceDuel);
    center(11, white, "Дуэль   /   Чей кубик больше?");
    center(12, white, "Прогноз   /   Сумма выше или ниже семи?");
    choices("Дуэль", "Прогноз");
}

static void table(GameMode mode, DicePrediction prediction, RoundNumber number, Chips stake) {
    scoreboard(gameName(mode, prediction), number, stake);
    animation::drawTable(mode);
}

void stake(GameMode mode, DicePrediction prediction, Chips balance, const string& error) {
    clear(balance);
    table(mode, prediction, 0, 0);
    payouts(mode, 10);
    if (mode == GameMode::DiceOverUnder && prediction == DicePrediction::NotApplicable) {
        choices("Ниже 7", "Выше 7");
        return;
    }
    const Chips limit = balance < kMaxStake ? balance : kMaxStake;
    button(0, "Enter", "Играть", 16);
    button(35, "0+Enter", "Меню", 16);
    std::cout << panel;
    if (!error.empty()) center(15, red, error);
    put(14, 4, gold, "Ставка  " + to_string(kMinStake) + "–" + to_string(limit) + "    > ");
    std::cout << "\033[?25h" << white << std::flush;
}

void animate(const GameOutcome& game, RoundNumber number, Chips stake, Chips balance) {
    clear(balance);
    table(game.mode, game.prediction, number, stake);
    animation::play(game);
    input::discardKeys();
}

static void resultBlock(const char* color, const string& label, Chips amount) {
    const string value = signedChips(amount);
    const int size = cells(label) + cells(value) + 6;
    put(11, (width - size) / 2, color, "\033[7m " + label + " \033[27m");
    std::cout << panel << " │ " << value << ' ' << glass;
}

void result(const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    showBalance(round.balanceAfter);
    // Игрок видит зачисление после остановки. Чистый итог остаётся в истории.
    if (isJackpot(game)) {
        resultBlock(violet, "ДЖЕКПОТ", game.payout);
        animation::celebrateJackpot();
        input::discardKeys();
    } else if (game.payout > round.stake) {
        resultBlock(mint, "ВЫИГРЫШ", game.payout);
    } else if (game.payout == round.stake) {
        resultBlock(gold, "ВОЗВРАТ", game.payout);
    } else {
        resultBlock(red, "ПРОИГРЫШ", game.payout - round.stake);
    }

    const bool repeat = round.balanceAfter >= round.stake;
    const bool canPlay = round.balanceAfter >= kMinStake;
    if (!repeat) {
        std::cout << panel;
        center(14, white, canPlay ? "Выберите меньшую ставку" : "Начните новую сессию в меню");
    }
    const string edit = game.mode == GameMode::DiceOverUnder ? "Изменить" : "Новая ставка";
    choices(repeat ? "Повторить" : "", canPlay ? edit : "");
}

}  // namespace game
