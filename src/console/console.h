#pragma once

#include "console/display.h"

#include <random>
#include <string>

class Wallet;

bool tryParseNumber(const std::string& line, Chips& out);

// Через потоки можно передать как команды с клавиатуры, так и готовый тест.
int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng);
