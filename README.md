# Belbet

Групповой проект по ОПИ команды «Грязнульки» из группы 6 ПИ, подгруппа 1.

Belbet — консольное казино на C++ с виртуальными фишками. Игрок выбирает рулетку «777» или кости, делает ставку и может посмотреть баланс и историю раундов.

## Быстрый старт

[Мои задачи](https://github.com/users/knyazin47/projects/4/views/2) · [Доска](https://github.com/users/knyazin47/projects/4/views/1) · [Docmost](https://belbet.hmara.by/s/belbet) · [Как работать над задачей](docs/team.md)

**Показ 19 декабря 2026 года.** [Спринт 1 · 12–16 декабря](https://github.com/users/knyazin47/projects/4/views/3) · [Спринт 2 · 17–19 декабря](https://github.com/users/knyazin47/projects/4/views/4)

Для игры нужна консоль Windows с поддержкой цвета и UTF-8. Разверните окно перед игрой, минимум 72 столбца и 25 строк. Автомат центрируется при запуске.

Откройте [Belbet.sln](Belbet.sln) в Visual Studio с компонентами C++. Выберите `Debug | x64`, соберите игру клавишами **Ctrl+Shift+B** и запустите её через **Ctrl+F5**. После сборки в режиме `Release | x64` игру можно открыть двойным щелчком по `build\x64\Release\Belbet.exe`. [Инструкция для Windows](docs/visual-studio.md)

В меню нажмите цифру без Enter. Сумму ставки подтвердите клавишей Enter. После раунда нажмите `1`, чтобы повторить ставку, `2`, чтобы изменить её, или `0`, чтобы вернуться в меню. В главном меню нажмите `0`, чтобы посмотреть итоги сессии. Нажмите `0` ещё раз, чтобы завершить игру.

Код и технические требования храним в этом репозитории. Документацию к защите готовим вместе в Docmost. [Настройка сервера Wiki](deploy/docmost/README.md) отделена от сборки игры.

## Команда и зоны ответственности

**Скрам-мастер — Сергей Киман.** Он координирует подготовку к защите, представляет команду и проект, объясняет, как планировали и проверяли работу.

| Участник | GitHub | Модули и задачи |
| --- | --- | --- |
| Киман Сергей Олегович | [knyazin47](https://github.com/knyazin47) | [Рулетка «777»](docs/modules/roulette777.md), [игровые экраны и анимация](docs/modules/game.md) |
| Легких Максим Витальевич | [realDerevensh1na715](https://github.com/realDerevensh1na715) | [Кошелёк](docs/modules/wallet.md), [ввод Windows](docs/modules/input.md) |
| Слабодчиков Пётр Владимирович | [qwertufif](https://github.com/qwertufif) | [Сессия и учёт раундов](docs/modules/session.md), [отчёты и статистика](docs/modules/reports.md) |
| Павильчук Илья Владимирович | [streng228](https://github.com/streng228) | [Кости](docs/modules/dice.md), [корпус автомата](docs/modules/cabinet.md) |
| Яхимович Алексей Александрович | [BishopFly](https://github.com/BishopFly) | [Управление игрой](docs/modules/console.md), [main.cpp](src/main.cpp), [общие типы](src/common/types.h) и [сборка](docs/visual-studio.md) |

## Документация

[Черновик отчёта](docs/report.html) можно скачать через **Download raw file** и открыть без интернета. В него встроены схема проекта, варианты использования и блок-схема каждого модуля. [Документы команды в Docmost](https://belbet.hmara.by/s/belbet/p/ZqmSPt1m0o)

- [Карта модулей и причины изменений](docs/specification.md)
- [Общие типы и порядок расчёта раунда](docs/contracts/types.md)
- [План Release1 и требования ОПИ](docs/opi.md)
- [Сценарии, результаты проверок и исправленные ошибки](docs/testing.md)
- [Материалы курса](docs/materials/README.md)
