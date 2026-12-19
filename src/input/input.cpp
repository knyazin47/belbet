#include "input/input.h"  // Команды меню и ввод ставки.

#include <windows.h>  // Размер окна, кодировка и режим вывода консоли Windows.
#include <conio.h>    // Чтение клавиши через _getwch без автоматического эха.
#include <cwchar>     // Признак конца ввода WEOF.
#include <iostream>   // Печать вводимых символов и подсказок.
#include <stdexcept>  // Ошибки преобразования строки в число через stoll.

namespace input {

static HANDLE screen;
static DWORD previousMode;
static UINT previousPage;

// Служебные клавиши Windows возвращают два кода. Оба пропускаем.
static int key() {
    while (true) {
        const int ch = _getwch();
        if (ch == 0 || ch == 224) {
            _getwch();
            continue;
        }
        if (ch == 3 || ch == 26 || ch == WEOF) return -1;
        return ch;
    }
}

void close() {
    std::cout << "\033[0m\033[?25h" << std::flush;
    SetConsoleMode(screen, previousMode);
    SetConsoleOutputCP(previousPage);
}

bool open(int& columns, int& rows) {
    screen = GetStdHandle(STD_OUTPUT_HANDLE);
    previousPage = GetConsoleOutputCP();
    DWORD inputMode;
    if (!GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &inputMode)
        || !GetConsoleMode(screen, &previousMode)
        || !SetConsoleMode(screen, previousMode | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) {
        std::cerr << "Open Belbet in Windows Terminal.\n";
        return false;
    }
    if (!SetConsoleOutputCP(CP_UTF8)) {
        SetConsoleMode(screen, previousMode);
        return false;
    }

    // Размер нужен только при запуске. Оставляем по клетке для переноса и выхода.
    while (true) {
        CONSOLE_SCREEN_BUFFER_INFO info{};
        if (!GetConsoleScreenBufferInfo(screen, &info)) break;
        columns = info.srWindow.Right - info.srWindow.Left + 1;
        rows = info.srWindow.Bottom - info.srWindow.Top + 1;
        if (columns >= 72 && rows >= 25) return true;
        std::cout << "Разверните окно до 72 × 25 или больше. Enter — проверить, 0 — выход.\n" << std::flush;
        const int ch = key();
        if (ch < 0 || ch == '0') break;
    }
    close();
    return false;
}

int choice(int maximum) {
    std::cout.flush();
    while (true) {
        const int ch = key();
        if (ch < 0) return -1;
        if (ch >= '0' && ch <= '0' + maximum) return ch - '0';
    }
}

void discardKeys() {
    // Клавиши, нажатые во время анимации, не должны запускать повтор.
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
}

bool readAmount(Chips& amount, std::string& error) {
    error.clear();
    std::string line;
    constexpr std::size_t limit = 20;
    int extra = 0;
    while (true) {
        const int ch = key();
        if (ch < 0) return false;
        if (ch == '\r') break;
        if (ch == '\b') {
            if (extra > 0) {
                --extra;
            } else if (!line.empty()) {
                line.pop_back();
                std::cout << "\b \b" << std::flush;
            }
        } else if (ch >= ' ') {
            // За краем поля ничего не печатаем. Длинную строку нельзя принять по её началу.
            if (line.size() == limit) {
                ++extra;
            } else {
                const char symbol = ch <= 126 ? static_cast<char>(ch) : '?';
                line += symbol;
                std::cout << symbol << std::flush;
            }
        }
    }

    if (extra > 0) {
        error = "Слишком длинная ставка.";
        return true;
    }
    try {
        std::size_t end;
        const Chips value = std::stoll(line, &end);
        if (line.find_first_not_of(' ', end) == std::string::npos) {
            amount = value;
        } else {
            error = "Введите целое число.";
        }
    } catch (const std::invalid_argument&) {
        error = "Введите целое число.";
    } catch (const std::out_of_range&) {
        error = "Число слишком большое.";
    }
    return true;
}

}  // namespace input
