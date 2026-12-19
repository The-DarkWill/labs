// using static: статические члены доступны без имени класса (Max вместо Math.Max)
using static System.Math;
// Псевдоним длинного типа: вместо List<FurnitureWorkshop.BaseMachine>
using Machines = System.Collections.Generic.List<FurnitureWorkshop.BaseMachine>;
using FurnitureWorkshop;

namespace FurnitureWorkshop;

public class Program
{
    public static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        Console.WriteLine("=== ЛР4, ЧАСТЬ 2. НАСЛЕДОВАНИЕ (C#) ===");

        // 1. Строки: обработка артикула детали
        Console.WriteLine("\n--- Строки ---");
        string kind = "Столешница";
        string materialName = "Дуб";
        string article = kind + " из " + materialName;  // конкатенация
        article += " (партия 7)";                        // дописать в конец
        Console.WriteLine($"Артикул: {article}");

        int pos = article.IndexOf("Дуб", StringComparison.Ordinal);  // поиск
        if (pos >= 0)
        {
            string material = article.Substring(pos, 3);  // подстрока
            Console.WriteLine($"Найден материал: {material} (позиция {pos})");
        }
        if (kind == "Столешница")  // сравнение содержимого
        {
            Console.WriteLine("Сравнение: «Столешница» == «Столешница»");
        }

        // 2. Иерархия и полиморфизм: коллекция через базовый класс
        Console.WriteLine("\n--- Иерархия и полиморфизм ---");
        ProductionLine mainLine = new ProductionLine("Линия-А");

        Machines machines = new()  // псевдоним типа вместо List<BaseMachine>
        {
            new CuttingMachine("Распил_1", mainLine),
            new SandingMachine("Шлифовка_1", mainLine, 120),
            new AssemblyMachine("Сборка_1", mainLine),
        };

        Console.WriteLine($"\nСледующий инвентарный номер: {BaseMachine.NextInventoryNumber()} " +
            "(статический счётчик — один на весь цех)");

        Console.WriteLine("\nОбработка деталей через ссылку на базовый класс:");
        foreach (BaseMachine machine in machines)
        {
            Part part = new Part("Столешница_01", Material.SolidWood);
            machine.Process(part);  // вызывается реализация нужного наследника
        }

        Console.WriteLine("\nDescribe(): переопределение с вызовом base и без неё:");
        foreach (BaseMachine machine in machines)
        {
            Console.WriteLine($"  {machine.Describe()}");
        }

        // using static: Max без имени класса
        Console.WriteLine($"\nМаксимальная зернистость станков: " +
            $"{Max(120, 240)} (using static System.Math)");

        // 3. Конструкторы: по умолчанию через this(...); деструктора нет —
        // память освобождает сборщик мусора
        Console.WriteLine("\n--- Конструкторы ---");
        SandingMachine defaultSander = new SandingMachine();
        SandingMachine moved = defaultSander;  // вторая ссылка на тот же объект

        // 4. Поверхностная копия: MemberwiseClone()
        Console.WriteLine("\n--- Поверхностная копия (MemberwiseClone) ---");
        CuttingMachine cutting = new CuttingMachine("Распил_2", mainLine);
        CuttingMachine shallowCopy = cutting.ShallowCopy();
        shallowCopy.RenameLine("Линия-B");  // меняет ОБЩУЮ линию
        Console.WriteLine($"Оригинал после переименования через копию: {cutting.Describe()}");

        // 5. Глубокая копия: конструктор копирования
        Console.WriteLine("\n--- Глубокая копия (конструктор копирования) ---");
        SandingMachine sanding = new SandingMachine("Шлифовка_3", mainLine, 240);
        BaseMachine deepCopy = sanding.Clone();
        deepCopy.RenameLine("Линия-C");  // меняет только линию копии
        Console.WriteLine($"Оригинал:        {sanding.Describe()}");
        Console.WriteLine($"Глубокая копия:  {deepCopy.Describe()}");

        // 6. this: передача текущего объекта линии
        Console.WriteLine("\n--- this ---");
        sanding.MoveToLine(mainLine);  // станок передаёт себя (this) линии

        // 7. Сравнение по содержимому: Equals и GetHashCode
        Console.WriteLine("\n--- Сравнение по содержимому (Equals и GetHashCode) ---");
        BaseMachine equalCopy = cutting.ShallowCopy();
        Console.WriteLine($"ReferenceEquals(cutting, equalCopy): {ReferenceEquals(cutting, equalCopy)}");
        Console.WriteLine($"cutting.Equals(equalCopy): {cutting.Equals(equalCopy)}" +
            " — разные объекты, но один инвентарный номер");
        Console.WriteLine($"cutting.Equals(sanding): {cutting.Equals(sanding)}");
        Console.WriteLine($"Хеши равных объектов: {cutting.GetHashCode()} и {equalCopy.GetHashCode()}");

        // 8. Клонирование через базовый класс
        Console.WriteLine("\n--- Клонирование через BaseMachine ---");
        Machines clones = new();
        foreach (BaseMachine machine in machines)
        {
            clones.Add(machine.Clone());  // копия нужного типа через ссылку на базу
        }
        Console.WriteLine("Клон шлифовки обрабатывает МДФ — правило 2 работает и у клона:");
        Part mdfPart = new Part("Фасад_МДФ", Material.Mdf);
        clones[1].Process(mdfPart);

        Console.WriteLine("\n=== КОНЕЦ ПРОГРАММЫ ===");
    }
}
