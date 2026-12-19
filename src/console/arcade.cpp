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
static constexpr int height = 14;
static constexpr int bottom = height + 4;
static int left, top, slope;
static bool compact = false;
static bool redraw = true;

static const char* blue = "\033[38;2;55;109;203m";
static const char* cyan = "\033[38;2;91;223;255m";
static const char* white = "\033[38;2;255;246;221m";
static const char* gold = "\033[38;2;255;201;72m";
static const char* red = "\033[38;2;255;102;98m";
static const char* mint = "\033[38;2;94;249;177m";
static const char* violet = "\033[38;2;222;142;255m";
static const char* muted = "\033[38;2;146;165;200m";
static const char* glass = "\033[48;2;7;13;27m";
static const char* panel = "\033[48;2;32;51;84m";
static const char* front = "\033[48;2;19;47;96m";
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
        compact = rows < 25;
        slope = columns >= 72 ? 2 : 1;
        left = (columns - width) / 2;
        // В низком окне рамка и вывеска делят одну строку.
        const int signHeight = compact ? 4 : 5;
        top = (rows - signHeight - bottom - 1) / 2 + signHeight;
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

static constexpr int waveLength = 12;

// Один шаг по палитре на кадр. Смещение даёт бегущую волну по корпусу.
static const char* light(int frame, int offset, const char* normal) {
    if (frame < 0) return normal;
    static const char* colors[waveLength] = {
        gold, "\033[38;2;255;156;86m", red, "\033[38;2;255;114;180m",
        violet, "\033[38;2;165;144;255m", "\033[38;2;108;182;255m", cyan,
        "\033[38;2;84;247;225m", mint, "\033[38;2;182;248;128m", "\033[38;2;255;237;100m"
    };
    return colors[(frame + offset) % waveLength];
}

static void marquee(bool first, int frame) {
    // Полублоки дают семь пиксельных строк в четырёх строках терминала.
    // У обеих B верхняя, средняя и нижняя перекладины одинаковой толщины.
    const char* logo[] = {
        "█▀▀▀▀▄ █▀▀▀▀▀ █      █▀▀▀▀▄ █▀▀▀▀▀ ▀▀█▀▀",
        "█▄▄▄▄▀ █▄▄▄▄  █      █▄▄▄▄▀ █▄▄▄▄    █  ",
        "█    █ █      █      █    █ █        █  ",
        "▀▀▀▀▀  ▀▀▀▀▀▀ ▀▀▀▀▀▀ ▀▀▀▀▀  ▀▀▀▀▀▀   ▀  "
    };
    const char* compactLogo[] = {
        "▄▄▄▄▄  ▄▄▄▄▄▄ ▄      ▄▄▄▄▄  ▄▄▄▄▄▄ ▄▄▄▄▄",
        "█    █ █      █      █    █ █        █  ",
        "█▀▀▀▀▄ █▀▀▀▀  █      █▀▀▀▀▄ █▀▀▀▀    █  ",
        "█▄▄▄▄▀ █▄▄▄▄▄ █▄▄▄▄▄ █▄▄▄▄▀ █▄▄▄▄▄   █  "
    };
    const char* lights[] = {white, gold, "\033[38;2;255;148;74m", red};
    const char* band = "\033[48;2;64;21;40m";
    if (!compact) {
        put(-5, -3, light(frame, 0, blue), "█");
        std::cout << band;
        for (int x = 0; x < width + 4; ++x) std::cout << "▀";
        std::cout << "█";
    }
    for (int i = 0; i < 4; ++i) {
        const int row = i - 4;
        const char* color = light(frame, i + 1, lights[i]);
        // В низком окне рамка занимает верхнюю половину первой строки букв.
        const bool border = compact && i == 0;
        std::cout << (border ? "\033[48;2;55;109;203m" : band);
        if (frame < 0) put(row, border ? -3 : 0, "", string(border ? width + 6 : width, ' '));
        center(row, color, compact ? compactLogo[i] : logo[i]);
        const char* stripe = i == 1 ? " * " : i == 0 ? "▄▄▄" : "▀▀▀";
        put(row, 0, color, stripe);
        put(row, width - 3, color, stripe);
        if (first) waitFrame(65);
    }
    std::cout << "\033[49m";
}

static void cabinetLights(bool first, int frame) {
    std::cout << "\033[49m";
    for (int row = compact ? -3 : -4; row < height; ++row) {
        const char* edge = light(frame, row + 5, blue);
        put(row, -3, edge, "█");
        std::cout << light(frame, row + 7, cyan) << "▌" << shade << "█";
        put(row, width, shade, "█");
        std::cout << edge << "▐█";
    }
    marquee(first, frame);

    // Перерисовываем только края панели, чтобы сохранить кнопки и баланс.
    for (int i = 1; i < 5; ++i) {
        const int side = 3 + (slope == 2 ? i * 2 : i / 2);
        const int row = height + i - 1;
        put(row, -side, light(frame, row + 5, cyan), slope == 2 ? "▄█" : "█");
        if (frame < 0) {
            std::cout << panel << string(width + 2 * (side - slope), ' ') << "\033[49m";
        }
        put(row, width + side - slope, light(frame, row + 5, blue), slope == 2 ? "█▄" : "█");
    }
    const int edge = slope == 2 ? 11 : 5;
    std::cout << front;
    put(bottom, 2 - edge, light(frame, 23, blue), "≡ ≡ ≡ ≡");
    center(bottom, light(frame, 24, red), "━━━");
    std::cout << glass;
}

static void shell(bool first) {
    std::cout << "\033[0m\033[2J";
    const int edge = slope == 2 ? 11 : 5;
    put(bottom, -edge, front, string(width + 2 * edge, ' '));
    center(bottom, shade, "▐███████▌");
    cabinetLights(first, -1);
}

// Счётчик фишек занимает нижний правый угол корпуса на всех экранах.
static void showBalance(Chips balance) {
    const string amount = to_string(balance);
    const int right = width + (slope == 2 ? 11 : 5) - 1;
    const int length = static_cast<int>(amount.size());
    const int digits = length < 6 ? 6 : length;
    // Освобождаем место под 19 цифр Chips, знак доллара и отступы.
    put(bottom, right - 23, front, string(23, ' '));
    std::cout << glass;
    put(bottom, right - digits - 4, gold, "\033[7m $ \033[27m");
    std::cout << glass << mint << string(digits - length, ' ') << amount << ' ';
}

static void cabinet(Chips balance, bool first = false) {
    std::cout << "\033[?25l";
    if (redraw) {
        shell(first);
        redraw = false;
    }
    showBalance(balance);
    // Между играми оставляем вывеску и боковины на месте.
    static const string blank(width, ' ');
    std::cout << panel;
    for (int row = height; row < bottom; ++row) put(row, 0, "", blank);
    std::cout << glass;
    for (int row = 0; row < height; ++row) put(row, 0, "", blank);
}

static void button(int x, const string& key, const string& label, int row = height + 1) {
    const int size = cells(key) + 2;
    const bool back = key[0] == '0';
    const bool secondary = key == "2" || key == "5";
    const char* color = back ? red : secondary ? cyan : gold;
    const char* shadow = back ? "\033[38;2;139;48;63m" :
        secondary ? "\033[38;2;17;110;148m" : "\033[38;2;160;88;29m";
    std::cout << panel;
    put(row, x, color, "\033[7m " + key + " \033[27m ");
    std::cout << white << label;
    put(row + 1, x, shadow, "");
    for (int i = 0; i < size; ++i) std::cout << "▀";
    std::cout << glass;
}

// В ширину команды входят три клетки клавиши, пробел и подпись.
static void choices(const string& first, const string& second) {
    const string labels[] = {first, second, "В меню"};
    const char* keys[] = {"1", "2", "0"};
    const int gap = 4;
    int total = 0;
    for (const string& label : labels) {
        if (label.empty()) continue;
        if (total > 0) total += gap;
        total += 4 + cells(label);
    }
    int x = (width - total) / 2;
    for (int i = 0; i < 3; ++i) {
        if (labels[i].empty()) continue;
        button(x, keys[i], labels[i]);
        x += 4 + cells(labels[i]) + gap;
    }
}

static void menuButton(int row) {
    button((width - 10) / 2, "0", "В меню", row);
}

static string gameName(GameMode mode, DicePrediction prediction) {
    if (mode == GameMode::Roulette777) return "РУЛЕТКА 777";
    if (mode == GameMode::DiceDuel) return "ДУЭЛЬ";
    if (prediction == DicePrediction::BelowSeven) return "НИЖЕ 7";
    if (prediction == DicePrediction::AboveSeven) return "ВЫШЕ 7";
    return "ПРОГНОЗ";
}

static void meter(int column, const char* color, const string& label, RoundNumber number) {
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
    cabinet(balance, first);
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
    cabinet(balance);
    ruleTitle(0, "РУЛЕТКА 777");
    payouts(GameMode::Roulette777, 1);
    ruleTitle(5, "КОСТИ   /   ДУЭЛЬ");
    payouts(GameMode::DiceDuel, 6);
    ruleTitle(9, "КОСТИ   /   ВЫШЕ ИЛИ НИЖЕ 7");
    payouts(GameMode::DiceOverUnder, 10);
    center(13, violet, "Демо в рулетке: ставка " + to_string(k777DemoStake) + " гарантирует 777");
    std::cout << panel;
    center(14, white, "Ставка " + to_string(kMinStake) + "–" + to_string(kMaxStake)
        + ". Выплата включает ставку.");
    menuButton(16);
}

static void window(int x, const char* color) {
    constexpr int y = 1;
    put(y, x, color, "╔═════════════╗");
    for (int row = y + 1; row <= y + 7; ++row) {
        moveTo(row, x);
        std::cout << (row == y + 4 ? "▶" : "║");
        moveTo(row, x + 14);
        std::cout << (row == y + 4 ? "◀" : "║");
    }
    moveTo(y + 8, x);
    std::cout << "╚═════════════╝";
}

static void reel(int x, int position, const char* color) {
    std::cout << color;
    for (int row = 0; row < 7; ++row) {
        const int line = position + row;
        const int index = (k777SymbolCount - 1 + line / 8) % k777SymbolCount;
        moveTo(2 + row, x + 3);
        std::cout << digit(k777Symbols[index], line % 8);
    }
}

static void spin(const GameOutcome& game) {
    // При паре на первых барабанах третий крутится дольше. Результат уже рассчитан.
    const bool pair = game.values[0] == game.values[1];
    // После второй остановки остаётся 100 кадров (4,5 с) при паре и 20 без неё.
    const int stop[] = {28, 48, pair ? 148 : 68};
    int distance[3] = {};
    for (int i = 0; i < 3; ++i) {
        int symbol = 0;
        while (symbol < k777SymbolCount && k777Symbols[symbol] != game.values[i]) {
            ++symbol;
        }
        // Полные обороты и остаток пути от стартовой семёрки до нужной цифры.
        const int turns = pair && i == 2 ? 8 : 2 + i;
        distance[i] = 8 * (turns * k777SymbolCount + (symbol + 1) % k777SymbolCount);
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

static void dice(GameMode mode) {
    window(5, cyan);
    window(29, cyan);
    die(5, 5, white);
    die(29, 3, white);
    if (mode == GameMode::DiceDuel) {
        put(2, 10, cyan, "Игрок");
        put(2, 34, cyan, "Дилер");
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
        center(10, mint, "Сумма  " + to_string(game.values[0] + game.values[1]));
    }
}

void chooseDice(Chips balance) {
    cabinet(balance);
    scoreboard("КОСТИ", 0, 0);
    dice(GameMode::DiceDuel);
    center(11, white, "Дуэль   /   Чей кубик больше?");
    center(12, white, "Прогноз   /   Сумма выше или ниже семи?");
    choices("Дуэль", "Прогноз");
}

static void table(GameMode mode, DicePrediction prediction, RoundNumber number, Chips stake) {
    scoreboard(gameName(mode, prediction), number, stake);
    if (mode == GameMode::Roulette777) {
        if (stake == k777DemoStake) center(13, muted, "ДЕМО");
        for (int x = 0; x <= 34; x += 17) {
            window(x, cyan);
            reel(x, 0, white);
        }
    } else {
        dice(mode);
    }
}

void stake(GameMode mode, DicePrediction prediction, Chips balance, const string& error) {
    // Длинная ошибочная строка могла выйти за границы панели и сдвинуть окно.
    if (!error.empty()) redraw = true;
    cabinet(balance);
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

static string signedChips(Chips chips) {
    return (chips > 0 ? "+" : "") + to_string(chips);
}

void animate(const GameOutcome& game, RoundNumber number, Chips stake, Chips balance) {
    terminal::beginAnimation();
    cabinet(balance);
    table(game.mode, game.prediction, number, stake);
    waitFrame(180);
    if (game.mode == GameMode::Roulette777) {
        spin(game);
    } else {
        roll(game);
    }
    terminal::endAnimation();
}

static void resultBlock(const char* color, const string& label, Chips amount) {
    const string value = signedChips(amount);
    const int size = cells(label) + cells(value) + 6;
    put(11, (width - size) / 2, color, "\033[7m " + label + " \033[27m");
    std::cout << panel << " │ " << value << ' ' << glass;
}

static void celebrateJackpot() {
    terminal::beginAnimation();
    // Два прохода волны. В последнем кадре возвращаем обычные цвета.
    for (int frame = 0; frame < 2 * waveLength; ++frame) {
        cabinetLights(false, frame);
        for (int i = 0; i < 3; ++i) {
            const int x = 17 * i;
            window(x, light(frame, 8 - 3 * i, gold));
            reel(x, 0, light(frame, 6 - 3 * i, gold));
        }
        const int distance = 10 + frame % waveLength;
        put(11, width / 2 - distance, light(frame, 0, gold), "*");
        put(11, width / 2 + distance, light(frame, 0, gold), "*");
        waitFrame(95);
        put(11, width / 2 - distance, glass, " ");
        put(11, width / 2 + distance, glass, " ");
    }
    cabinetLights(false, -1);
    for (int x = 0; x <= 34; x += 17) {
        window(x, gold);
        reel(x, 0, gold);
    }
    terminal::endAnimation();
}

void result(const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    showBalance(round.balanceAfter);
    // Игрок видит зачисление после остановки. Чистый итог остаётся в истории.
    if (game.mode == GameMode::Roulette777 && game.payout == k777JackpotMultiplier * round.stake) {
        resultBlock(violet, "ДЖЕКПОТ", game.payout);
        celebrateJackpot();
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

static void counters(int row, const string& label, const Counters& count) {
    put(row, 1, white, label);
    put(row, 11, white, to_string(count.played));
    put(row, 19, mint, to_string(count.wins));
    put(row, 28, gold, to_string(count.refunds));
    put(row, 39, red, to_string(count.losses));
}

static void historyRow(int row, const RoundResult& round) {
    const GameOutcome& game = round.outcome;
    string name = "777";
    string values = to_string(game.values[0]) + " " + to_string(game.values[1]);
    if (game.mode == GameMode::Roulette777) {
        if (round.stake == k777DemoStake) name = "777 демо";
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

void reports(const Session& session, Chips balance) {
    cabinet(balance);
    const SessionSummary stats = session.summary();
    center(1, gold, "ИТОГИ СЕССИИ");
    center(3, white, "Раундов  " + to_string(stats.overall.played)
        + "       Итог  " + signedChips(stats.netChips));
    center(6, cyan, "ИСТОРИЯ РАУНДОВ");
    center(7, white, "Ставки, результаты и баланс после каждой игры");
    center(10, cyan, "СТАТИСТИКА ПО ИГРАМ");
    center(11, white, "Победы, возвраты и поражения за всю сессию");
    choices("История", "Статистика");
}

void history(const Session& session, Chips balance, int page) {
    cabinet(balance);
    center(1, gold, "ИСТОРИЯ РАУНДОВ");
    const int pages = (session.historySize() + pageSize - 1) / pageSize;
    if (pages == 0) {
        center(6, muted, "Раундов пока нет");
    } else {
        put(3, 1, cyan, "№     Игра     Исход   Ставка  Итог     Баланс");
        RoundResult round{};
        for (int i = 0; i < pageSize && session.tryGetRecent(page * pageSize + i, round); ++i) {
            historyRow(5 + i, round);
        }
    }

    std::cout << panel;
    if (pages > 1) center(14, gold, to_string(page + 1) + " / " + to_string(pages));
    if (page > 0) button(1, "2", "Назад", 16);
    menuButton(16);
    if (page + 1 < pages) button(38, "1", "Дальше", 16);
}

void statistics(const Session& session, Chips balance, bool final) {
    cabinet(balance);
    const SessionSummary stats = session.summary();
    center(1, gold, final ? "ИТОГИ СЕССИИ" : "СТАТИСТИКА ПО ИГРАМ");
    put(3, 1, cyan, "Игра      Раунды  Победы   Возвраты   Поражения");
    counters(5, "777", stats.byMode[static_cast<int>(GameMode::Roulette777)]);
    counters(6, "Дуэль", stats.byMode[static_cast<int>(GameMode::DiceDuel)]);
    counters(7, "Прогноз", stats.byMode[static_cast<int>(GameMode::DiceOverUnder)]);
    counters(9, "Всего", stats.overall);
    center(11, gold, "Итог сессии   " + signedChips(stats.netChips));
    if (final) {
        std::cout << panel;
        center(15, white, "Спасибо за игру!");
        put(bottom, -3, "\033[0m\033[?25h", "\n");
    } else {
        menuButton(15);
    }
}

}  // namespace arcade
