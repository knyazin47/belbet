#include "cabinet/cabinet.h"  // Палитра и функции отрисовки автомата.

#include <chrono>    // Время показа кадра в миллисекундах.
#include <iostream>  // Вывод текста и команд позиционирования курсора.
#include <thread>    // Пауза между кадрами через sleep_for.

namespace cabinet {

using std::string;
using std::to_string;

// Отсчёт от левого верхнего угла игрового поля. Над ним вывеска, под ним кнопки.
static constexpr int height = 14;
static constexpr int bottom = height + 4;
static constexpr int edge = 11;
static int left, top;

static const char* blue = "\033[38;2;55;109;203m";
static const char* front = "\033[48;2;19;47;96m";
static const char* shade = "\033[38;2;9;18;39m";

void moveTo(int row, int column) {
    std::cout << "\033[" << top + row + 1 << ';' << left + column + 1 << 'H';
}

void put(int row, int column, const char* color, const string& text) {
    moveTo(row, column);
    std::cout << color << text;
}

// Кириллица и элементы рамки занимают по одной клетке, но несколько байтов UTF-8.
int cells(const string& text) {
    int count = 0;
    for (unsigned char byte : text) {
        if ((byte & 0xC0) != 0x80) ++count;
    }
    return count;
}

void center(int row, const char* color, const string& text) {
    put(row, (width - cells(text)) / 2, color, text);
}

void waitFrame(int ms) {
    std::cout.flush();
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

// Один шаг по палитре на кадр. Смещение даёт бегущую волну по корпусу.
const char* light(int frame, int offset, const char* normal) {
    if (frame < 0) return normal;
    static const char* colors[waveLength] = {
        gold, "\033[38;2;255;156;86m", red, "\033[38;2;255;114;180m",
        violet, "\033[38;2;165;144;255m", "\033[38;2;108;182;255m", cyan,
        "\033[38;2;84;247;225m", mint, "\033[38;2;182;248;128m", "\033[38;2;255;237;100m"
    };
    return colors[(frame + offset) % waveLength];
}

static void marquee(int frame, bool first) {
    // Полублоки дают семь пиксельных строк в четырёх строках терминала.
    // У обеих B верхняя, средняя и нижняя перекладины одинаковой толщины.
    const char* logo[] = {
        "█▀▀▀▀▄ █▀▀▀▀▀ █      █▀▀▀▀▄ █▀▀▀▀▀ ▀▀█▀▀",
        "█▄▄▄▄▀ █▄▄▄▄  █      █▄▄▄▄▀ █▄▄▄▄    █  ",
        "█    █ █      █      █    █ █        █  ",
        "▀▀▀▀▀  ▀▀▀▀▀▀ ▀▀▀▀▀▀ ▀▀▀▀▀  ▀▀▀▀▀▀   ▀  "
    };
    const char* lights[] = {white, gold, "\033[38;2;255;148;74m", red};
    const char* band = "\033[48;2;64;21;40m";

    put(-5, -3, light(frame, 0, blue), "█");
    std::cout << band;
    for (int x = 0; x < width + 4; ++x) std::cout << "▀";
    std::cout << "█";
    for (int i = 0; i < 4; ++i) {
        const int row = i - 4;
        const char* color = light(frame, i + 1, lights[i]);
        std::cout << band;
        if (frame < 0) put(row, 0, "", string(width, ' '));
        center(row, color, logo[i]);
        const char* stripe = i == 1 ? " * " : i == 0 ? "▄▄▄" : "▀▀▀";
        put(row, 0, color, stripe);
        put(row, width - 3, color, stripe);
        if (first) waitFrame(65);
    }
    std::cout << "\033[49m";
}

void cabinetLights(int frame, bool first) {
    std::cout << "\033[49m";
    for (int row = -4; row < height; ++row) {
        const char* sideColor = light(frame, row + 5, blue);
        put(row, -3, sideColor, "█");
        std::cout << light(frame, row + 7, cyan) << "▌" << shade << "█";
        put(row, width, shade, "█");
        std::cout << sideColor << "▐█";
    }
    marquee(frame, first);

    // Перерисовываем только края панели, чтобы сохранить кнопки и баланс.
    for (int i = 1; i < 5; ++i) {
        const int side = 3 + 2 * i;
        const int row = height + i - 1;
        put(row, -side, light(frame, row + 5, cyan), "▄█");
        if (frame < 0) {
            std::cout << panel << string(width + 2 * (side - 2), ' ') << "\033[49m";
        }
        put(row, width + side - 2, light(frame, row + 5, blue), "█▄");
    }
    std::cout << front;
    put(bottom, 2 - edge, light(frame, 23, blue), "≡ ≡ ≡ ≡");
    center(bottom, light(frame, 24, red), "━━━");
    std::cout << glass;
}

void start(int columns, int rows) {
    // Полный корпус занимает 71 × 24. На последней строке остаётся место для курсора.
    left = (columns - width) / 2;
    top = (rows - 24) / 2 + 5;
    std::cout << "\033[0m\033[?25l\033[2J";
    put(bottom, -edge, front, string(width + 2 * edge, ' '));
    center(bottom, shade, "▐███████▌");
    cabinetLights(-1, true);
}

// Счётчик фишек занимает нижний правый угол корпуса на всех экранах.
void showBalance(Chips balance) {
    const string amount = to_string(balance);
    const int right = width + edge - 1;
    const int length = static_cast<int>(amount.size());
    const int digits = length < 6 ? 6 : length;
    // Освобождаем место под 19 цифр Chips, знак доллара и отступы.
    put(bottom, right - 23, front, string(23, ' '));
    std::cout << glass;
    put(bottom, right - digits - 4, gold, "\033[7m $ \033[27m");
    std::cout << glass << mint << string(digits - length, ' ') << amount << ' ';
}

void clear(Chips balance) {
    std::cout << "\033[?25l";
    showBalance(balance);
    // Между играми оставляем вывеску и боковины на месте.
    static const string blank(width, ' ');
    std::cout << panel;
    for (int row = height; row < bottom; ++row) put(row, 0, "", blank);
    std::cout << glass;
    for (int row = 0; row < height; ++row) put(row, 0, "", blank);
}

void button(int x, const string& key, const string& label, int row) {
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
void choices(const string& first, const string& second) {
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

void menuButton(int row) {
    button((width - 10) / 2, "0", "В меню", row);
}

string signedChips(Chips chips) {
    return (chips > 0 ? "+" : "") + to_string(chips);
}

}  // namespace cabinet
