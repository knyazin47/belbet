#include "cabinet/cabinet.h"  // Размещение автомата по центру окна.
#include "console/console.h"  // Запуск игрового меню.
#include "input/input.h"      // Подготовка и восстановление консоли Windows.

int main() {
    int columns, rows;
    if (!input::open(columns, rows)) return 1;

    cabinet::start(columns, rows);
    runConsole();

    input::close();
    return 0;
}
