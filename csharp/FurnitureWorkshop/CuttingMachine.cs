namespace FurnitureWorkshop;

// Станок распила. Поверхностная копия через MemberwiseClone():
// ссылочные поля копии указывают на те же объекты (общая линия).
public class CuttingMachine : BaseMachine
{
    public CuttingMachine(string name, ProductionLine line)
        : base(name, line)  // вызов конструктора базового класса
    {
        Console.WriteLine($"[cutting] Станок распила создан: {Name}");
    }

    // Поверхностная копия: поля скопированы «как есть» —
    // Line у копии и оригинала указывает на один и тот же объект
    public CuttingMachine ShallowCopy() => (CuttingMachine)MemberwiseClone();

    public override void Process(Part part)
    {
        Console.WriteLine($"[cutting] Распил детали «{part.Name}» выполнен.");
        part.PrepareForNextStage();
    }

    // Дополняет метод базового класса вызовом base.Describe()
    public override string Describe() => $"{base.Describe()} — станок распила";

    public override BaseMachine Clone() => new CuttingMachine(Name, Line);
}
