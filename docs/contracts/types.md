# Общий контракт раунда

Заголовок `src/common/types.h` используют все модули. В нём объявляются общие типы. Для коллекций в проекте используются одномерные массивы фиксированной ёмкости.

## Содержимое types.h

```cpp
#pragma once

using Chips = long long;
using RoundNumber = unsigned long long;

enum class GameMode { Roulette777 = 0, DiceDuel = 1, DiceOverUnder = 2 };
inline constexpr int kGameModeCount = 3;

enum class DicePrediction { BelowSeven, AboveSeven, NotApplicable };

struct GameOutcome {
    GameMode mode;
    Chips payout;
    int values[3];
    DicePrediction prediction;
};

struct RoundResult {
    RoundNumber number;
    Chips stake;
    Chips balanceBefore;
    Chips balanceAfter;
    GameOutcome outcome;
};
```

| Режим | `values[0]` | `values[1]` | `values[2]` | `prediction` |
| --- | --- | --- | --- | --- |
| `Roulette777` | Первый барабан | Второй барабан | Третий барабан | `NotApplicable` |
| `DiceDuel` | Кубик игрока | Кубик дилера | 0 | `NotApplicable` |
| `DiceOverUnder` | Первый кубик | Второй кубик | 0 | `BelowSeven` или `AboveSeven` |

`GameOutcome.payout` — неотрицательная выплата целыми фишками, включая возвращаемую часть ставки. Новый баланс равен `balanceBefore - stake + payout`. Выплата больше ставки означает выигрыш, равная ставке — возврат, меньшая — проигрыш. Эти правила использует и консоль, и статистика.

При ставке 10 и исходном балансе 100 выплата 20 даёт баланс 110, выплата 10 даёт 100, выплата 0 даёт 90.

## Кто передаёт поля

1. Консоль считывает игру, режим, ставку и прогноз, когда он нужен. `Wallet::checkStake` подтверждает диапазон и достаточность средств.
2. Консоль запоминает `balanceBefore`. Метод `Wallet::beginRound(stake)` проверяет и списывает ставку, в том числе при повторе. После успешного списания игра один раз выбирает исход и возвращает `GameOutcome`. Во время анимации игрок видит остаток фишек.
3. После остановки барабанов или кубиков консоль вызывает `Wallet::finishRound(outcome.payout)`. Кошелёк зачисляет полную выплату. При ошибке выплаты он возвращает ставку, и раунд в историю не попадает. При успехе консоль считывает `balanceAfter`.
4. Консоль собирает `RoundResult` с полем `number = 0` и передаёт его в `Session::record`. Сессия присваивает номер начиная с 1 и возвращает заполненную запись. Консоль выводит её игроку.

Кошелёк владеет балансом, сессия — историей. Значения `GameMode` от 0 до `kGameModeCount - 1` служат индексами для счётчиков режимов. При сбросе сессии консоль вызывает оба метода `reset`.

[Карта проекта](../specification.md)
