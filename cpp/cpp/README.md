# Лабораторная работа №4, часть 1 — C++: наследование

Продолжение ЛР 3. В проекте появляется иерархия станков мебельного цеха: абстрактный базовый класс `BaseMachine` и его наследники `CuttingMachine`, `SandingMachine`, `AssemblyMachine` (final). Память управляется только умными указателями — `new` и `delete` в проекте нет.

## Сборка и запуск (нужен MSVC, из Developer Command Prompt)

```bash
cd lab-04\cpp
cl /EHsc /std:c++20 /W4 /utf-8 Part.cpp ProductionLine.cpp BaseMachine.cpp CuttingMachine.cpp SandingMachine.cpp AssemblyMachine.cpp main.cpp /Fe:app.exe
app.exe
```

Если в консоли вместо русских букв вопросительные знаки — выполните `chcp 65001`.

## Иерархия классов

```
BaseMachine (абстрактный: Process() = 0, Clone() = 0)
├── CuttingMachine            — правило нуля, поверхностная копия линии
├── SandingMachine            — правило пяти, глубокая копия линии
└── AssemblyMachine final     — Describe() заменяет версию базы полностью
```

## Что демонстрирует программа

| Требование | Где |
|---|---|
| Абстрактный класс, `Base*`, чисто виртуальный метод | `BaseMachine` (`Process() const = 0`, `Clone() const = 0`) |
| ≥ 2 наследника со своей реализацией | три станка, у каждого свой `Process()` и `Clone()` |
| `protected` | `Header()` (общая часть описания), `GetLine()`/`ReplaceLine()` (глубокое копирование), protected-конструктор копирования (защита от срезки) |
| Конструкторы и порядок вызовов | сообщения `[machine]` → `[cutting]/[sanding]` → деструкторы в обратном порядке |
| Виртуальный деструктор | уничтожение `unique_ptr<BaseMachine>` через `item.reset()` |
| Поверхностная копия | `CuttingMachine` (правило нуля): копия делит линию через `shared_ptr` |
| Глубокая копия + `Clone()` | `SandingMachine` (правило пяти): свой конструктор копирования, `ReplaceLine()` |
| Правила трёх/пяти/нуля | база — правило пяти; `CuttingMachine` — правило нуля; `SandingMachine` — правило пяти |
| Переопределение | `CuttingMachine::Describe()` дополняет базу, `AssemblyMachine::Describe()` заменяет полностью; `final` у `AssemblyMachine` |
| `std::string` | обработка артикула детали: конкатенация, `find`, `substr`, сравнение (и нюанс: «Дуб» в UTF-8 — 6 байт) |
| `this` | защита самоприсваивания в `operator=`, возврат `*this`, `line.Announce(*this)` |
| Статические члены | `inline static int s_lastNumber` + `static int NextInventoryNumber()` — генератор инвентарных номеров |
| Демонстрационная программа | `vector<unique_ptr<BaseMachine>>` из разных наследников, работа через указатель на базу |

Связь «линия — станок» — агрегация (станок не владеет линией, `shared_ptr`); обработка детали — невладеющий параметр `Part&`.
