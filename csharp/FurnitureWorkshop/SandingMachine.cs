namespace FurnitureWorkshop;

// Станок шлифовки. Глубокая копия — конструктором копирования:
// копия получает собственный экземпляр линии.
public class SandingMachine : BaseMachine
{
    // Зернистость шлифовальной ленты
    public int Grit { get; }

    // this(...): конструктор по умолчанию передаёт работу
    // другому конструктору этого же класса
    public SandingMachine()
        : this("Шлифовка_без_имени", new ProductionLine("Резервная линия"), 80)
    {
        Console.WriteLine("[sanding] Станок шлифовки создан по умолчанию.");
    }

    public SandingMachine(string name, ProductionLine line, int grit)
        : base(name, line)  // сначала — базовая часть
    {
        Grit = grit;
        Console.WriteLine($"[sanding] Станок шлифовки создан: {Name} (зерно {Grit})");
    }

    // Конструктор копирования: глубокая копия — собственный экземпляр линии
    public SandingMachine(SandingMachine other)
        : base(other.Name, new ProductionLine(other.Line.Name))
    {
        Grit = other.Grit;
        Console.WriteLine($"[sanding] Станок шлифовки скопирован (глубокая копия): {Name}");
    }

    // ПРАВИЛО 2 предметной области: запрет шлифовки МДФ
    public override void Process(Part part)
    {
        if (part.Material == Material.Mdf)
        {
            Console.WriteLine($"[Ошибка] {Name}: шлифовка МДФ запрещена. Деталь отправлена в брак.");
            return;
        }
        Console.WriteLine($"[sanding] Шлифовка детали «{part.Name}» выполнена (зерно {Grit}).");
        part.PrepareForNextStage();
    }

    public override BaseMachine Clone() => new SandingMachine(this);  // глубокая копия
}
