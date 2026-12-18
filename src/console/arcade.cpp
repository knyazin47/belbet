#include "console/arcade.h"           // Объявления экранов автомата и размер страницы истории.
#include "console/terminal.h"         // Размер окна и блокировка нажатий во время анимации.
#include "dice/dice.h"                // Множитель выплаты в правилах костей.
#include "roulette777/roulette777.h"  // Символы барабанов и множители выплат.
#include "session/session.h"          // Данные раундов и счётчики для экрана истории.
#include "wallet/wallet.h"            // Границы ставки и доступность кнопок.

#include <chrono>    // Длительность кадра в миллисекундах.
#include <iostream>  // Вывод текста, цветов и команд курсора через cout.
#include <thread>    // Пауза между кадрами через sleep_for.

namespace arcade {

using std::string;
using std::to_string;

// Координаты отсчитываем от стекла. Над ним вывеска, под ним панель управления.
static constexpr int width = 49;
static constexpr int height = 13;
static int left, top, signHeight, slope;
static bool redraw = true;

static const char* blue = "\033[38;2;55;109;203m";
static const char* cyan = "\033[38;2;91;223;255m";
static const char* white = "\033[38;2;255;246;221m";
static const char* gold = "\033[38;2;255;201;72m";
static const char* red = "\033[38;2;255;102;98m";
static const char* mint = "\033[38;2;94;249;177m";
static const char* muted = "\033[38;2;146;165;200m";
static const char* glass = "\033[48;2;7;13;27m";
static const char* panel = "\033[48;2;32;51;84m";
static const char* shade = "\033[38;2;9;18;39m";

bool available() {
    int columns, rows;
    if (!terminal::windowSize(columns, rows) || columns < 60 || rows < 23) {
        if (!redraw) {
            std::cout << "\033[0m\033[?25h\033[2J\033[H";
            redraw = true;
        }
        return false;
    }

    static int lastColumns = 0, lastRows = 0;
    if (columns != lastColumns || rows != lastRows) {
        lastColumns = columns;
        lastRows = rows;
        signHeight = rows >= 25 ? 5 : 3;
        slope = columns >= 72 ? 2 : 1;
        left = (columns - width) / 2;
        top = (rows - height - signHeight - 6) / 2 + signHeight;
        redraw = true;
    }
    return true;
}

static void moveTo(int row, int column) {
    std::cout << "\033[" << top + row + 1 << ';' << left + column + 1 << 'H';
}

static void put(int row, int column, const char* color, const string& text) {
    moveTo(row, column);
    std::cout << color << text;
}

// Кириллица и элементы рамки занимают по одной клетке, но несколько байтов UTF-8.
static int cells(const string& text) {
    int count = 0;
    for (unsigned char byte : text) {
        if ((byte & 0xC0) != 0x80) ++count;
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

static void marquee(bool first) {
    const char* logo[] = {
        "▄▄▄▄   ▄▄▄▄▄  ▄      ▄▄▄▄   ▄▄▄▄▄  ▄▄▄▄▄",
        "█   █  █      █      █   █  █        █  ",
        "████   █▀▀▀   █      ████   █▀▀▀     █  ",
        "█   █  █      █      █   █  █        █  ",
        "▀▀▀▀   ▀▀▀▀▀  ▀▀▀▀▀  ▀▀▀▀   ▀▀▀▀▀    ▀  "
    };
    const char* compact[] = {
        "█▀▀▄  █▀▀▀  █     █▀▀▄  █▀▀▀  ▀▀█▀▀",
        "█▀▀▄  █▀▀   █     █▀▀▄  █▀▀     █  ",
        "▀▀▀   ▀▀▀▀  ▀▀▀▀  ▀▀▀   ▀▀▀▀    ▀  "
    };
    std::cout << "\033[48;2;64;21;40m";
    for (int i = 0; i < signHeight; ++i) {
        const int row = i - signHeight;
        const int middle = signHeight / 2;
        put(row, 0, white, string(width, ' '));
        const char* light = i < middle ? white : i == middle ? gold : red;
        center(row, light, signHeight == 5 ? logo[i] : compact[i]);
        const char* stripe = i == middle ? " * " : i < middle ? "▄▄▄" : "▀▀▀";
        put(row, 0, light, stripe);
        put(row, width - 3, light, stripe);
        if (first) waitFrame(55);
    }
}

static void shell(bool first) {
    std::cout << "\033[0m\033[2J";
    for (int row = -signHeight; row < height; ++row) {
        put(row, -3, blue, "█");
        std::cout << cyan << "▌" << shade << "█";
        put(row, width, shade, "█");
        std::cout << blue << "▐█";
    }
    marquee(first);

    // К передней кромке панель расходится в обе стороны. Снизу виден её торец.
    for (int i = 0; i < 5; ++i) {
        const int side = 3 + (slope == 2 ? i * 2 : i / 2);
        put(height + i, -side, "\033[49m", "");
        std::cout << cyan << (slope == 2 ? "▄█" : "█")
                  << panel << string(width + 2 * (side - slope), ' ')
                  << "\033[49m" << blue << (slope == 2 ? "█▄" : "█");
    }
    const int edge = slope == 2 ? 11 : 5;
    put(height + 5, -edge, "\033[48;2;19;47;96m", string(width + 2 * edge, ' '));
    center(height + 5, blue, "≡ ≡ ≡ ≡                         ≡ ≡ ≡ ≡");
    center(height + 5, shade, "▐███████▌");
    center(height + 5, red, "━━━");
}

static void cabinet(bool first = false) {
    std::cout << "\033[?25l";
    if (redraw) {
        shell(first);
        redraw = false;
    }
    // Между играми оставляем вывеску и боковины на месте.
    static const string blank(width, ' ');
    std::cout << panel;
    for (int i = 1; i <= 4; ++i) put(height + i, 0, "", blank);
    std::cout << glass;
    for (int row = 0; row < height; ++row) put(row, 0, "", blank);
}

static void button(int slot, const string& key, const string& label, int row = height + 2) {
    // Координаты трёх групп кнопок одинаковы во всех режимах.
    static const int columns[] = {0, 18, 35};
    const int size = cells(key) + 2;
    const int x = columns[slot];
    const bool back = key[0] == '0';
    const char* color = back ? red : slot == 1 ? cyan : gold;
    const char* shadow = back ? "\033[38;2;139;48;63m" :
        slot == 1 ? "\033[38;2;17;110;148m" : "\033[38;2;160;88;29m";
    std::cout << panel;
    put(row, x, color, "\033[7m " + key + " \033[27m ");
    std::cout << white << label;
    put(row + 1, x, shadow, "");
    for (int i = 0; i < size; ++i) std::cout << "▀";
    std::cout << glass;
}

static void choices(const string& first, const string& second) {
    if (!first.empty()) button(0, "1", first);
    if (!second.empty()) button(1, "2", second);
    button(2, "0", "В меню");
}

static void heading(const string& title, Chips balance) {
    put(0, 1, cyan, title);
    const string amount = "Баланс  " + to_string(balance);
    put(0, width - 1 - cells(amount), mint, amount);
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

void menu(Chips balance, bool first, const string& message) {
    cabinet(first);
    center(1, white, "Добро пожаловать в Belbet");
    for (int i = 0; i < 3; ++i) {
        const char* color = i == 1 ? gold : red;
        for (int row = 0; row < 7; ++row) {
            put(3 + row, 8 + 12 * i, color, digit(7, row));
        }
        if (first) waitFrame(115);
    }
    put(6, 3, gold, "+");
    put(6, 45, gold, "+");
    center(11, mint, "БАЛАНС   " + to_string(balance));
    if (balance >= kMinStake) {
        button(0, "1", "Рулетка 777", 14);
        button(1, "2", "Кости", 14);
    }
    button(2, "3", "История", 14);
    button(0, "4", "Новая сессия", 16);
    button(1, "5", "Правила", 16);
    button(2, "0", "Выход", 16);
    if (balance < kMinStake) {
        center(12, red, "Мало фишек. Начните новую сессию");
    } else if (!message.empty()) {
        center(12, white, message);
    }
}

void rules() {
    cabinet();
    center(0, cyan, "РУЛЕТКА 777");
    payouts(GameMode::Roulette777, 1);
    center(4, cyan, "КОСТИ   /   ДУЭЛЬ");
    payouts(GameMode::DiceDuel, 5);
    center(8, cyan, "КОСТИ   /   ВЫШЕ ИЛИ НИЖЕ 7");
    payouts(GameMode::DiceOverUnder, 9);
    center(12, mint, "Ставка " + to_string(kMinStake) + "–" + to_string(kMaxStake)
        + " в пределах баланса");
    std::cout << panel;
    center(14, white, "Выплата включает ставку. Возврат сохраняет баланс.");
    button(1, "0", "В меню", 16);
}

static void window(int x, const char* color) {
    put(1, x, color, "╔═════════════╗");
    for (int row = 2; row <= 8; ++row) {
        moveTo(row, x);
        std::cout << (row == 5 ? "▶" : "║");
        moveTo(row, x + 14);
        std::cout << (row == 5 ? "◀" : "║");
    }
    moveTo(9, x);
    std::cout << "╚═════════════╝";
}

static void reel(int x, int position, const char* color) {
    std::cout << color;
    for (int row = 0; row < 7; ++row) {
        const int line = position + row;
        const int index = (k777SymbolCount - 1 + line / 8) % k777SymbolCount;
        moveTo(row + 2, x + 3);
        std::cout << digit(k777Symbols[index], line % 8);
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
    }
    int previous[3] = {};
    for (int frame = 1; frame <= stop[2]; ++frame) {
        for (int i = 0; i < 3; ++i) {
            if (frame > stop[i]) continue;
            const int x = 17 * i;
            const int remaining = stop[i] - frame;
            // Квадрат оставшегося времени даёт плавное торможение перед остановкой.
            const int position = distance[i] * (stop[i] * stop[i] - remaining * remaining)
                               / (stop[i] * stop[i]);
            // На малой скорости кадры повторяются. Последний нужен для смены цвета.
            if (position == previous[i] && remaining > 0) continue;
            previous[i] = position;
            if (remaining == 0) window(x, gold);
            reel(x, position, remaining == 0 ? gold : white);
        }
        waitFrame(45);
    }
}

static void die(int x, int value, const char* color) {
    static const char* upper[] = {"", "         ", "██       ", "██       ", "██     ██", "██     ██", "██     ██"};
    static const char* middle[] = {"", "   ██    ", "         ", "   ██    ", "         ", "   ██    ", "██     ██"};
    static const char* lower[] = {"", "         ", "       ██", "       ██", "       ██", "       ██", "██     ██"};
    put(3, x + 3, color, upper[value]);
    moveTo(5, x + 3);
    std::cout << middle[value];
    moveTo(7, x + 3);
    std::cout << lower[value];
}

static void dice(GameMode mode, DicePrediction prediction) {
    window(5, cyan);
    window(29, cyan);
    die(5, 5, white);
    die(29, 3, white);
    if (mode == GameMode::DiceDuel) {
        put(10, 10, cyan, "Игрок");
        put(10, 34, cyan, "Дилер");
    } else if (prediction != DicePrediction::NotApplicable) {
        put(10, 5, cyan, prediction == DicePrediction::BelowSeven ? "Прогноз  < 7" : "Прогноз  > 7");
    } else {
        center(10, cyan, "Какой будет сумма двух кубиков?");
    }
}

static void roll(const GameOutcome& game) {
    for (int frame = 0; frame < 16; ++frame) {
        if (frame < 10) {
            die(5, frame % 6 + 1, white);
        } else if (frame == 10) {
            die(5, game.values[0], gold);
        }
        die(29, (frame * 5 + 2) % 6 + 1, white);
        waitFrame(50 + frame * 4);
    }
    die(29, game.values[1], gold);
    if (game.mode == GameMode::DiceOverUnder) {
        put(10, 32, mint, "Сумма  " + to_string(game.values[0] + game.values[1]));
    }
}

void chooseDice(Chips balance) {
    cabinet();
    heading("КОСТИ", balance);
    dice(GameMode::DiceDuel, DicePrediction::NotApplicable);
    center(11, white, "Дуэль   /   Чей кубик больше?");
    center(12, white, "Прогноз   /   Сумма выше или ниже семи?");
    choices("Дуэль", "Прогноз");
}

static void table(GameMode mode, DicePrediction prediction) {
    cabinet();
    if (mode == GameMode::Roulette777) {
        for (int x = 0; x <= 34; x += 17) {
            window(x, cyan);
            reel(x, 0, white);
        }
    } else {
        dice(mode, prediction);
    }
}

void stake(GameMode mode, DicePrediction prediction, Chips balance, const string& error) {
    // Длинная ошибочная строка могла выйти за границы панели и сдвинуть окно.
    if (!error.empty()) redraw = true;
    table(mode, prediction);
    heading(mode == GameMode::Roulette777 ? "РУЛЕТКА 777" :
            mode == GameMode::DiceDuel ? "ДУЭЛЬ" : "ПРОГНОЗ", balance);
    payouts(mode, 11);
    if (mode == GameMode::DiceOverUnder && prediction == DicePrediction::NotApplicable) {
        choices("Ниже 7", "Выше 7");
        return;
    }
    const Chips limit = balance < kMaxStake ? balance : kMaxStake;
    button(0, "Enter", "Играть", 16);
    button(2, "0+Enter", "Меню", 16);
    std::cout << panel;
    if (!error.empty()) center(15, red, error);
    put(14, 4, gold, "Ставка  " + to_string(kMinStake) + "–" + to_string(limit) + "    > ");
    std::cout << "\033[?25h" << white << std::flush;
}

static string signedChips(Chips chips) {
    return (chips > 0 ? "+" : "") + to_string(chips);
}

void play(const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    terminal::beginAnimation();
    table(game.mode, game.prediction);
    center(0, white, "Раунд " + to_string(round.number) + "      Ставка " + to_string(round.stake));
    waitFrame(180);
    if (game.mode == GameMode::Roulette777) {
        spin(game);
    } else {
        roll(game);
    }
    terminal::endAnimation();

    const Chips change = game.payout - round.stake;
    if (change > 0) {
        const bool jackpot = game.mode == GameMode::Roulette777
            && game.payout == k777JackpotMultiplier * round.stake;
        center(11, mint, (jackpot ? "*  ДЖЕКПОТ!  *   " : "ВЫИГРЫШ   ") + signedChips(change));
    } else if (change == 0) {
        center(11, gold, "ВОЗВРАТ СТАВКИ");
    } else {
        center(11, red, "ПРОИГРЫШ   " + signedChips(change));
    }
    center(12, white, "Выплата   " + to_string(game.payout) + "      Баланс   " + to_string(round.balanceAfter));

    const bool repeat = round.balanceAfter >= round.stake;
    const bool canPlay = round.balanceAfter >= kMinStake;
    if (!repeat) {
        std::cout << panel;
        center(14, white, canPlay ? "Выберите меньшую ставку" : "Начните новую сессию в меню");
    }
    const string edit = game.mode == GameMode::DiceOverUnder ? "Изменить" : "Новая ставка";
    choices(repeat ? "Повторить" : "", canPlay ? edit : "");
}

static void counters(int row, const string& label, const Counters& count) {
    put(row, 1, white, label);
    put(row, 13, white, to_string(count.played));
    put(row, 22, mint, to_string(count.wins));
    put(row, 31, gold, to_string(count.refunds));
    put(row, 42, red, to_string(count.losses));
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
    put(row, 32, change < 0 ? red : change > 0 ? mint : gold, signedChips(change));
    put(row, 41, white, to_string(round.balanceAfter));
}

void history(const Session& session, Chips balance, int page, bool final) {
    cabinet();
    const SessionSummary stats = session.summary();
    heading(final ? "ИТОГИ СЕССИИ" : "ИСТОРИЯ", balance);
    put(1, 1, cyan, "Игра        Раунды   Победы   Возвраты   Потери");
    counters(2, "777", stats.byMode[static_cast<int>(GameMode::Roulette777)]);
    counters(3, "Дуэль", stats.byMode[static_cast<int>(GameMode::DiceDuel)]);
    counters(4, "Прогноз", stats.byMode[static_cast<int>(GameMode::DiceOverUnder)]);
    counters(5, "Всего", stats.overall);
    const int pages = (session.historySize() + pageSize - 1) / pageSize;
    if (pages == 0) {
        center(9, muted, "Раундов пока нет");
    } else {
        put(6, 1, cyan, "№     Игра     Исход   Ставка  Итог     Баланс");
        RoundResult round{};
        for (int i = 0; i < pageSize && session.tryGetRecent(page * pageSize + i, round); ++i) {
            historyRow(7 + i, round);
        }
    }

    std::cout << panel;
    string summary = "Итог   " + signedChips(stats.netChips);
    if (!final && pages > 1) summary += "       " + to_string(page + 1) + " / " + to_string(pages);
    center(14, gold, summary);
    if (final) {
        center(16, white, "Спасибо за игру!");
        put(height + 6, -3, "\033[0m\033[?25h", "");
    } else {
        if (page + 1 < pages) button(0, "1", "Старше", 16);
        if (page > 0) button(1, "2", "Новее", 16);
        button(2, "0", "В меню", 16);
    }
}

}  // namespace arcade
