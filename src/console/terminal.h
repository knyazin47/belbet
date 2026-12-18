#pragma once

// Настройки окна и клавиатуры не зависят от правил игры.
namespace terminal {
    void open();
    void close();
    bool interactive();
    bool fitScreen(int width, int height, int& left, int& top);
    void beginAnimation();
    void endAnimation();
    int readDigit();
}
