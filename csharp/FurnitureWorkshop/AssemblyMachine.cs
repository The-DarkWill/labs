namespace FurnitureWorkshop;

// Сборочный станок. sealed: продолжение иерархии не имеет смысла —
// от сборочного станка наследоваться нельзя.
public sealed class AssemblyMachine : BaseMachine
{
    public AssemblyMachine(string name, ProductionLine line)
        : base(name, line)
    {
        Console.WriteLine($"[assembly] Сборочный станок создан: {Name}");
    }

    public override void Process(Part part)
    {
        Console.WriteLine($"[assembly] Деталь «{part.Name}» установлена в изделие.");
        part.PrepareForNextStage();
    }

    // Заменяет метод базового класса полностью, без base.Describe()
    public override string Describe() =>
        $"Сборочный станок «{Name}», инв. № {InventoryNumber}";

    public override BaseMachine Clone() => new AssemblyMachine(Name, Line);
}
