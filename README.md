# Belbet

Групповой проект по ОПИ команды «Грязнульки» из группы 6 ПИ, подгруппа 1.

Belbet — консольное казино на C++ с виртуальными фишками. Игрок выбирает рулетку «777» или кости, делает ставку и может посмотреть баланс и историю раундов.

## Release1

**19 декабря 2026 года команда показала работающую игру на лекции.** Девять модулей собраны в одном решении. Проверки пройдены в Windows 11 и Visual Studio 2026. Оба спринта завершены. [Итоги демонстрации](https://github.com/knyazin47/belbet/issues/10) и [отчёт](docs/report.html) доступны без входа в Docmost.

| Раздел | Что в нём посмотреть |
| --- | --- |
| [Требования и план](docs/opi.md) | Десять пользовательских историй, критерии приёмки и итоги [первого](https://github.com/knyazin47/belbet/milestone/1?closed=1) и [второго](https://github.com/knyazin47/belbet/milestone/2?closed=1) спринтов. |
| [Устройство программы](docs/specification.md) | Почему из пяти модулей получилось девять, как проходит раунд и [какие данные передают функции](docs/contracts/types.md). |
| [Работа команды](docs/team.md) | Кто открыл запросы на слияние, в какие ветки попали изменения и где посмотреть коммиты. |
| [Проверки и исправления](docs/testing.md) | Контрольные примеры, результаты [прогона на Windows](https://github.com/knyazin47/belbet/issues/9). |
| [Баг-репорты](docs/bugs/README.md) | Восемь исправленных ошибок. Примеры с [переполнением ставки](docs/bugs/BR-04.md) и [подключением консоли](docs/bugs/BR-08.md). |

В [истории B-08](docs/modules/input.md) игрок вводит ставку целым числом. Ошибка [№ 18](https://github.com/knyazin47/belbet/issues/18) мешала отличить буквы от слишком большого числа. В [PR № 19](https://github.com/knyazin47/belbet/pull/19) эти случаи разделили. В [T-10](docs/testing.md#ручные-сценарии-для-windows) указано, как повторить проверку.

## Быстрый старт

Для игры нужна консоль Windows с поддержкой цвета и UTF-8. Разверните окно перед игрой, минимум 72 столбца и 25 строк. Автомат центрируется при запуске.

Откройте [Belbet.sln](Belbet.sln) в Visual Studio с компонентами C++. Выберите `Debug | x64`, соберите игру клавишами **Ctrl+Shift+B** и запустите её через **Ctrl+F5**. После сборки в режиме `Release | x64` игру можно открыть двойным щелчком по `build\x64\Release\Belbet.exe`. [Инструкция для Windows](docs/visual-studio.md)

В меню нажмите цифру без Enter. Сумму ставки подтвердите клавишей Enter. После раунда нажмите `1`, чтобы повторить ставку, `2`, чтобы изменить её, или `0`, чтобы вернуться в меню. В главном меню нажмите `0`, чтобы посмотреть итоги сессии. Нажмите `0` ещё раз, чтобы завершить игру.

## Команда и зоны ответственности

**Скрам-мастер — knyazin47.** Он координировал подготовку к показу. В таблице указаны ответственные за итоговые модули. В карточке каждого модуля есть ссылки на код, диаграмма вариантов использования, блок-схема и примеры проверок.

| GitHub | Модули и задачи |
| --- | --- |
| [knyazin47](https://github.com/knyazin47) | [Рулетка «777»](docs/modules/roulette777.md), [игровые экраны и анимация](docs/modules/game.md) |
| [realDerevensh1na715](https://github.com/realDerevensh1na715) | [Кошелёк](docs/modules/wallet.md), [ввод Windows](docs/modules/input.md) |
| [qwertufif](https://github.com/qwertufif) | [Сессия и учёт раундов](docs/modules/session.md), [отчёты и статистика](docs/modules/reports.md) |
| [streng228](https://github.com/streng228) | [Кости](docs/modules/dice.md), [корпус автомата](docs/modules/cabinet.md) |
| [BishopFly](https://github.com/BishopFly) | [Управление игрой](docs/modules/console.md), [main.cpp](src/main.cpp), [общие типы](src/common/types.h) и [сборка](docs/visual-studio.md) |

## Отчёт и рабочие материалы

[Отчёт по лабораторной № 12](docs/report.html) можно открыть без интернета. На странице файла выберите **Download raw file** и откройте скачанный HTML в браузере. Внутри 20 схем. [Связь с материалами курса](docs/materials/README.md).

[Доска GitHub Projects](https://github.com/users/knyazin47/projects/4/views/1) и [Docmost](https://belbet.hmara.by/s/belbet/p/ZqmSPt1m0o) доступны участникам с правами доступа. Для просмотра документации в этом репозитории вход не требуется.
