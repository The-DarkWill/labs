# Лабораторная работа №5, часть 2 — C#: полиморфизм

Та же иерархия станков, что в части 1 (`cpp`), на C# (язык курсового проекта): `interface`, множественное наследование класс + интерфейсы, `new` против `override`, `is`/`as`, `IComparable<T>`, собственные исключения и `finally`.

## Сборка и запуск (нужен .NET SDK)

```bash
dotnet build csharp
dotnet run --project csharp
```

Если в консоли Windows вместо русских букв вопросительные знаки — выполните `chcp 65001`.

## Что демонстрирует программа

| Требование | Где |
|---|---|
| Интерфейс `I*` | `IProcessingMode`, `IRepairable` — контракты без состояния |
| Множественное наследование | `class SandingMachine : BaseMachine, IRepairable`, `sealed class AssemblyMachine : BaseMachine, IRepairable` |
| Раннее связывание | `CuttingMachine.GetKind()` скрыт словом `new`: через ссылку на базу вызовется версия базы |
| Позднее связывание | `override Describe()`: по типу объекта, даже через ссылку на базу |
| Проверка типа | `machine is IRepairable repairable` и `var maybe = machine as IRepairable` (null, если не реализует) |
| Стандартный интерфейс | `BaseMachine : IComparable<BaseMachine>` — сортировка `Sort()` по инвентарному номеру |
| Конфигурирование | `IProcessingMode` + `StandardMode`/`FastMode`; `SetMode()` — динамическая подмена поведения |
| Исключения | `WoodworkException : Exception` → `MdfSandingException`, `BrokenMachineException`; правила 2 и 4 |
| `finally` | фиксация каждой попытки обработки в журнале — при любом исходе |

## Отличия от C++

- `interface` — ключевое слово языка; в C++ интерфейс — абстрактный класс без полей.
- Исключения — наследники `Exception`; `finally` выполняется при любом исходе (в C++ ту же задачу решает деструктор/RAII).
- Раннее связывание — скрытие метода словом `new` (в C++ — любой невиртуальный метод).
- Проверка типа — `is`/`as` вместо `dynamic_cast`.
- Стандартный интерфейс `IComparable<T>` подключает класс к готовому коду библиотеки (`Sort()`).
