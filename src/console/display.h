#pragma once

#include "common/types.h"

#include <iosfwd>

class Session;

void printMenu(Chips balance, std::ostream& out);
void printRules(GameMode mode, std::ostream& out);
void printRound(const RoundResult& round, std::ostream& out);
void printSessionReport(const Session& session, Chips balance, std::ostream& out);
