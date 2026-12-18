# Лабораторная работа №6, часть 2 — C#: статический полиморфизм

Аналог части 1 средствами C#: перегрузка методов и операторов, отсутствие друзей (`internal`), обобщённые методы и классы с ограничениями. Проект — .NET 9 (`INumber<T>` требует .NET 7+).

## Сборка и запуск

```bash
cd lab-06/csharp/FurnitureWorkshop
dotnet run
```

## Что демонстрирует программа

| Требование | Где |
|---|---|
| Перегрузка методов | `MachineSearch.Find(machines, "Шлифовка_1")` — по названию; `Find(machines, 3)` — по инвентарному номеру (`MachineSearch.cs`) |
| Арифметический оператор | `Money`: `operator+`, `operator*` (и `12 * price`); составной `+=` компилятор строит из `operator+` — отдельной перегрузки в C# нет |
| `==`/`!=` поверх `Equals`/`GetHashCode` | `Money`: операторы опираются на переопределённые `Equals`/`GetHashCode` (по закрытым копейкам); равные объекты — равные хеш-коды |
| Друзей нет — аналог | Вывод в поток: `ToString()` вместо `friend operator<<`. Доступ «для своих»: `internal` — `MachineCatalog<T>.ReleaseAll()` открыт всей сборке (нужен обобщённому методу `TakeAll` другой инстанциации), но скрыт извне; точный аналог друга — атрибут `[InternalsVisibleTo]` |
| Вывод через абстрактный класс | `machine.Describe()` через ссылку `BaseMachine` — позднее связывание печатает настоящий тип |
| Обобщённый метод | `Statistics.Percent<T>(T, T) where T : INumber<T>` — T = int и T = double; вызов со `string` не компилируется (CS0311) |
| Обобщённый класс | `MachineCatalog<T> where T : BaseMachine` — аналог `requires std::derived_from`: обычные методы `Add`/`Count`/`this[int]`/`CountWorking` + **обобщённый метод** `TakeAll<U> where U : T`; используется с `CuttingMachine`, `AssemblyMachine`, `BaseMachine` |

## Отличия от C++ (для отчёта)

- Шаблоны разворачиваются при компиляции для каждого типа; обобщения C# — одна реализация в рантайме для ссылочных типов.
- Ограничение `where T : INumber<T>` / `where T : BaseMachine` соответствует концепту `requires std::derived_from<T, BaseMachine>`.
- В C# нет `friend`: инкапсуляцию «для избранных» дают `internal` (вся сборка) и `[InternalsVisibleTo]` (дружественная сборка), а `friend operator<<` заменяет переопределение `ToString()`.
- Составное присваивание: в C++ `+=` перегружают отдельно, в C# его строит компилятор из `operator+`.

Вызовы с недопустимыми типами закомментированы в `Program.cs` с текстами ошибок компилятора (CS0311).
