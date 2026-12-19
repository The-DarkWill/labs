namespace FurnitureWorkshop;

// Абстрактный базовый класс станка: общие поля и поведение всех станков.
// Метод Process абстрактный — каждый тип станка обрабатывает деталь по-своему.
public abstract class BaseMachine : IComparable<BaseMachine>
{
    // Статическое поле: один счётчик на весь цех, а не на каждый станок
    private static int _lastNumber;

    private readonly int _inventoryNumber;
    private readonly string _name;
    private ProductionLine _line;
    private IProcessingMode _mode;   // объект поведения
    private bool _working = true;

    // protected-конструктор: создавать станок может только наследник
    protected BaseMachine(string name, ProductionLine line, IProcessingMode mode)
    {
        _inventoryNumber = NextInventoryNumber();
        _name = name;
        _line = line;
        _mode = mode;
        Console.WriteLine($"[machine] Базовая часть создана: {_name} (инв. № {_inventoryNumber})");
    }

    public string Name => _name;

    public int InventoryNumber => _inventoryNumber;

    // protected-свойство: линия нужна наследникам (глубокое копирование)
    protected ProductionLine Line
    {
        get => _line;
        set => _line = value;
    }

    // Режим обработки (объект поведения): нужен наследникам в Process
    protected IProcessingMode Mode => _mode;

    // Работоспособность: открыта — нужна каталогу (CountWorking) и контракту IRepairable
    public bool IsWorking => _working;

    // Статический метод: вызывается через имя класса, без объекта
    public static int NextInventoryNumber() => ++_lastNumber;

    // Абстрактный метод: реализации нет, она есть только у наследников
    public abstract void Process(Part part);

    // Клонирование через базовый класс
    public abstract BaseMachine Clone();

    // Виртуальный метод с реализацией: наследник может дополнить
    // (base.Describe()) или заменить полностью
    public virtual string Describe() => $"{Header()}, инв. № {_inventoryNumber}";

    // Передача текущего объекта (this) линии
    public void MoveToLine(ProductionLine line) => line.Announce(this);

    // Переименовать линию: общий ресурс — изменение видно всем копиям
    public void RenameLine(string name) => _line.Rename(name);

    // Перевести станок в состояние поломки (правило 4)
    public void BreakDown()
    {
        _working = false;
        Console.WriteLine($"[machine] {_name} сломан!");
    }

    // Динамическое конфигурирование: подмена объекта поведения во время работы
    public void SetMode(IProcessingMode mode) => _mode = mode;

    // Невиртуальный метод: РАННЕЕ связывание — выбирается по типу ссылки.
    // Наследник может скрыть его словом new.
    public string GetKind() => "станок";

    // Общая часть описания: нужна наследникам, остальному коду — нет
    protected string Header() => $"{_name} [линия {_line.Name}]";

    // ПРАВИЛО 4: неработающий станок бросает BrokenMachineException
    protected void EnsureWorking()
    {
        if (!_working)
        {
            throw new BrokenMachineException(_name);
        }
    }

    // Вернуть станок в рабочее состояние (вызывается из Repair)
    protected void Restore() => _working = true;

    // IComparable: сортировка по инвентарному номеру
    public int CompareTo(BaseMachine? other) =>
        other is null ? 1 : _inventoryNumber.CompareTo(other._inventoryNumber);
}
