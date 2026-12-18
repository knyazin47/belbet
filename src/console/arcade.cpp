#include "console/arcade.h"
#include "console/terminal.h"
#include "dice/dice.h"
#include "roulette777/roulette777.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <chrono>
#include <iostream>
#include <thread>

namespace arcade {

using std::string;
using std::to_string;

static constexpr int width = 58;
static constexpr int height = 22;
static int left = 0;
static int top = 0;

// Цвета экрана, лампочек и кнопок. Все координаты считаем от корпуса автомата.
static const char* blue = "\033[38;2;61;124;239m";
static const char* cyan = "\033[38;2;91;223;255m";
static const char* white = "\033[38;2;255;246;221m";
static const char* gold = "\033[38;2;255;201;72m";
static const char* red = "\033[38;2;255;102;98m";
static const char* mint = "\033[38;2;94;249;177m";
static const char* muted = "\033[38;2;146;165;200m";
static const char* dark = "\033[48;2;9;14;30m";

bool available() {
    return terminal::fitScreen(width, height, left, top);
}

static void put(int row, int column, const char* color, const string& text) {
    std::cout << "\033[" << top + row + 1 << ';' << left + column + 1 << 'H'
              << color << text;
}

// Кириллица и элементы рамки занимают по одной клетке, но несколько байтов UTF-8.
static int cells(const string& text) {
    int count = 0;
    for (unsigned char byte : text) {
        if ((byte & 0xC0) != 0x80) {
            ++count;
        }
    }
    return count;
}

static void center(int row, const char* color, const string& text) {
    put(row, (width - cells(text)) / 2, color, text);
}

static void waitFrame(int ms) {
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

static void cabinet(const string& title) {
    std::cout << "\033[0m\033[?25l\033[2J" << dark;
    for (int row = 1; row < height - 1; ++row) {
        put(row, 0, blue, "█▌" + string(width - 4, ' ') + "▐█");
    }
    center(0, blue,  "▄████████████████████████████████████████████████████████▄");
    center(21, blue, "▀████████████████████████████████████████████████████████▀");
    center(2, cyan,  "╞══════════════════════════════════════════════════════╡");
    center(18, blue, "╞══════════════════════════════════════════════════════╡");
    put(1, 2, "\033[48;2;48;28;45m", string(width - 4, ' '));
    put(1, 4, red, "▰▰▰");
    put(1, 8, gold, "★ ★");
    put(1, 47, gold, "★ ★");
    put(1, 51, red, "▰▰▰");
    center(1, white, title);
    std::cout << dark;
}

static void button(int row, int column, int key, const string& label) {
    const char* color = key == 0 ? red : (key % 2 == 1 ? gold : cyan);
    put(row, column, color, "\033[7m  " + to_string(key) + "  \033[27m");
    put(row, column + 6, white, label);
}

static void back() {
    button(19, 22, 0, "В меню");
}

void menu(Chips balance, bool first, const string& message) {
    cabinet("B E L B E T     /     А Р К А Д А");
    const char* logo[] = {
        "████   █████  █      ████   █████  █████",
        "█   █  █      █      █   █  █        █  ",
        "████   ████   █      ████   ████     █  ",
        "█   █  █      █      █   █  █        █  ",
        "████   █████  █████  ████   █████    █  "
    };
    for (int row = 0; row < 5; ++row) {
        center(4 + row, row < 3 ? gold : red, logo[row]);
        if (first) {
            waitFrame(55);
        }
    }
    for (int i = 0; i < 3; ++i) {
        put(10, 19 + 7 * i, i == 1 ? gold : red, "[ 7 ]");
        if (first) {
            waitFrame(115);
        }
    }
    center(11, white, "Добро пожаловать в Belbet");
    center(13, mint, "◆   БАЛАНС   " + to_string(balance) + "   ◆");
    if (balance >= kMinStake) {
        button(15, 7, 1, "Рулетка 777");
        button(15, 33, 2, "Кости");
    } else {
        center(15, red, "Мало фишек. Начните новую сессию");
    }
    button(17, 7, 3, "История и итог");
    button(17, 33, 4, "Новая сессия");
    button(19, 7, 5, "Правила");
    button(19, 33, 0, "Выход");
    center(20, muted, message.empty() ? "Нажмите цифру для выбора" : message);
}

static void payouts(GameMode mode, int row) {
    if (mode == GameMode::Roulette777) {
        center(row, gold, "777   ×" + to_string(k777JackpotMultiplier)
            + "     Тройка   ×" + to_string(k777TripleMultiplier)
            + "     Пара   ×" + to_string(k777PairMultiplier));
        center(row + 1, white, "Три разных символа — проигрыш");
    } else if (mode == GameMode::DiceDuel) {
        center(row, gold, "Ваш кубик больше   ×" + to_string(kDiceWinMultiplier)
            + "     Ничья   возврат");
        center(row + 1, white, "Кубик дилера больше — проигрыш");
    } else {
        center(row, gold, "Верный прогноз   ×" + to_string(kDiceWinMultiplier)
            + "     Сумма 7   возврат");
        center(row + 1, white, "Ошибка в прогнозе — проигрыш");
    }
}

void rules() {
    cabinet("B E L B E T    /    ПРАВИЛА");
    center(4, cyan, "───  РУЛЕТКА 777  ───");
    payouts(GameMode::Roulette777, 5);
    center(8, cyan, "───  КОСТИ  /  ДУЭЛЬ  ───");
    payouts(GameMode::DiceDuel, 9);
    center(12, cyan, "───  СУММА ВЫШЕ ИЛИ НИЖЕ 7  ───");
    payouts(GameMode::DiceOverUnder, 13);
    center(16, mint, "Ставка от " + to_string(kMinStake) + " до " + to_string(kMaxStake)
        + " в пределах баланса");
    center(17, muted, "Выплата включает ставку. Возврат сохраняет баланс.");
    back();
}

// Цифра занимает семь строк. Восьмая строка разделяет цифры на ленте.
static const char* digit(int value, int row) {
    static const char* one[] = {
        "   ██    ", "  ███    ", " ████    ", "   ██    ",
        "   ██    ", "   ██    ", " ███████ "
    };
    static const char* two[] = {
        " ▄█████▄ ", "██     ██", "       ██", "   ▄███▀ ",
        " ▄██▀    ", "██       ", "█████████"
    };
    static const char* three[] = {
        "███████▄ ", "       ██", "       ██", "  █████▀ ",
        "       ██", "       ██", "███████▀ "
    };
    static const char* seven[] = {
        "█████████", "██     ██", "      ██ ", "     ██  ",
        "    ██   ", "   ██    ", "  ██     "
    };
    if (row == 7) return "         ";
    if (value == 1) return one[row];
    if (value == 2) return two[row];
    if (value == 3) return three[row];
    return seven[row];
}

static void window(int x, const char* color) {
    put(4, x, color, "╔═════════════╗");
    for (int row = 5; row <= 11; ++row) {
        put(row, x, color, row == 8 ? "▶" : "║");
        put(row, x + 14, color, row == 8 ? "◀" : "║");
    }
    put(12, x, color, "╚═════════════╝");
}

static void reel(int x, int position, const char* color) {
    for (int row = 0; row < 7; ++row) {
        const int line = position + row;
        const int index = (k777SymbolCount - 1 + line / 8) % k777SymbolCount;
        put(row + 5, x + 3, color, digit(k777Symbols[index], line % 8));
    }
}

static void spin(const GameOutcome& game) {
    // При паре на первых барабанах третий крутится дольше. Результат уже рассчитан.
    const int stop[] = {28, 48, game.values[0] == game.values[1] ? 96 : 68};
    int distance[3] = {};
    for (int i = 0; i < 3; ++i) {
        int symbol = 0;
        while (symbol < k777SymbolCount && k777Symbols[symbol] != game.values[i]) {
            ++symbol;
        }
        // Полные обороты и остаток пути от стартовой семёрки до нужной цифры.
        distance[i] = 8 * ((2 + i) * k777SymbolCount + (symbol + 1) % k777SymbolCount);
        put(13, 9 + 17 * i, muted, "· · ·");
    }
    for (int frame = 0; frame <= stop[2]; ++frame) {
        for (int i = 0; i < 3; ++i) {
            if (frame > stop[i]) continue;
            const int x = 4 + 17 * i;
            const int remaining = stop[i] - frame;
            // Квадрат оставшегося времени даёт плавное торможение перед остановкой.
            const int position = distance[i] * (stop[i] * stop[i] - remaining * remaining)
                               / (stop[i] * stop[i]);
            if (remaining == 0) {
                window(x, gold);
                put(13, x + 5, gold, "СТОП ");
            }
            reel(x, position, remaining == 0 ? gold : white);
        }
        if (frame == stop[1] && game.values[0] == game.values[1]) {
            center(15, gold, "ПАРА    ◆    ТРЕТИЙ БАРАБАН");
        }
        waitFrame(45);
    }
}

static void die(int x, int value, const char* color) {
    const char* upper[] = {"", "         ", "██       ", "██       ", "██     ██", "██     ██", "██     ██"};
    const char* middle[] = {"", "   ██    ", "         ", "   ██    ", "         ", "   ██    ", "██     ██"};
    const char* lower[] = {"", "         ", "       ██", "       ██", "       ██", "       ██", "██     ██"};
    put(6, x + 3, color, upper[value]);
    put(8, x + 3, color, middle[value]);
    put(10, x + 3, color, lower[value]);
}

static void dice(GameMode mode, DicePrediction prediction) {
    window(10, cyan);
    window(33, cyan);
    die(10, 5, white);
    die(33, 3, white);
    if (mode == GameMode::DiceDuel) {
        put(13, 15, cyan, "ИГРОК");
        put(13, 38, cyan, "ДИЛЕР");
    } else if (prediction != DicePrediction::NotApplicable) {
        center(13, cyan, prediction == DicePrediction::BelowSeven ? "Прогноз  < 7" : "Прогноз  > 7");
    } else {
        center(13, cyan, "Какой будет сумма двух кубиков?");
    }
}

static void roll(const GameOutcome& game) {
    for (int frame = 0; frame < 16; ++frame) {
        die(10, frame < 10 ? frame % 6 + 1 : game.values[0], frame < 10 ? white : gold);
        die(33, (frame * 5 + 2) % 6 + 1, white);
        waitFrame(50 + frame * 4);
    }
    die(33, game.values[1], gold);
    if (game.mode == GameMode::DiceOverUnder) {
        center(14, mint, "Сумма   " + to_string(game.values[0] + game.values[1]));
    }
}

void chooseDice(Chips balance) {
    cabinet("B E L B E T    /    КОСТИ");
    center(3, mint, "Баланс   " + to_string(balance));
    dice(GameMode::DiceDuel, DicePrediction::NotApplicable);
    center(15, white, "Дуэль   /   Чей кубик больше?");
    center(16, white, "Прогноз   /   Сумма выше или ниже семи?");
    button(19, 5, 1, "Дуэль");
    button(19, 22, 2, "Прогноз");
    button(19, 41, 0, "В меню");
}

static void table(GameMode mode, DicePrediction prediction) {
    if (mode == GameMode::Roulette777) {
        cabinet("B E L B E T    /    РУЛЕТКА 777");
        for (int x = 4; x <= 38; x += 17) {
            window(x, cyan);
            reel(x, 0, white);
        }
    } else {
        cabinet(mode == GameMode::DiceDuel ? "B E L B E T    /    ДУЭЛЬ"
                                          : "B E L B E T    /    ПРОГНОЗ");
        dice(mode, prediction);
    }
}

void stake(GameMode mode, DicePrediction prediction, Chips balance, const string& error) {
    table(mode, prediction);
    center(3, mint, "Баланс   " + to_string(balance));
    payouts(mode, 15);
    if (mode == GameMode::DiceOverUnder && prediction == DicePrediction::NotApplicable) {
        button(19, 5, 1, "Ниже 7");
        button(19, 22, 2, "Выше 7");
        button(19, 41, 0, "В меню");
        return;
    }
    const Chips limit = balance < kMaxStake ? balance : kMaxStake;
    center(17, red, error);
    center(20, muted, "Enter — поставить      0 + Enter — в меню");
    put(19, 10, gold, "Ставка  " + to_string(kMinStake) + "–" + to_string(limit) + "    > ");
    std::cout << "\033[?25h" << white << std::flush;
}

static string signedChips(Chips chips) {
    return (chips > 0 ? "+" : "") + to_string(chips);
}

void play(const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    terminal::beginAnimation();
    table(game.mode, game.prediction);
    center(3, white, "Раунд " + to_string(round.number) + "      Ставка " + to_string(round.stake));
    waitFrame(180);
    if (game.mode == GameMode::Roulette777) {
        spin(game);
        center(15, white, string(40, ' '));
    } else {
        roll(game);
    }
    terminal::endAnimation();

    const Chips change = game.payout - round.stake;
    if (change > 0) {
        const bool jackpot = game.mode == GameMode::Roulette777
            && game.payout == k777JackpotMultiplier * round.stake;
        center(15, mint, (jackpot ? "★  ДЖЕКПОТ!  ★   " : "ВЫИГРЫШ   ") + signedChips(change));
    } else if (change == 0) {
        center(15, gold, "ВОЗВРАТ СТАВКИ");
    } else {
        center(15, red, "ПРОИГРЫШ   " + signedChips(change));
    }
    center(16, white, "Выплата   " + to_string(game.payout) + "      Баланс   " + to_string(round.balanceAfter));
    if (round.balanceAfter >= round.stake) {
        button(19, 4, 1, "Повторить");
    } else {
        center(17, red, "Для повтора не хватает фишек");
    }
    if (round.balanceAfter >= kMinStake) {
        button(19, 21, 2, game.mode == GameMode::DiceOverUnder ? "Изменить" : "Новая ставка");
    }
    button(19, 41, 0, "В меню");
    if (round.balanceAfter < kMinStake) {
        center(20, muted, "Начните новую сессию в меню");
    } else if (round.balanceAfter >= round.stake) {
        center(20, muted, game.mode == GameMode::DiceOverUnder
            ? "Повтор сохраняет ставку и прогноз" : "Повтор сохраняет ставку");
    }
}

static void counters(int row, const string& label, const Counters& count) {
    put(row, 5, white, label);
    put(row, 17, white, to_string(count.played));
    put(row, 26, mint, to_string(count.wins));
    put(row, 35, gold, to_string(count.refunds));
    put(row, 46, red, to_string(count.losses));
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
    put(row, 5, muted, to_string(round.number));
    put(row, 11, white, name);
    put(row, 20, cyan, values);
    put(row, 28, white, to_string(round.stake));
    put(row, 36, change < 0 ? red : change > 0 ? mint : gold, signedChips(change));
    put(row, 45, white, to_string(round.balanceAfter));
}

void history(const Session& session, Chips balance, int page, bool final) {
    cabinet(final ? "B E L B E T    /    ИТОГИ СЕССИИ" : "B E L B E T    /    ИСТОРИЯ");
    const SessionSummary stats = session.summary();
    center(3, gold, "Баланс   " + to_string(balance) + "      Итог   " + signedChips(stats.netChips));
    put(5, 5, cyan, "Игра        Раунды   Победы   Возвраты   Потери");
    counters(6, "777", stats.byMode[static_cast<int>(GameMode::Roulette777)]);
    counters(7, "Дуэль", stats.byMode[static_cast<int>(GameMode::DiceDuel)]);
    counters(8, "Прогноз", stats.byMode[static_cast<int>(GameMode::DiceOverUnder)]);
    counters(9, "Всего", stats.overall);
    const int pages = (session.historySize() + pageSize - 1) / pageSize;
    if (pages == 0) {
        center(13, muted, "Раундов пока нет");
    } else {
        put(11, 5, cyan, "№     Игра     Исход   Ставка  Итог     Баланс");
        RoundResult round{};
        for (int i = 0; i < pageSize && session.tryGetRecent(page * pageSize + i, round); ++i) {
            historyRow(12 + i, round);
        }
    }
    if (final) {
        center(19, gold, "★   Спасибо за игру! До встречи в Belbet.   ★");
        put(height, 0, "\033[0m\033[?25h", "");
    } else {
        if (page + 1 < pages) button(19, 5, 1, "Старше");
        if (page > 0) button(19, 22, 2, "Новее");
        if (pages > 1) center(20, muted, to_string(page + 1) + " / " + to_string(pages));
        button(19, 41, 0, "В меню");
    }
}

}  // namespace arcade
