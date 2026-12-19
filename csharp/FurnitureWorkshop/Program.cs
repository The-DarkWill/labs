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
        OutputEncoding = System.Text.Encoding.UTF8;  // без Console благодаря using static

        WriteLine("=== ЛР5, ЧАСТЬ 2. ПОЛИМОРФИЗМ (C#) ===");

        // 1. Иерархия + статическое конфигурирование:
        // режим задаётся при создании и дальше не меняется
        WriteLine("\n--- Иерархия и статическое конфигурирование ---");
        ProductionLine mainLine = new ProductionLine("Линия-А");

        // Machines — псевдоним List<BaseMachine> (директива using выше)
        Machines machines = new()
        {
            new CuttingMachine("Распил_1", mainLine, new FastMode()),
            new SandingMachine("Шлифовка_1", mainLine, 120, new StandardMode()),
            new AssemblyMachine("Сборка_1", mainLine, new StandardMode()),
        };

        WriteLine($"\nСледующий инвентарный номер: {BaseMachine.NextInventoryNumber()} " +
            "(статический счётчик — один на весь цех)");

        WriteLine("\nОбработка деталей через ссылку на базовый класс:");
        foreach (BaseMachine machine in machines)
        {
            Part part = new Part("Столешница_01", Material.SolidWood);
            machine.Process(part);
        }

        // 2. Раннее и позднее связывание: new против override
        WriteLine("\n--- Раннее и позднее связывание ---");
        BaseMachine item = new CuttingMachine("Распил_2", mainLine, new StandardMode());
        WriteLine($"item.GetKind():  {item.GetKind()}  " +
            "<- скрытый new: раннее связывание, по типу ссылки");
        WriteLine($"item.Describe(): {item.Describe()}  " +
            "<- override: позднее связывание, по типу объекта");

        CuttingMachine concrete = new CuttingMachine("Распил_3", mainLine, new StandardMode());
        WriteLine($"concrete.GetKind(): {concrete.GetKind()}  " +
            "<- тот же вызов по ссылке наследника");

        // 3. Динамическое конфигурирование: подмена объекта поведения
        WriteLine("\n--- Динамическое конфигурирование (SetMode) ---");
        Part chair = new Part("Ножка_1", Material.SolidWood);
        WriteLine("Было:  ");
        machines[1].Process(chair);
        // цех перешёл на ускоренный режим — поведение станка изменилось
        machines[1].SetMode(new FastMode());
        WriteLine("Стало: ");
        machines[1].Process(chair);

        // 4. Исключения: правило 2 + finally
        WriteLine("\n--- Исключения: правило 2 и finally ---");
        Part mdfPart = new Part("Фасад_МДФ", Material.Mdf);
        try  // защищённый блок
        {
            machines[1].Process(mdfPart);  // бросит MdfSandingException
        }
        catch (MdfSandingException error)  // частный тип — первым
        {
            WriteLine($"Нарушение правила 2: {error.Message}");
        }
        catch (WoodworkException error)    // общий тип — последним
        {
            WriteLine($"Нарушение правила: {error.Message}");
        }
        finally  // выполняется при любом исходе — и после успеха, и после исключения
        {
            WriteLine("[log] Попытка шлифовки зафиксирована (finally)");
        }

        // 5. Правило 4 + операторы is и as + ремонт через интерфейс
        WriteLine("\n--- Правило 4, операторы is и as, IRepairable ---");
        machines[1].BreakDown();
        try
        {
            machines[1].Process(chair);
        }
        catch (BrokenMachineException error)
        {
            WriteLine($"Нарушение правила 4: {error.Message}");
        }
        finally
        {
            WriteLine("[log] Попытка обработки зафиксирована (finally)");
        }

        if (machines[1] is IRepairable repairable)  // is: проверка типа с привязкой
        {
            repairable.Repair();  // станок реализует IRepairable — чиним
        }
        WriteLine("После ремонта: ");
        machines[1].Process(chair);

        var maybeRepairable = machines[0] as IRepairable;  // as: null, если не реализует
        WriteLine(maybeRepairable is null
            ? "Распил_1: контракт IRepairable не реализует — ремонтом не занимается."
            : "Распил_1 ремонтопригоден.");

        // 6. IComparable: сортировка по инвентарному номеру
        WriteLine("\n--- IComparable: сортировка по инвентарному номеру ---");
        Machines clones = new();
        foreach (BaseMachine machine in machines)
        {
            clones.Add(machine.Clone());  // копия нужного типа через ссылку на базу
        }
        clones.Reverse();
        WriteLine("До сортировки:  " +
            string.Join(", ", clones.ConvertAll(machine => machine.InventoryNumber)));
        clones.Sort();  // Sort знает только о IComparable
        WriteLine("После Sort():   " +
            string.Join(", ", clones.ConvertAll(machine => machine.InventoryNumber)));

        WriteLine("\n=== КОНЕЦ ПРОГРАММЫ ===");
    }
}
