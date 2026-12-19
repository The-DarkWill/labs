namespace FurnitureWorkshop;

// Станок шлифовки. МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ: состояние и поведение —
// от абстрактного BaseMachine, контракт ремонтопригодности — от IRepairable.
// Глубокая копия — конструктором копирования.
public class SandingMachine : BaseMachine, IRepairable
{
    // Зернистость шлифовальной ленты
    public int Grit { get; }

    public SandingMachine()
        : this("Шлифовка_без_имени", new ProductionLine("Резервная линия"), 80, new StandardMode())
    {
        Console.WriteLine("[sanding] Станок шлифовки создан по умолчанию.");
    }

    public SandingMachine(string name, ProductionLine line, int grit, IProcessingMode mode)
        : base(name, line, mode)  // сначала — базовая часть
    {
        Grit = grit;
        Console.WriteLine($"[sanding] Станок шлифовки создан: {Name} (зерно {Grit})");
    }

    // Конструктор копирования: глубокая копия — собственный экземпляр линии
    public SandingMachine(SandingMachine other)
        : base(other.Name, new ProductionLine(other.Line.Name), other.Mode)
    {
        Grit = other.Grit;
        Console.WriteLine($"[sanding] Станок шлифовки скопирован (глубокая копия): {Name}");
    }

    // ПРАВИЛО 2: шлифовка МДФ запрещена — нарушение становится исключением
    public override void Process(Part part)
    {
        EnsureWorking();  // правило 4: BrokenMachineException

        if (part.Material == Material.Mdf)
        {
            throw new MdfSandingException(Name);
        }
        Console.WriteLine($"[sanding] Шлифовка детали «{part.Name}» выполнена за " +
            $"{Mode.Passes} проход(ов) (режим: {Mode.Name}, зерно {Grit}).");
        part.PrepareForNextStage();
    }

    public override string Describe() => $"{base.Describe()} — станок шлифовки";

    public override BaseMachine Clone() => new SandingMachine(this);  // глубокая копия

    // Контракт IRepairable: ремонт — замена шлифовальной ленты
    public void Repair()
    {
        Restore();
        Console.WriteLine("[sanding] Ремонт: заменена шлифовальная лента.");
    }

    public bool NeedsRepair => !IsWorking;
}
