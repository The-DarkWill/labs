namespace FurnitureWorkshop;

// Станок распила.
public class CuttingMachine : BaseMachine
{
    public CuttingMachine(string name, ProductionLine line, IProcessingMode mode)
        : base(name, line, mode)  // вызов конструктора базового класса
    {
        Console.WriteLine($"[cutting] Станок распила создан: {Name}");
    }

    // Правило 4 проверяется в EnsureWorking базового класса
    public override void Process(Part part)
    {
        EnsureWorking();
        Console.WriteLine($"[cutting] Распил детали «{part.Name}» выполнен за " +
            $"{Mode.Passes} проход(ов) (режим: {Mode.Name}).");
        part.PrepareForNextStage();
    }

    // Дополняет метод базового класса вызовом base.Describe()
    public override string Describe() => $"{base.Describe()} — станок распила";

    public override BaseMachine Clone() => new CuttingMachine(Name, Line, Mode);

    // new: СКРЫВАЕТ BaseMachine.GetKind(), а не переопределяет.
    // Через ссылку на BaseMachine вызовется версия базы — раннее связывание.
    public new string GetKind() => "станок распила";
}
