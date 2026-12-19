namespace FurnitureWorkshop;

// Станок выполняет одну технологическую операцию над назначенной деталью.
// Агрегация: деталь создаётся снаружи и передаётся готовой.
// Станок хранит ссылку, но временем жизни детали не управляет.
public class Machine
{
    private readonly string _name;
    private readonly MachineType _type;
    private MachineState _state = MachineState.Working;
    private Part? _currentPart;

    public Machine(string name, MachineType type)
    {
        _name = name;
        _type = type;
        Console.WriteLine($"[machine] Создан станок: {name}");
    }

    public string Name => _name;

    public MachineType Type => _type;

    public MachineState State => _state;

    // Назначить деталь для обработки
    public void AssignPart(Part part)
    {
        _currentPart = part;
        Console.WriteLine($"[machine] {_name}: назначена деталь для обработки.");
    }

    // Запустить обработку детали с проверкой правил
    public void StartProcessing()
    {
        // Правило 4: работоспособность станка.
        // Сломанный станок или станок на ТО обрабатывать детали не может.
        if (_state != MachineState.Working)
        {
            Console.WriteLine($"[Ошибка] Станок {_name} не может работать (состояние: {_state}). Требуется ремонт/ТО.");
            return;
        }

        if (_currentPart == null)
        {
            Console.WriteLine($"[Ошибка] Станок {_name}: деталь не назначена.");
            return;
        }

        // Правило 2: запрет шлифовки МДФ — разрушает защитный слой плиты.
        if (_type == MachineType.Sanding && _currentPart.Material == Material.Mdf)
        {
            Console.WriteLine($"[Ошибка] Станок {_name}: шлифовка МДФ запрещена. Деталь отправлена в брак.");
            _currentPart = null;
            return;
        }

        Console.WriteLine($"[machine] {_name}: деталь {_currentPart.Name} успешно обработана.");
        _currentPart.PrepareForNextStage();
        _currentPart = null;
    }

    // Перевести станок в состояние поломки
    public void BreakDown()
    {
        _state = MachineState.Broken;
        Console.WriteLine($"[machine] {_name} сломан!");
    }

    public override string ToString()
    {
        string partName = _currentPart?.Name ?? "—";
        return $"Станок {_name}, тип: {_type}, состояние: {_state}, текущая деталь: {partName}";
    }
}
