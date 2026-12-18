#include "tests.h"

#include <cstdlib>
#include <iostream>

void check(bool passed, const char* message) {
    if (!passed) {
        std::cerr << "FAIL: " << message << '\n';
        std::exit(1);
    }
}

int main() {
    // К общей игре переходим после проверки каждого модуля в отдельности.
    testRoulette777();
    testWallet();
    testDice();
    testSession();
    testIntegration();
    testConsole();

    std::cout << "T-01 to T-09: all automated checks passed.\n";
    return 0;
}
