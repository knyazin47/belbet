#include "console/console.h"
#include "console/terminal.h"
#include "session/session.h"
#include "wallet/wallet.h"

#include <iostream>
#include <random>

int main() {
    terminal::open();
    Wallet wallet;
    Session session;

    // Обе игры используют один генератор на протяжении всей программы.
    std::random_device seed;
    std::mt19937 rng(seed());
    const int result = runConsole(std::cin, std::cout, wallet, session, rng);
    terminal::close();
    return result;
}
