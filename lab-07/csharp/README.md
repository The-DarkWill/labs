# Лабораторная работа №7, часть 2 — C#: коллекции, LINQ и лямбда-выражения

Перенос части 1 средствами .NET: коллекции вместо STL-контейнеров, LINQ вместо алгоритмов, лямбда-выражения вместо C++-лямбд. Проект — .NET 9.

## Сборка и запуск

```bash
cd lab-07/csharp/FurnitureWorkshop
dotnet run
```

## Таблица аналогов (из кода проекта)

| C++ (часть 1) | C# (часть 2) | Где в коде |
|---|---|---|
| `std::array<Rubles, 3>` | массив `Money[]` | `Workshop._dailyFines` — штрафы по 3 категориям |
| `std::vector<unique_ptr<BaseMachine>>` | `List<BaseMachine>` | парк станков; коллекции .NET хранят ссылки — умные указатели не нужны |
| `std::list<Order>` | `LinkedList<Order>` | очередь заказов; `LinkedList.Find` ищет через `Equals`, `Remove` убирает узел |
| `std::map<string, Rubles>` | `SortedDictionary<string, Money>` | долги заказчиков, обход по алфавиту |
| `std::span<const Rubles>` | `ReadOnlySpan<Money>` | `Money.Total` — принимает массив и `fines.AsSpan(0, 2)` |
| `ranges::sort` / `list::sort` | `List.Sort` с лямбдой / `OrderByDescending` | парк по имени / очередь по просрочке |
| `min_element` / `max_element` | `MinBy` / `MaxBy` с проекцией | самый дешёвый заказ / самая большая просрочка |
| `find_if` | `List.Find` с лямбдой | поиск станка по имени |
| `find` + `erase` | `LinkedList.Find` + `Remove` | заказ покидает очередь (`Equals` по «заказчик + изделие») |
| `std::erase_if` | `Where`-перестройка очереди; `RemoveAll` | `DropCompleted`; списание сломанных станков |
| `copy_if` / `copy` | `Where(...).ToList()` / `ToList()` | просроченные заказы / архив очереди |
| `transform` / `views::transform` | `Select` | штрафы по заказам |
| `views::filter` | `Where` | должники выше порога (лениво, как и LINQ) |
| `any_of` | `Any` | просрочка больше месяца |
| `std::variant` + `std::visit` | `abstract record Payment` + наследники + `switch` | `Payments.Describe`; в C# полноту вариантов компилятор не проверяет — отсюда ветка `_` |
| лямбда `[limit]` / `[&limit]` | лямбда-выражение — захватывает **саму переменную** | одна лямбда `overLimit` видит изменение `limit`: счётчик 2 → 1; в Java такое не скомпилировалось бы |
| `std::function` в поле | поле `Func<Order, Money>` | `CostCalculator` — правило цены лямбдой, `SetPolicy` меняет поведение (×2) |
| обобщённая лямбда `auto` | обобщённый метод `PrintAll<T>(IEnumerable<T>)` | обобщённых лямбд в C# нет; `T` выводится для `Money[]`, `IEnumerable<string>`, `LinkedList<Order>` |

## Отличия, пояснённые в отчёте

- LINQ (`Where`, `Select`) ленив, как `std::views`: вычисление — при `ToList()`, `ToArray()` или обходе в `foreach`.
- Захват в C# — сама переменная (как `[&]` в C++, но без риска повиснуть: GC держит её, пока жива лямбда).
- `[this]` из C++-части в C# не нужен: лямбда в методе и так видит поля объекта (`CountOverdue` читает `_overdueLimit`).
- Коллекции .NET хранят ссылки: `List<BaseMachine>` собирает базовый и производные классы без `unique_ptr`.

## Файлы

| Файл | Содержание |
|------|-----------|
| `Order.cs` | заказ: категории, `Equals`/`GetHashCode`, `ToString` |
| `Workshop.cs` | цех: `Money[]`, `List`, `LinkedList`, `SortedDictionary` + LINQ |
| `Payments.cs` | `abstract record Payment` + `Cash`/`Card`/`Installment` + `switch` |
| `CostCalculator.cs` | `Func<Order, Money>` в поле |
| `Money.cs` | + `IComparable<Money>` (для `MinBy`/`MaxBy`), `Total(ReadOnlySpan<Money>)` |
| `Program.cs` | демонстрация всех требований |
