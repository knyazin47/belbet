#include "console/console.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <iostream>
#include <random>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/ioctl.h>
#include <unistd.h>
#endif

int main() {
    // В узком окне кадр переносится на несколько строк. Там оставляем обычный вывод.
#ifdef _WIN32
    // Сохраняем настройки окна, чтобы вернуть их после игры.
    const UINT inputPage = GetConsoleCP();
    const UINT outputPage = GetConsoleOutputCP();
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    CONSOLE_SCREEN_BUFFER_INFO info{};
    HANDLE screen = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD inputMode = 0;
    DWORD outputMode = 0;
    const bool interactive = GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &inputMode)
        && GetConsoleMode(screen, &outputMode)
        && GetConsoleScreenBufferInfo(screen, &info)
        && info.srWindow.Right - info.srWindow.Left + 1 >= 60
        && SetConsoleMode(screen, outputMode | ENABLE_PROCESSED_OUTPUT | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#else
    winsize size{};
    const bool interactive = isatty(STDIN_FILENO) && isatty(STDOUT_FILENO)
        && ioctl(STDOUT_FILENO, TIOCGWINSZ, &size) == 0 && size.ws_col >= 60;
#endif
    if (interactive) {
        enableEffects();
    }

    Wallet wallet;
    Session session;
    // Обе игры используют один генератор на протяжении всей программы.
    std::random_device seed;
    std::mt19937 rng(seed());
    const int result = runConsole(std::cin, std::cout, wallet, session, rng);

#ifdef _WIN32
    std::cout.flush();
    if (interactive) {
        SetConsoleMode(screen, outputMode);
    }
    SetConsoleCP(inputPage);
    SetConsoleOutputCP(outputPage);
#endif
    return result;
}
