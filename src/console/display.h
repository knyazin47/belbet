#pragma once

#include "common/types.h"

#include <iosfwd>

class Session;

// Эффекты включаем только при запуске в настоящей консоли.
void enableEffects();
void startScreen(std::ostream& out);
void printWelcome(std::ostream& out);
void printMenu(Chips balance, std::ostream& out);
void printRules(GameMode mode, std::ostream& out);
void printRound(const RoundResult& round, std::ostream& out);
void printSessionReport(const Session& session, Chips balance, std::ostream& out);
