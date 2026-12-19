# Лабораторная работа №6, часть 1 — C++: статический полиморфизм

Продолжение ЛР 5. Версия кода теперь выбирается **при компиляции**: перегрузка функций и операторов, дружественные функции, шаблоны функций и классов, концепты. Стандарт **C++20** (`/std:c++20` в команде сборки). `new`/`delete` в проекте по-прежнему нет.

## Сборка и запуск (нужен MSVC, из Developer Command Prompt)

```bash
cd lab-06\cpp
cl /nologo /EHsc /std:c++20 /W4 /utf-8 Part.cpp ProductionLine.cpp BaseMachine.cpp CuttingMachine.cpp SandingMachine.cpp AssemblyMachine.cpp main.cpp /Fe:app.exe
app.exe
```

Если в консоли Windows вместо русских букв вопросительные знаки — выполните `chcp 65001`.

## Что демонстрирует программа

| Требование | Где |
|---|---|
| Перегрузка функций | `Find(machines, "Шлифовка_1")` — по названию; `Find(machines, 3)` — по инвентарному номеру (`MachineSearch.hpp`) |
| Операторы сравнения | `auto operator<=>(const Rubles&) const = default` — сразу все шесть сравнений |
| Арифметический + составной | `Rubles`: `operator+` (свободная функция-друг через `+=`) и `operator+=` (метод); `operator*` и `12 * price` (две перегрузки) |
| Дружественная функция | `friend operator<<(ostream&, Rubles)` — выводит закрытые копейки; класс сам решает, кому открыть поля |
| `operator<<` для иерархии | `operator<<(ostream&, const BaseMachine&)` — статический выбор оператора, внутри динамический выбор `Describe()`; без `friend` — `Describe()` открытый |
| Шаблонная функция + концепт | `Percent<T>` с концептом `Numeric = std::integral<T> \|\| std::floating_point<T>` (`Statistics.hpp`); инстанцируется `Percent<int>` и `Percent<double>` |
| Шаблонный класс + концепт | `MachineCatalog<T> requires std::derived_from<T, BaseMachine>` (`MachineCatalog.hpp`); нешаблонные `Add`/`Size`/`operator[]`/`CountWorking`/`ReleaseAll` + **шаблонный метод** `TakeAll<U>`; используется с `MachineCatalog<CuttingMachine>`, `MachineCatalog<AssemblyMachine>`, `MachineCatalog<BaseMachine>` |

## Файлы

| Файл | Содержание |
|------|-----------|
| `Rubles.hpp` | денежная сумма: `+=`, `+`, `*` (две перегрузки), `<=> = default`, `friend operator<<` |
| `MachineSearch.hpp` | две перегруженные функции `Find` |
| `Statistics.hpp` | концепт `Numeric` + шаблонная функция `Percent` |
| `MachineCatalog.hpp` | шаблонный класс каталога с ограничением `std::derived_from` и шаблонным методом `TakeAll<U>` |
| `BaseMachine.hpp` | + `IsWorking()` (публичный, для каталога), `operator<<` для иерархии |

Вызовы с недопустимыми типами закомментированы в `main.cpp` с настоящими сообщениями MSVC: `error C2672: "furniture::Percent": нет соответствующей перегруженной функции` (связанные ограничения не выполнены — концепт `Numeric<std::string>` вычислен как false), `error C2672` (параметр шаблона `T` неоднозначен: «double» или «int») и `error C7602: "furniture::MachineCatalog": связанные ограничения не выполнены` (концепт `std::derived_from<Part, BaseMachine>` вычислен как false).
