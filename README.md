# Лабораторные работы по дисциплине «Объектно-ориентированное программирование»

Студент группы ПИ-53 Воробьев К. Н. Преподаватель: Рахманин Д. С. (АлтГТУ, ФИТ, каф. прикладной математики).

Тема курсового проекта: **система управления производственной линией завода по изготовлению корпусной мебели с контролем качества** (описание предметной области — в `lab-02/README.md`). Все лабораторные работы развивают один и тот же проект.

Каждая работа сдаётся отдельным pull request'ом в ветку `main`; слияние — после проверки.

| Работа | Тема | Где смотреть | Pull Request |
|--------|------|--------------|--------------|
| ЛР 1 | Система контроля версий | отдельные репозитории [lab1-git](https://github.com/The-DarkWill/lab1-git) и [Lab2-team](https://github.com/the808bass/Lab2-team) | — |
| ЛР 2 | Классы, агрегация и композиция (C++, ручное управление памятью) | `lab-02/` (в `main`) | — |
| ЛР 3, часть 1 | Управляемая память: перенос на C# | ветка `lab-03-csharp` | [#2](https://github.com/The-DarkWill/labs/pull/2) |
| ЛР 3, часть 2 | Умные указатели в C++ | ветка `lab-03-cpp` | [#3](https://github.com/The-DarkWill/labs/pull/3) |
| ЛР 4–7 | Наследование, полиморфизм, статический полиморфизм, контейнеры и алгоритмы | ветки `lab-04-cpp` … `lab-07-csharp`, PR #5–#12 | [#5](https://github.com/The-DarkWill/labs/pull/5)–[#12](https://github.com/The-DarkWill/labs/pull/12) |
| Актуальный проект (состояние ЛР 7) | Итоговое состояние: C++ и C# | `cpp/`, `csharp/` (в `main`) | реорганизационный pull request |

История лабораторных работ сохранена в ветках `lab-02`…`lab-07` и их pull request'ах.

## Сборка

Команды сборки и запуска каждой работы — в README внутри её папки:

- `cpp/` — C++ (MSVC): `cl /nologo /EHsc /std:c++20 /W4 /utf-8 Part.cpp ProductionLine.cpp BaseMachine.cpp CuttingMachine.cpp SandingMachine.cpp AssemblyMachine.cpp Workshop.cpp main.cpp /Fe:app.exe` (из папки `cpp`)
- `csharp/` — .NET SDK: `dotnet run --project csharp/FurnitureWorkshop`

Если в консоли Windows вместо русских букв вопросительные знаки — выполните `chcp 65001`.
