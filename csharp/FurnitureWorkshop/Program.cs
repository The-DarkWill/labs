using FurnitureWorkshop;
// Псевдоним типа: вместо List<FurnitureWorkshop.BaseMachine>
using Machines = System.Collections.Generic.List<FurnitureWorkshop.BaseMachine>;
// using static: статические члены Console доступны без имени класса
using static System.Console;

namespace FurnitureWorkshop;

public class Program
{
    public static void Main()
    {
        OutputEncoding = System.Text.Encoding.UTF8;

        WriteLine("=== ЛР6, ЧАСТЬ 2. СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ (C#) ===");

        ProductionLine mainLine = new ProductionLine("Линия-А");
        Machines machines = new()
        {
            new CuttingMachine("Распил_1", mainLine, new FastMode()),
            new SandingMachine("Шлифовка_1", mainLine, 120, new StandardMode()),
            new AssemblyMachine("Сборка_1", mainLine, new StandardMode()),
        };

        // 1. Перегрузка методов: поиск по названию и по инвентарному номеру
        WriteLine("\n--- Перегрузка методов (Find) ---");
        BaseMachine? byName = MachineSearch.Find(machines, "Шлифовка_1");
        BaseMachine? byNumber = MachineSearch.Find(machines, 3);
        BaseMachine? missing = MachineSearch.Find(machines, 99);

        WriteLine($"Перегрузка 1 (строка):  {byName?.Describe() ?? "не найден"}");
        WriteLine($"Перегрузка 2 (число):   {byNumber?.Describe() ?? "не найден"}");
        WriteLine($"Перегрузка 1, промах:   {(missing is null ? "null" : "найден")}");

        // 2. Перегрузка операторов: денежная сумма
        WriteLine("\n--- Перегрузка операторов (Money) ---");
        Money price = new(250, 50);   // цена детали 250 руб. 50 коп.
        Money fine = new(10);         // штраф 10 руб. в день

        Money total = price * 2 + fine;  // операторы * и +
        total += new Money(0, 99);       // += компилятор строит из operator+

        WriteLine($"Итого: {total}");  // ToString — аналог friend operator<<
        WriteLine($"2 * price: {2 * price} — operator*(int, Money)");
        WriteLine($"(fine == new Money(10)): {fine == new Money(10)}");
        WriteLine($"(fine != price): {fine != price}");

        // 3. Друзей нет: вывод через ссылку на абстрактный класс.
        // Позднее связывание Describe() печатает настоящий тип объекта.
        WriteLine("\n--- Вывод через ссылку на BaseMachine ---");
        foreach (BaseMachine machine in machines)
        {
            WriteLine(machine.Describe());
        }

        // 4. Обобщённый метод с ограничением INumber<T>
        WriteLine("\n--- Обобщённый метод Percent<T> (INumber<T>) ---");
        WriteLine($"Percent(2, 3) = {Statistics.Percent(2, 3)}% — T = int");
        WriteLine($"Percent(1.5, 6.0) = {Statistics.Percent(1.5, 6.0)}% — T = double");
        // Statistics.Percent("2", "3");  // не скомпилируется (проверено Roslyn):
        // error CS0311: Тип "string" не может быть использован как параметр типа "T"
        // в универсальном типе или методе "Statistics.Percent<T>(T, T)".
        // Нет преобразования неявной ссылки из "string" в "System.Numerics.INumber<string>"

        // 5. Обобщённый класс MachineCatalog<T> с ограничением where T : BaseMachine
        WriteLine("\n--- Обобщённый класс MachineCatalog<T> ---");
        MachineCatalog<CuttingMachine> cuttingCatalog = new("Участок распила");
        cuttingCatalog.Add(new CuttingMachine("Распил_4", mainLine, new StandardMode()));
        cuttingCatalog.Add(new CuttingMachine("Распил_5", mainLine, new StandardMode()));

        MachineCatalog<AssemblyMachine> assemblyCatalog = new("Участок сборки");
        assemblyCatalog.Add(new AssemblyMachine("Сборка_2", mainLine, new StandardMode()));

        MachineCatalog<BaseMachine> generalCatalog = new("Весь цех");
        generalCatalog.Add(new CuttingMachine("Распил_6", mainLine, new StandardMode()));

        WriteLine($"{cuttingCatalog.CountWorking()} из {cuttingCatalog.Count} " +
            "станков участка распила работают");
        WriteLine($"cuttingCatalog[1].Describe(): {cuttingCatalog[1].Describe()}" +
            "  <- T без приведения типов");

        // Обобщённый метод TakeAll: U = AssemblyMachine — наследник T = BaseMachine
        generalCatalog.TakeAll(assemblyCatalog);
        WriteLine($"TakeAll(assemblyCatalog): в общем каталоге {generalCatalog.Count} " +
            $"станков, в участке сборки {assemblyCatalog.Count}");

        // MachineCatalog<Part> partCatalog = new("Детали");  // не скомпилируется:
        // error CS0311: Тип "FurnitureWorkshop.Part" не может быть использован как
        // параметр типа "T" в универсальном типе или методе "MachineCatalog<T>".
        // Нет преобразования неявной ссылки из "Part" в "BaseMachine"

        WriteLine("\n=== КОНЕЦ ПРОГРАММЫ ===");
    }
}
