#pragma once

#include "common/types.h"  // Режим, прогноз, ставка и исход раунда.

#include <string>  // Сообщения меню и ошибки ввода ставки.

namespace game {
    void menu(Chips balance, bool first, const std::string& message);
    void rules(Chips balance);
    void chooseDice(Chips balance);
    void stake(GameMode mode, DicePrediction prediction, Chips balance, const std::string& error);
    void animate(const GameOutcome& outcome, RoundNumber number, Chips stake, Chips balance);
    void result(const RoundResult& round);
}
