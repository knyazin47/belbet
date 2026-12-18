#include "console/console.h"
#include "session/session.h"
#include "wallet/wallet.h"
#include <iostream>
#include <random>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    // Проект собирается с /utf-8. Используем ту же кодировку в консоли.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif

    Wallet wallet;
    Session session;
    // Генератор создаём один раз и передаём обеим играм по ссылке.
    std::random_device seed;
    std::mt19937 rng(seed());
    return runConsole(std::cin, std::cout, wallet, session, rng);
}
