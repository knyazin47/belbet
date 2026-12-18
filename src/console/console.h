#pragma once

#include "console/display.h"  // Общие типы, объявления потоков и функции текстового вывода.

#include <random>  // Тип генератора mt19937 в параметрах runConsole.
#include <string>  // Строка, из которой tryParseNumber читает число.

class Wallet;

bool tryParseNumber(const std::string& line, Chips& out);

// Через потоки можно передать как команды с клавиатуры, так и готовый тест.
int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng);
