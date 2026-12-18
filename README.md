# Belbet

Групповой проект по ОПИ команды «Грязнульки» из группы 6 ПИ, подгруппа 1.

Belbet — консольное казино на C++ с виртуальными фишками. Игрок выбирает рулетку «777» или кости, делает ставку и может посмотреть баланс и историю раундов.

## Быстрый старт

[Мои задачи](https://github.com/users/knyazin47/projects/4/views/2) · [Доска](https://github.com/users/knyazin47/projects/4/views/1) · [Docmost](https://belbet.hmara.by/s/belbet) · [Как работать над задачей](docs/team.md)

**Показ 19 декабря 2026 года.** [Спринт 1 · 12–16 декабря](https://github.com/users/knyazin47/projects/4/views/3) · [Спринт 2 · 17–19 декабря](https://github.com/users/knyazin47/projects/4/views/4)

Откройте [Belbet.sln](Belbet.sln) в Visual Studio с компонентами C++. Выберите `Debug | x64`, соберите игру клавишами **Ctrl+Shift+B** и запустите её через **Ctrl+F5**. После сборки в режиме `Release | x64` игру можно открыть двойным щелчком по `build\x64\Release\Belbet.exe`. [Инструкция для Windows](docs/visual-studio.md)

Код и технические требования храним в этом репозитории. Документацию к защите готовим вместе в Docmost.

## Команда

| GitHub | Модуль |
| --- | --- |
| [knyazin47](https://github.com/knyazin47) | Рулетка «777» |
| [realDerevensh1na715](https://github.com/realDerevensh1na715) | Кошелёк |
| [qwertufif](https://github.com/qwertufif) | История и статистика |
| [streng228](https://github.com/streng228) | Кости |
| [BishopFly](https://github.com/BishopFly) | Меню, консоль и сборка |

**Скрам-мастер команды** — realDerevensh1na715.

## Документация

[Черновик отчёта от 16 декабря](docs/report.html) можно скачать через **Download raw file** и открыть в браузере без интернета. В него встроены общая диаграмма и по две схемы для «777» и сессии. Перед защитой обновите HTML по завершённым модулям, фактическим проверкам и итогам спринтов. [Редактируемая документация команды](https://belbet.hmara.by/s/belbet/p/ZqmSPt1m0o)

[Карта проекта](docs/specification.md) связывает участников, папки исходников и пять отдельных заданий с сигнатурами функций. [Общий контракт](docs/contracts/types.md) описывает `types.h` и обмен данными между модулями. Для хранения коллекций используются одномерные массивы фиксированной ёмкости.

[План Release1 и сверка с ОПИ](docs/opi.md) · [План тестирования](docs/testing.md) · [Материалы курса](docs/materials/README.md)

Все пять модулей собраны в одном приложении. [Ручная проверка игры](docs/testing.md) охватывает оба вида игр, просмотр истории, обработку ошибок и сброс сессии.
