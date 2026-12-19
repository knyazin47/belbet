#pragma once

#include "common/types.h"  // Баланс для нижнего счётчика.

class Session;

namespace reports {
    bool browse(const Session& session, Chips balance);
    void finalScreen(const Session& session, Chips balance, bool waitForExit);
}
