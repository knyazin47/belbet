#include "console/console.h"   // Запуск главного меню через runConsole.
#include "console/terminal.h"  // Настройка консоли при старте и восстановление при выходе.
#include "session/session.h"   // Общая история раундов и статистика игрока.
#include "wallet/wallet.h"     // Кошелёк с начальным балансом.

#include <iostream>  // Стандартные потоки ввода и вывода игры.
#include <random>    // Начальное значение и общий генератор случайных чисел.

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
