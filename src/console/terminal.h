#pragma once

// Настройки окна и клавиатуры не зависят от правил игры.
namespace terminal {
    void open();
    void close();
    bool interactive();
    bool windowSize(int& columns, int& rows);
    void beginAnimation();
    void endAnimation();
    int readDigit();
}
