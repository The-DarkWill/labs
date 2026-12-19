namespace FurnitureWorkshop;

// Сборочный станок. sealed: продолжение иерархии не имеет смысла.
// МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ: BaseMachine + контракт IRepairable.
public sealed class AssemblyMachine : BaseMachine, IRepairable
{
    public AssemblyMachine(string name, ProductionLine line, IProcessingMode mode)
        : base(name, line, mode)
    {
        Console.WriteLine($"[assembly] Сборочный станок создан: {Name}");
    }

    public override void Process(Part part)
    {
        EnsureWorking();
        Console.WriteLine($"[assembly] Деталь «{part.Name}» установлена в изделие за " +
            $"{Mode.Passes} проход(ов) (режим: {Mode.Name}).");
        part.PrepareForNextStage();
    }

    // Заменяет метод базового класса полностью, без base.Describe()
    public override string Describe() =>
        $"Сборочный станок «{Name}», инв. № {InventoryNumber}";

    public override BaseMachine Clone() => new AssemblyMachine(Name, Line, Mode);

    // Контракт IRepairable: ремонт — замена сборочной оснастки
    public void Repair()
    {
        Restore();
        Console.WriteLine("[assembly] Ремонт: заменена сборочная оснастка.");
    }

    public bool NeedsRepair => !IsWorking;
}
