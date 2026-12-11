# Лабораторная работа №4, часть 2 — C#: наследование

Та же иерархия станков, что и в части 1 (`lab-04/cpp`), перенесённая на C# (язык курсового проекта): `abstract`, `: base(...)`, `override` + `base.Method()`, `sealed`, `MemberwiseClone()`, `Equals`/`GetHashCode`, `this` и статические члены.

## Сборка и запуск (нужен .NET SDK)

```bash
dotnet build lab-04/csharp
dotnet run --project lab-04/csharp
```

Если в консоли Windows вместо русских букв вопросительные знаки — выполните `chcp 65001`.

## Иерархия классов

```
BaseMachine (abstract: Process(), Clone(); Equals/GetHashCode)
├── CuttingMachine         — поверхностная копия через MemberwiseClone()
├── SandingMachine         — глубокая копия конструктором копирования
└── AssemblyMachine sealed — Describe() заменяет версию базы полностью
```

## Что демонстрирует программа

| Требование | Где |
|---|---|
| `abstract` класс + ≥ 2 наследников | `BaseMachine` (`Process`, `Clone` — абстрактные) |
| `protected` | конструктор `BaseMachine` (только наследники создают), свойство `Line`, метод `Header()` |
| Вызов конструктора базы | `: base(name, line)` у всех наследников |
| Переопределение с вызовом базы и без | `CuttingMachine.Describe()` → `base.Describe()`; `AssemblyMachine.Describe()` — полностью свой |
| Запрет наследования | `sealed class AssemblyMachine` |
| Поверхностная копия | `CuttingMachine.ShallowCopy()` через `MemberwiseClone()` — копия делит линию |
| Глубокая копия | конструктор копирования `SandingMachine(SandingMachine other)` — собственная линия |
| `this` | цепочка конструкторов `: this(...)`; `line.Announce(this)` |
| Статические члены | `private static int _lastNumber` + `public static NextInventoryNumber()` |
| Сравнение по содержимому | `Equals` + `GetHashCode` в `BaseMachine` (равны при совпадении инвентарного номера) |
| Только C#: директивы `using` | `using static System.Math` (`Max`) и псевдоним `using Machines = List<BaseMachine>` |

Отличие от C++: деструкторов и правила пяти нет — память освобождает сборщик мусора; `MemberwiseClone()` даёт поверхностную копию без своего кода.
