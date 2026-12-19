#pragma once

#include "common/types.h"  // Режим и готовый исход для анимации.

namespace animation {
    const char* digit(int value, int row);
    void drawTable(GameMode mode);
    void play(const GameOutcome& outcome);
    void celebrateJackpot();
}
