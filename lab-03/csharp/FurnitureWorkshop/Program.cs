using System.Runtime.CompilerServices;
using FurnitureWorkshop;

namespace FurnitureWorkshop;

public class Program
{
    public static void Main()
    {
        Console.OutputEncoding = System.Text.Encoding.UTF8;

        Console.WriteLine("=== ЛР3, ЧАСТЬ 1. ПАМЯТЬ ПОД УПРАВЛЕНИЕМ СБОРЩИКА МУСОРА (C#) ===");

        DemonstrateReferencesAndCopies();
        DemonstrateComposition();
        DemonstrateAggregation();
        DemonstrateResourceDisposal();
        DemonstrateGarbageCollection();

        Console.WriteLine("\n=== КОНЕЦ ПРОГРАММЫ ===");
    }

    // Демонстрация 1: ссылки и копии.
    // Присваивание копирует ссылку: изменение через одну переменную
    // видно через другую. Структура копирует значение целиком.
    private static void DemonstrateReferencesAndCopies()
    {
        Console.WriteLine("\n--- Демонстрация 1.1: ссылки и копии (класс) ---");

        Part first = new Part("Столешница", Material.SolidWood);
        Part second = first; // вторая ссылка на ТОТ ЖЕ объект

        second.PrepareForNextStage();

        Console.WriteLine($"first:  {first}");
        Console.WriteLine($"second: {second}");
        Console.WriteLine($"first.IsReadyForNextStage = {first.IsReadyForNextStage} — изменился и «первый» объект");
        Console.WriteLine($"ReferenceEquals(first, second) = {ReferenceEquals(first, second)} — это один объект");

        Console.WriteLine("\n--- Демонстрация 1.2: структура (значение, а не ссылка) ---");

        Dimensions original = new Dimensions { LengthMm = 600, WidthMm = 400 };
        Dimensions copy = original; // копия значения, а не ссылка
        copy.LengthMm = 900;

        Console.WriteLine($"Оригинал: {original}");
        Console.WriteLine($"Копия:    {copy} — оригинал не изменился");
    }

    // Демонстрация 2: композиция.
    // Целое (Product) само создаёт части в своём конструкторе и наружу их не отдаёт.
    private static void DemonstrateComposition()
    {
        Console.WriteLine("\n--- Демонстрация 2: композиция (Product -> Part) ---");
        Console.WriteLine("Создаём изделие. Комплект деталей изделие создаёт само...");

        Product table = new Product("Обеденный стол", ProductType.Table);

        Console.WriteLine("\n[Комплект полный — сборка успешна]");
        table.Assemble();

        Console.WriteLine("\n[Контролёр качества бракует деталь]");
        table.RejectPart("Ножка 3");

        Console.WriteLine("\n[Попытка нарушения правила: сборка с некомплектом]");
        table.Assemble();

        Console.WriteLine(table);
    }

    // Демонстрация 3: агрегация.
    // Деталь создаётся снаружи и передаётся станку готовой;
    // станок не управляет её временем жизни.
    private static void DemonstrateAggregation()
    {
        Console.WriteLine("\n--- Демонстрация 3: агрегация (Machine -> Part) ---");

        Part mdfBoard = new Part("Test_MDF_Board", Material.Mdf);

        {
            Machine sander = new Machine("Sanding_Shop2", MachineType.Sanding);
            sander.AssignPart(mdfBoard);

            Console.WriteLine("\n[Попытка нарушения правила: шлифовка МДФ]");
            sander.StartProcessing();

            Console.WriteLine("\n[Попытка нарушения правила: обработка на сломанном станке]");
            sander.BreakDown();
            sander.StartProcessing();

            Console.WriteLine($"\nВнутри блока: {sander}");
        }

        Console.WriteLine("Вышли из блока. Сообщения об уничтожении станка нет —");
        Console.WriteLine("станок станет мусором и будет собран позже.");
        Console.WriteLine($"Деталь продолжает существовать независимо: {mdfBoard}");
    }

    // Демонстрация 4: освобождение ресурса без деструктора.
    // Dispose() вызывается гарантированно при выходе из блока using.
    private static void DemonstrateResourceDisposal()
    {
        Console.WriteLine("\n--- Демонстрация 4: освобождение ресурса (IDisposable + using) ---");

        using (MachineLog log = new MachineLog("Смена №1"))
        {
            log.Write("Назначена деталь: Столешница");
            log.Write("Операция: шлифовка — выполнена");
        }

        Console.WriteLine("Вышли из блока using — ресурс освобождён гарантированно.");
    }

    // Демонстрация 5: сборщик мусора.
    // Объект без ссылок уничтожается не при выходе из блока, а после сборки мусора.
    private static void DemonstrateGarbageCollection()
    {
        Console.WriteLine("\n--- Демонстрация 5: сборщик мусора (WeakReference) ---");

        WeakReference<Part> watcher = CreateTemporaryPart();
        Console.WriteLine($"Объект жив? {IsAlive(watcher)}");

        GC.Collect();
        GC.WaitForPendingFinalizers();

        Console.WriteLine($"После GC.Collect() объект жив? {IsAlive(watcher)}");
        Console.WriteLine("В ЛР 2 объект на стеке уничтожался ровно в момент выхода из блока;");
        Console.WriteLine("здесь момент уничтожения выбирает сборщик мусора.");
    }

    // Объект создаётся в отдельном методе: в отладочной сборке локальная
    // переменная могла бы удерживать объект до конца Main.
    [MethodImpl(MethodImplOptions.NoInlining)]
    private static WeakReference<Part> CreateTemporaryPart()
    {
        Part temp = new Part("Списанная деталь", Material.Metal);
        return new WeakReference<Part>(temp);
    }

    // Проверка живости вынесена в отдельный метод: временная переменная,
    // в которую TryGetTarget пишет цель, умирает вместе с кадром этого метода
    // и не удерживает объект до вызова GC.Collect().
    [MethodImpl(MethodImplOptions.NoInlining)]
    private static bool IsAlive(WeakReference<Part> watcher) => watcher.TryGetTarget(out _);
}
