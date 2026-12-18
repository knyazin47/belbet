#include "console/terminal.h"

#include <iostream>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <sys/ioctl.h>
#include <termios.h>
#include <unistd.h>
#endif

namespace terminal {

static bool keyboard = false;
static bool colors = false;

#ifdef _WIN32
static UINT inputPage, outputPage;
static DWORD outputMode;
static HANDLE screen;
#else
static termios original{};
#endif

void open() {
#ifdef _WIN32
    inputPage = GetConsoleCP();
    outputPage = GetConsoleOutputCP();
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    screen = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD inputMode = 0;
    keyboard = GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &inputMode)
        && GetConsoleMode(screen, &outputMode);
    colors = keyboard && SetConsoleMode(screen, outputMode | ENABLE_PROCESSED_OUTPUT
                                                          | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    keyboard = isatty(STDOUT_FILENO) && tcgetattr(STDIN_FILENO, &original) == 0;
    colors = keyboard;
#endif
}

void close() {
    if (colors) {
        std::cout << "\033[0m\033[?25h" << std::flush;
    }
#ifdef _WIN32
    if (colors) {
        SetConsoleMode(screen, outputMode);
    }
    SetConsoleCP(inputPage);
    SetConsoleOutputCP(outputPage);
#endif
}

bool interactive() {
    return keyboard;
}

// Перед каждым экраном заново измеряем окно. В маленьком окне оставляем простой текст.
bool fitScreen(int width, int height, int& left, int& top) {
    if (!colors) {
        return false;
    }
#ifdef _WIN32
    CONSOLE_SCREEN_BUFFER_INFO info{};
    if (!GetConsoleScreenBufferInfo(screen, &info)) {
        return false;
    }
    const int columns = info.srWindow.Right - info.srWindow.Left + 1;
    const int rows = info.srWindow.Bottom - info.srWindow.Top + 1;
#else
    winsize size{};
    if (ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) != 0) {
        return false;
    }
    const int columns = size.ws_col;
    const int rows = size.ws_row;
#endif
    left = (columns - width) / 2;
    top = (rows - height) / 2;
    static bool wasFull = false;
    const bool fits = columns > width && rows > height;
    if (wasFull && !fits) {
        std::cout << "\033[0m\033[?25h\033[2J\033[H";
    }
    wasFull = fits;
    return fits;
}

#ifndef _WIN32
static bool singleKeyMode() {
    termios single = original;
    single.c_lflag &= ~(ICANON | ECHO | ISIG);
    single.c_cc[VMIN] = 1;
    single.c_cc[VTIME] = 0;
    return tcsetattr(STDIN_FILENO, TCSANOW, &single) == 0;
}
#endif

void beginAnimation() {
#ifndef _WIN32
    singleKeyMode();
#endif
}

// Нажатия во время броска или вращения не должны запускать ещё один раунд.
void endAnimation() {
#ifdef _WIN32
    FlushConsoleInputBuffer(GetStdHandle(STD_INPUT_HANDLE));
#else
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
#endif
}

// Команды занимают одну клавишу. Для многозначной ставки остаётся обычный getline.
int readDigit() {
    std::cout.flush();
#ifndef _WIN32
    bool escape = false;
    bool sequence = false;
#endif
    while (true) {
#ifdef _WIN32
        const int key = _getwch();
        if (key == 0 || key == 224) {
            _getwch();  // У стрелок и функциональных клавиш есть второй код.
            continue;
        }
#else
        if (!singleKeyMode()) return -1;
        unsigned char byte = 0;
        const int key = read(STDIN_FILENO, &byte, 1) == 1 ? byte : -1;
        tcsetattr(STDIN_FILENO, TCSANOW, &original);
        // Пропускаем всю управляющую последовательность, включая цифровые коды.
        if (key == 27) {
            escape = true;
            continue;
        }
        if (escape) {
            escape = false;
            sequence = key == '[' || key == 'O';
            if (sequence) {
                continue;
            }
        }
        if (sequence && key >= ' ') {
            sequence = key < '@';
            continue;
        }
#endif
        if (key < 0 || key == 3 || key == 4 || key == 26) {
            return -1;
        }
        if (key >= '0' && key <= '9') {
            return key - '0';
        }
    }
}

}  // namespace terminal
