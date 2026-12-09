# Кошелёк

Ответственный — Легких Максим Витальевич (`realDerevensh1na715`). Рабочие файлы — `src/wallet/wallet.h` и `src/wallet/wallet.cpp`.

Заголовок подключает `"common/types.h"`. Здесь объявляются общие для кошелька и консоли лимиты. Внутреннее поле баланса хранится в закрытой части класса.

```cpp
inline constexpr Chips kStartingBalance = 100;
inline constexpr Chips kMinStake = 10;
inline constexpr Chips kMaxStake = 1000;

enum class WalletStatus {
    Ok, StakeOutOfRange, InsufficientFunds, InvalidPayout, BalanceOverflow
};

class Wallet {
public:
    Wallet();
    Chips balance() const;
    bool canPlay() const;
    WalletStatus checkStake(Chips stake) const;
    WalletStatus settleRound(Chips stake, Chips payout);
    void reset();
    // В закрытой части класса хранится баланс типа Chips.
};
```

| Функция | Требование |
| --- | --- |
| `Wallet()` | Создаёт кошелёк со значением `kStartingBalance`. |
| `balance` | Возвращает текущий баланс. |
| `canPlay` | Возвращает `true`, если баланс не меньше `kMinStake`. |
| `checkStake` | Возвращает `StakeOutOfRange` вне включительного диапазона `kMinStake`–`kMaxStake`, иначе `InsufficientFunds`, если ставка больше баланса, иначе `Ok`. Баланс сохраняется. |
| `settleRound` | Сначала повторяет `checkStake` и сразу возвращает его статус при отказе. После `Ok` возвращает `InvalidPayout` при отрицательной выплате и `BalanceOverflow`, если итог не помещается в `Chips`. При успехе сохраняет `balanceBefore - stake + payout` и возвращает `Ok`. При любом отказе сохраняет прежний баланс. |
| `reset` | Устанавливает баланс в `kStartingBalance`. |

Проверку переполнения выполняют до сложения. После успешной проверки ставки остаток `balanceBefore - stake` неотрицателен. Сравните выплату с разницей между максимумом `Chips` и этим остатком.

**Граница модуля.** Кошелёк принимает числовые значения и возвращает статус. Консоль переводит статус в сообщение для игрока.

**Готово, когда** на свежем кошельке ставки 9 и 1001 отклоняются по диапазону, 101 — по балансу, а 100 проходит. Проверьте также сохранение баланса при ошибке, выигрыш, возврат, проигрыш до нуля, защиту от переполнения и сброс до 100.

[Общий контракт](../contracts/types.md) · [Карта проекта](../specification.md)
