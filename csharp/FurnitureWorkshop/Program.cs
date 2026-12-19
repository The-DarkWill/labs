using FurnitureWorkshop;
// Псевдоним типа: вместо List<FurnitureWorkshop.BaseMachine>
using Machines = System.Collections.Generic.List<FurnitureWorkshop.BaseMachine>;
// using static: статические члены Console доступны без имени класса
using static System.Console;

namespace FurnitureWorkshop;

public class Program
{
    // Обобщённых лямбд в C# нет — у лямбды один конкретный тип параметра.
    // Замена — обобщённый метод: T выводится для каждого вызова,
    // как обобщённая лямбда auto в C++-части.
    private static void PrintAll<T>(IEnumerable<T> items)
    {
        foreach (T item in items)
        {
            Write($"{item}; ");
        }

        WriteLine();
    }

    public static void Main()
    {
        OutputEncoding = System.Text.Encoding.UTF8;

        WriteLine("=== ЛР7, ЧАСТЬ 2. КОНТЕЙНЕРЫ, АЛГОРИТМЫ И ЛЯМБДА-ФУНКЦИИ (C#) ===");

        ProductionLine mainLine = new ProductionLine("Линия-А");

        // 1. КОЛЛЕКЦИИ
        WriteLine("\n--- Коллекции цеха ---");

        // T[] — аналог std::array: дневной штраф по категориям заказа,
        // размер известен и не меняется
        Money[] dailyFines = { new(10), new(20), new(5) };
        Write("Ставки штрафа (T[], PrintAll<T>): ");
        PrintAll(dailyFines);

        // List<BaseMachine>: массив станков из ЛР 4 стал списком;
        // объекты базового и производного классов лежат рядом — без умных
        // указателей, коллекции .NET хранят ссылки
        Workshop workshop = new Workshop(dailyFines);
        workshop.AddMachine(new CuttingMachine("Распил_1", mainLine, new FastMode()));
        workshop.AddMachine(new SandingMachine("Шлифовка_1", mainLine, 120, new StandardMode()));
        workshop.AddMachine(new AssemblyMachine("Сборка_1", mainLine, new StandardMode()));
        workshop.AddMachine(new CuttingMachine("Распил_2", mainLine, new StandardMode()));

        WriteLine("\nПарк станков (List<BaseMachine>):");
        foreach (BaseMachine machine in workshop.Machines)
        {
            WriteLine(machine.Describe());
        }

        // LinkedList<Order>: очередь заказов — встают в конец, уходят из середины
        workshop.AcceptOrder(new Order("Иванов", "стол", new Money(12000), OrderCategory.Standard, 3));
        workshop.AcceptOrder(new Order("Петров", "стул", new Money(4000), OrderCategory.Standard, 12));
        workshop.AcceptOrder(new Order("Сидорова", "шкаф", new Money(25000), OrderCategory.Urgent, 40));
        workshop.AcceptOrder(new Order("Козлов", "стул", new Money(4500), OrderCategory.Wholesale, 0, true));
        workshop.AcceptOrder(new Order("Кузнецов", "полка", new Money(3000), OrderCategory.Standard, 0));

        WriteLine("\nОчередь заказов (LinkedList<Order>):");
        PrintAll(workshop.Orders);

        // SortedDictionary: долги по ключу-имени, обход в алфавитном порядке
        workshop.AddDebt("Иванов", new Money(300));
        workshop.AddDebt("Петров", new Money(1200));
        workshop.AddDebt("Сидорова", new Money(150));
        workshop.AddDebt("Петров", new Money(100));  // ключ есть — сложится

        WriteLine("\nДолги заказчиков (SortedDictionary, по алфавиту):");
        foreach (KeyValuePair<string, Money> entry in workshop.Debts)
        {
            WriteLine($"{entry.Key}: {entry.Value}");
        }

        // 2. АЛГОРИТМЫ И LINQ
        WriteLine("\n--- Алгоритмы ---");

        workshop.SortMachinesByName();  // List.Sort с лямбдой-сравнителем
        WriteLine("После List.Sort парк по алфавиту:");
        foreach (BaseMachine machine in workshop.Machines)
        {
            WriteLine($"  {machine.Name}");
        }

        workshop.PrioritizeOrders();  // OrderByDescending — просроченные сверху
        WriteLine("Очередь после OrderByDescending по просрочке:");
        PrintAll(workshop.Orders);

        // MinBy / MaxBy с проекцией — аналоги min_element / max_element
        Order? cheapest = workshop.CheapestOrder();
        Order? mostOverdue = workshop.MostOverdueOrder();
        WriteLine($"MinBy по цене: {cheapest?.Customer} ({cheapest?.Price})");
        WriteLine($"MaxBy по просрочке: {mostOverdue?.Customer} ({mostOverdue?.OverdueDays} дн.)");

        // List.Find — аналог find_if; промах даёт null
        BaseMachine? foundMachine = workshop.FindMachine("Сборка_1");
        WriteLine($"Find нашёл станок: {foundMachine?.Name ?? "не найден"}");
        WriteLine($"Промах по имени: {(workshop.FindMachine("Фрезер") is null ? "null" : "найден")}");

        // Where + ToList — аналог copy_if
        List<Order> overdue = workshop.OverdueOrders();
        WriteLine($"Where: просроченных заказов {overdue.Count}:");
        PrintAll(overdue);

        // ToList без условия — аналог copy: снимок очереди
        List<Order> archive = workshop.ArchiveOrders();
        WriteLine($"ToList: в архиве заказов {archive.Count}");

        // Select — аналог transform: штраф по каждому заказу
        Money[] fines = workshop.Fines();
        Write("Select: штрафы по заказам: ");
        PrintAll(fines);

        // Any — аналог any_of
        WriteLine($"Any (просрочка > 30 дней): {workshop.HasLongOverdue()}");

        // ReadOnlySpan — «окно» на элементы: массив, часть массива
        WriteLine($"Money.Total(fines):              {Money.Total(fines)}");
        WriteLine($"Money.Total(fines.AsSpan(0, 2)): {Money.Total(fines.AsSpan(0, 2))}");
        WriteLine($"Money.Total(dailyFines):         {Money.Total(dailyFines)}");

        // Where + Select ленивы: вычисление — при обходе foreach ниже
        Write("Должники с долгом больше 200 руб. (Where | Select): ");
        PrintAll(workshop.DebtorsOver(new Money(200)));

        // ЗАХВАТ: в C# лямбда захватывает саму переменную и видит её изменение.
        // В Java такое не скомпилировалось бы: там захватывают копию
        // «эффективно финальной» переменной.
        WriteLine("\n--- Захват переменной лямбдой ---");
        int limit = 5;
        Func<Order, bool> overLimit = order => order.OverdueDays > limit;
        WriteLine($"С лимитом 5:  {workshop.Orders.Count(overLimit)}");
        limit = 12;  // та же лямбда видит новое значение — как [&limit] в C++
        WriteLine($"С лимитом 12: {workshop.Orders.Count(overLimit)}");

        // Лямбда в методе видит поле объекта (_overdueLimit) без явного захвата
        WriteLine($"Заказов сверх льготных дней (CountOverdue): {workshop.CountOverdue()}");

        workshop.Machines[3].BreakDown();  // Распил_2 сломался
        WriteLine($"Сломанных станков (Count): {workshop.CountBroken()}");

        // LinkedList.Find ищет через Equals, Remove убирает узел: аналог find + erase
        workshop.RemoveOrder(new Order("Кузнецов", "полка", new Money(0), OrderCategory.Standard));
        // Выполненные заказы покидают очередь
        int dropped = workshop.DropCompleted();
        WriteLine($"\nИз очереди ушло {dropped} заказ(ов), осталось {workshop.Orders.Count}:");
        PrintAll(workshop.Orders);

        // 3. ВМЕСТО std::variant: abstract record + switch
        WriteLine("\n--- Оплата заказов (abstract record + switch) ---");
        List<Payment> payments = new()
        {
            new Cash(new Money(1200)),
            new Card(new Money(4800), "4421"),
            new Installment(new Money(9600), 6),
        };
        foreach (Payment payment in payments)
        {
            WriteLine($"Оплата: {Payments.Describe(payment)}");
        }

        // 4. std::function В ПОЛЕ: Func<Order, Money> — поведение лямбдой
        WriteLine("\n--- Правило цены в Func<Order, Money> ---");
        Order sample = new Order("Иванов", "стол", new Money(12000), OrderCategory.Standard);
        CostCalculator calculator = new CostCalculator(order => order.Price);
        WriteLine($"Стандартное правило:  {calculator.CostFor(sample)}");
        // срочный заказ: цена x2 — поведение сменилось, класс не менялся
        calculator.SetPolicy(order => order.Price * 2);
        WriteLine($"Срочное правило (x2): {calculator.CostFor(sample)}");

        // RemoveAll — аналог std::erase_if: списать сломанные станки
        int writtenOff = workshop.WriteOffBrokenMachines();
        WriteLine($"\nСписано сломанных станков: {writtenOff}, осталось {workshop.Machines.Count}");

        // 5. ОБОБЩЁННЫЙ МЕТОД на коллекциях трёх разных типов
        WriteLine("\n--- Обобщённый метод PrintAll<T> ---");
        Write("Money[] fines          : ");
        PrintAll(fines);
        Write("IEnumerable<string>    : ");
        PrintAll(workshop.DebtorsOver(new Money(200)));
        Write("LinkedList<Order>      : ");
        PrintAll(workshop.Orders);

        WriteLine("\n=== КОНЕЦ ПРОГРАММЫ ===");
    }
}
