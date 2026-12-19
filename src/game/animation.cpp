#include "game/animation.h"           // Барабаны, кубики и подсветка игрового поля.
#include "cabinet/cabinet.h"          // Размещение символов и задержки кадров.
#include "roulette777/roulette777.h"  // Порядок символов на ленте.

#include <iostream>  // Вывод цифр и рамок.
#include <string>    // Преобразование суммы кубиков в строку.

namespace animation {

using namespace cabinet;

static constexpr int reelSpacing = 17;
static constexpr int frameDelay = 45;
static constexpr int firstStop = 28;
static constexpr int secondStop = 48;
static constexpr int normalStop = 68;
static constexpr int extendedStop = 148;

// Цифра занимает семь строк. Восьмая строка разделяет цифры на ленте.
const char* digit(int value, int row) {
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
    const int stop[] = {firstStop, secondStop, pair ? extendedStop : normalStop};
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
            const int x = reelSpacing * i;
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
        waitFrame(frameDelay);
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
        center(10, mint, "Сумма  " + std::to_string(game.values[0] + game.values[1]));
    }
}

void drawTable(GameMode mode) {
    if (mode == GameMode::Roulette777) {
        for (int x = 0; x <= 2 * reelSpacing; x += reelSpacing) {
            window(x, cyan);
            reel(x, 0, white);
        }
    } else {
        dice(mode);
    }
}

void play(const GameOutcome& outcome) {
    waitFrame(180);
    if (outcome.mode == GameMode::Roulette777) {
        spin(outcome);
    } else {
        roll(outcome);
    }
}

void celebrateJackpot() {
    // Два прохода волны. В последнем кадре возвращаем обычные цвета.
    for (int frame = 0; frame < 2 * waveLength; ++frame) {
        cabinetLights(frame);
        for (int i = 0; i < 3; ++i) {
            const int x = reelSpacing * i;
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
    cabinetLights(-1);
    for (int x = 0; x <= 2 * reelSpacing; x += reelSpacing) {
        window(x, gold);
        reel(x, 0, gold);
    }
}

}  // namespace animation
