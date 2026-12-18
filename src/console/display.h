#pragma once

#include "common/types.h"  // Типы баланса, режима игры и результата раунда.

#include <iosfwd>  // Объявление ostream для параметров функций вывода.

class Session;

void printMenu(Chips balance, std::ostream& out);
void printRules(GameMode mode, std::ostream& out);
void printRound(const RoundResult& round, std::ostream& out);
void printSessionReport(const Session& session, Chips balance, std::ostream& out);
