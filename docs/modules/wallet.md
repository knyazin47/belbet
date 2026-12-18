# Кошелёк

Ответственный — Легких Максим Витальевич (`realDerevensh1na715`). Рабочие файлы — `src/wallet/wallet.h` и `src/wallet/wallet.cpp`.

Заголовок подключает `"common/types.h"`. Здесь объявляются общие для кошелька и консоли лимиты. Внутреннее поле баланса хранится в закрытой части класса.

```cpp
inline constexpr Chips kStartingBalance = 100;
inline constexpr Chips kMinStake = 10;
inline constexpr Chips kMaxStake = 1000;

enum class WalletStatus {
    Ok, StakeOutOfRange, InsufficientFunds, InvalidPayout, BalanceOverflow, InvalidRoundState
};

class Wallet {
public:
    Wallet();
    Chips balance() const;
    bool canPlay() const;
    WalletStatus checkStake(Chips stake) const;
    WalletStatus beginRound(Chips stake);
    WalletStatus finishRound(Chips payout);
    WalletStatus settleRound(Chips stake, Chips payout);
    void reset();
    // В закрытой части хранятся баланс и ставка текущего раунда.
};
```

| Функция | Требование |
| --- | --- |
| `Wallet()` | Создаёт кошелёк со значением `kStartingBalance`. |
| `balance` | Возвращает текущий баланс. |
| `canPlay` | Возвращает `true`, если нет открытого раунда и баланс не меньше `kMinStake`. |
| `checkStake` | Возвращает `InvalidRoundState` во время раунда, `StakeOutOfRange` вне диапазона от `kMinStake` до `kMaxStake` включительно, `InsufficientFunds` при нехватке фишек или `Ok`. Баланс сохраняется. |
| `beginRound` | Вызывает `checkStake`. При успехе запоминает ставку и списывает её с баланса. |
| `finishRound` | Зачисляет выплату и закрывает раунд. При отрицательной выплате (`InvalidPayout`) или переполнении (`BalanceOverflow`) возвращает исходную ставку. Без открытого раунда возвращает `InvalidRoundState` и сохраняет баланс. |
| `settleRound` | Выполняет `beginRound` и при успехе сразу вызывает `finishRound`. Подходит для расчёта с уже известной выплатой. |
| `reset` | Устанавливает баланс в `kStartingBalance` и обнуляет текущую ставку. |

Проверку переполнения выполняют до сложения. После успешной проверки ставки остаток `balanceBefore - stake` неотрицателен. Сравните выплату с разницей между максимумом `Chips` и этим остатком.

**Граница модуля.** Кошелёк принимает числовые значения и возвращает статус. Консоль переводит статус в сообщение для игрока.

**Готово, когда** на свежем кошельке ставки 9 и 1001 отклоняются по диапазону, 101 — по балансу, а 100 проходит. Проверьте также сохранение баланса при ошибке, выигрыш, возврат, проигрыш до нуля, защиту от переполнения и сброс до 100.

[Общий контракт](../contracts/types.md) · [Карта проекта](../specification.md)
