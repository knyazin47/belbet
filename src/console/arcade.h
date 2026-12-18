#pragma once

#include "common/types.h"  // Баланс, режим игры, прогноз и результат раунда.

#include <string>  // Текст подсказок и ошибок на экране.

class Session;

namespace arcade {
    bool available();
    void menu(Chips balance, bool first, const std::string& message);
    void rules(Chips balance);
    void chooseDice(Chips balance);
    void stake(GameMode mode, DicePrediction prediction, Chips balance, const std::string& error);
    void animate(const GameOutcome& game, RoundNumber number, Chips stake, Chips balance);
    void result(const RoundResult& round);
    inline constexpr int pageSize = 6;
    void reports(const Session& session, Chips balance);
    void history(const Session& session, Chips balance, int page);
    void statistics(const Session& session, Chips balance, bool final);
}
