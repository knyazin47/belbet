# Кости

Ответственный — Павильчук Илья Владимирович (`streng228`). Рабочие файлы — `src/dice/dice.h` и `src/dice/dice.cpp`.

Заголовок подключает `"common/types.h"` и `<random>`. Множитель победы доступен консоли для вывода правил.

```cpp
inline constexpr Chips kDiceWinMultiplier = 2;

GameOutcome playDiceDuel(Chips stake, std::mt19937& rng);
GameOutcome evaluateDiceDuel(Chips stake, int playerDie, int dealerDie);
GameOutcome playDiceOverUnder(Chips stake, DicePrediction prediction, std::mt19937& rng);
GameOutcome evaluateDiceOverUnder(Chips stake, DicePrediction prediction, int first, int second);
```

| Функция | Требование |
| --- | --- |
| `playDiceDuel` | Генерирует два независимых равновероятных значения от 1 до 6. Первое — кубик игрока, второе — дилера. Возвращает результат `evaluateDiceDuel`. |
| `evaluateDiceDuel` | Выставляет режим `DiceDuel` и прогноз `NotApplicable`. Игрок получает ставку × `kDiceWinMultiplier`, если его кубик больше. Равенство возвращает ставку, меньший кубик даёт выплату 0. |
| `playDiceOverUnder` | Получает прогноз `BelowSeven` или `AboveSeven` до броска. Генерирует два независимых равновероятных значения от 1 до 6 и возвращает результат `evaluateDiceOverUnder`. |
| `evaluateDiceOverUnder` | Выставляет режим `DiceOverUnder` и сохраняет прогноз. Сумма 7 возвращает ставку. Угаданный результат даёт ставку × `kDiceWinMultiplier`, ошибочный — 0. |

Все функции получают уже проверенную ставку, а `evaluate...` — значения кубиков от 1 до 6 включительно. Обе функции режима «выше или ниже» принимают только `BelowSeven` или `AboveSeven`. В обоих режимах `values[0]` и `values[1]` содержат броски, `values[2]` равен 0.

**Граница модуля.** Модуль возвращает исход и выплату. Прогноз запрашивает консоль, баланс ведёт кошелёк.

**Готово, когда** для дуэли проверены победа, ничья и поражение, а для режима «выше или ниже» проверены суммы 6, 7 и 8 при обоих прогнозах. При 7 оба прогноза должны давать возврат.

[Общий контракт](../contracts/types.md) · [Карта проекта](../specification.md)
