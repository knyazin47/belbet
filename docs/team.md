# Как работать над Belbet

## Где посмотреть вклад участников

В [истории `main`](https://github.com/knyazin47/belbet/commits/main/) видны оба этапа работы. Сначала команда собрала игру, затем участники перенесли девять готовых модулей через отдельные PR. В таблице можно открыть каждый запрос и сам коммит участника.

| Участник | Первоначальная работа | Перенос готовых модулей в общую сборку |
| --- | --- | --- |
| knyazin47 | [№ 2 · «777»](https://github.com/knyazin47/belbet/pull/2), [№ 27 · разделение консоли](https://github.com/knyazin47/belbet/pull/27) | [№ 34 · «777»](https://github.com/knyazin47/belbet/pull/34) · [коммит](https://github.com/knyazin47/belbet/commit/f8bcf46dc44224200b130ed36f54f70b9b5c45c5), [№ 35 · экраны](https://github.com/knyazin47/belbet/pull/35) · [коммит](https://github.com/knyazin47/belbet/commit/fd0f60b9d29d21dffbe1f99b5319018f68dee1f2) |
| realDerevensh1na715 | [№ 1 · кошелёк и типы](https://github.com/knyazin47/belbet/pull/1) | [№ 37 · кошелёк](https://github.com/knyazin47/belbet/pull/37) · [коммит](https://github.com/knyazin47/belbet/commit/21609d9002d6f04476bb468da0dd8fe69899857b), [№ 38 · ввод](https://github.com/knyazin47/belbet/pull/38) · [коммит](https://github.com/knyazin47/belbet/commit/ab084862a04522370f675440ba9e595a9431b8ef) |
| qwertufif | [№ 13 · сессия](https://github.com/knyazin47/belbet/pull/13) | [№ 39 · сессия](https://github.com/knyazin47/belbet/pull/39) · [коммит](https://github.com/knyazin47/belbet/commit/87092065e2dde4c7e269ec5437953447fc56fbe9), [№ 40 · отчёты](https://github.com/knyazin47/belbet/pull/40) · [коммит](https://github.com/knyazin47/belbet/commit/10193af44e2712fd6747b5a1c05595dee61e7d3b) |
| streng228 | [№ 15 · кости](https://github.com/knyazin47/belbet/pull/15) | [№ 41 · кости](https://github.com/knyazin47/belbet/pull/41) · [коммит](https://github.com/knyazin47/belbet/commit/06fbffcafd338ff8e532e29b043b9f43add308b1), [№ 42 · корпус](https://github.com/knyazin47/belbet/pull/42) · [коммит](https://github.com/knyazin47/belbet/commit/8229b426aeaec6c873e41de37b3173d398249721) |
| BishopFly | [№ 16 · меню и запуск](https://github.com/knyazin47/belbet/pull/16) | [№ 36 · управление игрой, точка входа и типы](https://github.com/knyazin47/belbet/pull/36) · [коммит](https://github.com/knyazin47/belbet/commit/1df51f537502d167ed90753221289750eec79f31) |

Например, BishopFly открыл [PR № 36](https://github.com/knyazin47/belbet/pull/36) и добавил код управления игрой. knyazin47 принял этот PR. Поэтому у коммита модуля и слияния разные авторы. Все девять переносов вошли в `main`. Временные ветки сборки удалены.

## Рабочие материалы команды

Публичные [задачи](https://github.com/knyazin47/belbet/issues?q=is%3Aissue), [спринты](opi.md#план-release1) и [описания модулей](specification.md) доступны без входа. Для доски и Docmost нужны права доступа.

| Где | Для чего |
| --- | --- |
| [Мои задачи](https://github.com/users/knyazin47/projects/4/views/2) | Открытые задачи, назначенные на текущего пользователя GitHub. |
| [Доска команды](https://github.com/users/knyazin47/projects/4/views/1) | Кто что делает, кого ждут и что пора проверить. Карточка открывает саму задачу. |
| [Спринт 1](https://github.com/users/knyazin47/projects/4/views/3) | 12–16 декабря. Первоначальный план сборки пяти модулей в [Visual Studio](visual-studio.md). |
| [Спринт 2](https://github.com/users/knyazin47/projects/4/views/4) | 17–19 декабря. Завершили сборку и проверку игры. Приложение показали на лекции. |
| [Docmost · Belbet](https://belbet.hmara.by/s/belbet) | Совместные записи, схемы, журнал проверок и подготовка отчёта. Нужен отдельный вход по приглашению. |
| [Карта кода](specification.md) | Девять модулей, ответственные, интерфейсы и зависимости. |

Войдите в GitHub под своим аккаунтом, примите приглашение в Belbet и откройте [Projects репозитория](https://github.com/knyazin47/belbet/projects) или прямую ссылку на доску. Если в «Моих задачах» пусто, найдите карточку на общей доске и проверьте поле Assignees.

## От задачи до приёмки

Если у вас осталась копия до пересборки истории, сохраните свои правки и клонируйте репозиторий в новую папку. Переносите только нужные изменения. Слияние старой и новой истории вернёт удалённые файлы.

1. Откройте «Мои задачи». Выберите доступную задачу и прочитайте условия. Если ждёте другой модуль, укажите в комментарии номер блокирующей задачи и что нужно от исполнителя.
2. Когда начнёте работу, на доске перетащите карточку из «К выполнению» в «В работе». У каждого задания остаётся тот же номер.
3. Обновите список веток командой `git fetch --prune origin`. Для изменения модуля переключитесь на его ветку из таблицы ниже. Например, для костей выполните `git switch feature/dice`, затем `git merge --ff-only origin/feature/dice` и `git merge --ff-only origin/main`. Если Git сообщает о расхождении, сверьте изменения с командой перед продолжением. Простую самостоятельную правку вне модулей можно оформить одним коммитом в обновлённой `main`.
4. Обновите код и его описание в GitHub. Для модуля укажите историю, входные данные, алгоритм и результат на примере. Добавьте диаграмму вариантов использования и блок-схему алгоритма. Соберите приложение в Visual Studio на Windows, выполните [проверки](testing.md) по задаче и запишите фактические результаты.
5. Проверьте состав коммита и отправьте изменения на GitHub. Для ветки модуля откройте Pull Request в `main`. Укажите номера историй и проверок. Используйте `Closes #номер`, если изменение полностью решает задачу, или `Refs #номер`, если работа продолжается. Переведите карточку «На проверке». Для прямой правки приложите к задаче ссылку на коммит.
6. После приёмки убедитесь, что изменение попало в `main`, а выполненная задача закрыта и отмечена «Готово». Для задачи без кода добавьте ссылку на результат. Если статус не обновился автоматически, переместите карточку вручную.

При обнаружении ошибки [создайте отчёт](https://github.com/knyazin47/belbet/issues/new?template=bug_report.yml). Укажите версию, окружение, номер теста, шаги, ожидаемый и фактический результат. После исправления повторите эти шаги и связанные проверки. Приложите ссылку на исправление и результаты повторного прогона.

## Ветки модулей

В `main` находится общая версия для сборки и показа. У каждого из девяти модулей есть рабочая ветка. Ветка содержит весь проект, поэтому при изменении одного модуля можно сразу проверить его взаимодействие с остальными.

| Ветка | Модуль | Исходники |
| --- | --- | --- |
| `feature/roulette777` | [Рулетка «777»](modules/roulette777.md) | [src/roulette777](../src/roulette777/) |
| `feature/wallet` | [Кошелёк](modules/wallet.md) | [src/wallet](../src/wallet/) |
| `feature/dice` | [Кости](modules/dice.md) | [src/dice](../src/dice/) |
| `feature/session` | [Сессия и учёт раундов](modules/session.md) | [src/session](../src/session/) |
| `feature/console` | [Управление игрой](modules/console.md) | [src/console](../src/console/) |
| `feature/input` | [Ввод Windows](modules/input.md) | [src/input](../src/input/) |
| `feature/cabinet` | [Корпус автомата](modules/cabinet.md) | [src/cabinet](../src/cabinet/) |
| `feature/game` | [Игровые экраны и анимации](modules/game.md) | [src/game](../src/game/) |
| `feature/reports` | [Отчёты и статистика](modules/reports.md) | [src/reports](../src/reports/) |

После слияния оставляем ветку модуля для следующей задачи. История принятых изменений доступна в [закрытых Pull Request](https://github.com/knyazin47/belbet/pulls?q=is%3Apr+is%3Amerged).

## Заголовки C++

Справа от каждого `#include` в `src/` оставляйте короткий комментарий на русском. Укажите, что именно из заголовка нужно этому файлу. Например, `#include <iomanip>  // Выравнивание столбцов отчёта через setw.` При изменении зависимостей обновляйте и комментарий.

## Где править документы

- В GitHub ведём [контракт](contracts/types.md), требования к функциям, [истории и критерии приёмки](opi.md), [сценарии и результаты проверок](testing.md). Изменения интерфейса и соответствующего кода отправляем вместе.
- В [Docmost](https://belbet.hmara.by/s/belbet/p/ZqmSPt1m0o) есть техническое задание, спецификации, схемы, [итоги спринтов](https://belbet.hmara.by/s/belbet/p/WnPNmVZNU9) и [восемь баг-репортов](https://belbet.hmara.by/s/belbet/p/i8mV9bZ8Ew). После правок в GitHub отдельно сверяем соответствующую страницу. Автоматической синхронизации нет.
- Для чтения без входа используйте [автономный отчёт](report.html). При изменении схемы обновите её в Markdown и в отчёте. Проверьте открытие HTML без сети.
- Не размещайте в задачах, коммитах и документации пароли, личные адреса и ссылки для вступления в команду.
