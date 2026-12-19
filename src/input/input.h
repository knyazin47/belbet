#pragma once

#include "common/types.h"  // Тип Chips для прочитанной ставки.

#include <string>  // Сообщение об ошибке ввода.

namespace input {
    bool open(int& columns, int& rows);
    void close();
    int choice(int maximum);
    bool readAmount(Chips& amount, std::string& error);
    void discardKeys();
}
