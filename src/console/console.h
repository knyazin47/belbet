#pragma once

#include "common/types.h"
#include <iosfwd>
#include <random>
#include <string>

class Wallet;
class Session;

bool tryParseNumber(const std::string& line, Chips& out);
void printMenu(Chips balance, std::ostream& out);
void printRound(const RoundResult& round, std::ostream& out);
void printSessionReport(const Session& session, Chips balance, std::ostream& out);
int runConsole(std::istream& in, std::ostream& out, Wallet& wallet,
               Session& session, std::mt19937& rng);
