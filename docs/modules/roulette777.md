# Рулетка «777»

Ответственный — knyazin47. Рабочие файлы — `src/roulette777/roulette777.h` и `src/roulette777/roulette777.cpp`.

Заголовок подключает `"common/types.h"` и `<random>`. Константы выплат доступны консоли для вывода правил.

```cpp
inline constexpr Chips k777JackpotMultiplier = 5;
inline constexpr Chips k777TripleMultiplier = 3;
inline constexpr Chips k777PairMultiplier = 1;

GameOutcome play777(Chips stake, std::mt19937& rng);
GameOutcome evaluate777(Chips stake, int first, int second, int third);
```

| Функция | Требование |
| --- | --- |
| `play777` | Получает проверенную ставку и генератор. Независимо выбирает три равновероятных символа из одномерного массива `{1, 2, 3, 7}`. Передаёт их в `evaluate777` и возвращает её результат. |
| `evaluate777` | Получает проверенную ставку и три допустимых символа. Записывает режим `Roulette777`, символы в порядке барабанов и прогноз `NotApplicable`. Рассчитывает выплату по первой подходящей строке таблицы. При тех же аргументах всегда возвращает те же значения. |

| Комбинация | Выплата | Пример при ставке 10 |
| --- | --- | ---: |
| `7 7 7` | Ставка × `k777JackpotMultiplier` | 50 |
| Другая тройка одинаковых | Ставка × `k777TripleMultiplier` | 30 |
| Ровно два одинаковых в любых позициях | Ставка × `k777PairMultiplier` | 10 |
| Три разных | 0 | 0 |

**Граница модуля.** Результат возвращается через `GameOutcome`. Консоль печатает барабаны и объявляет джекпот, кошелёк применяет выплату.

## Диаграмма вариантов использования

```mermaid
flowchart LR
    Console["Консоль"]
    Test["Модульный тест"]

    subgraph Module["Рулетка «777»"]
        Spin(["Вращать барабаны"])
        Evaluate(["Рассчитать выплату по символам"])
        Spin -. включает .-> Evaluate
    end

    Console --- Spin
    Test --- Evaluate
```

## Блок-схема раунда

```mermaid
flowchart TD
    Start(["Начало"]) --> Draw["Выбрать три символа"]
    Draw --> Triple{"Все три одинаковые?"}
    Triple -- Да --> Seven{"Символ равен 7?"}
    Seven -- Да --> Jackpot["Выплата 5 × ставка"]
    Seven -- Нет --> Regular["Выплата 3 × ставка"]
    Triple -- Нет --> Pair{"Есть два одинаковых?"}
    Pair -- Да --> Refund["Возврат ставки"]
    Pair -- Нет --> Loss["Выплата 0"]
    Jackpot --> Result(["Вернуть GameOutcome"])
    Regular --> Result
    Refund --> Result
    Loss --> Result
```

## Как проверить модуль

Проверка T-01 охватывает все 64 комбинации при ставке 10.

[Результат T-01](../testing.md).

[Общий контракт](../contracts/types.md) · [Карта проекта](../specification.md)
