namespace FurnitureWorkshop;

// Абстрактный базовый класс станка: общие поля и поведение всех станков.
// Метод Process абстрактный — каждый тип станка обрабатывает деталь по-своему.
// Создать объект BaseMachine нельзя — только объект наследника.
public abstract class BaseMachine
{
    // Статическое поле: один счётчик на весь цех, а не на каждый станок
    private static int _lastNumber;

    private readonly int _inventoryNumber;
    private readonly string _name;
    private ProductionLine _line;

    // protected-конструктор: создавать станок может только наследник
    protected BaseMachine(string name, ProductionLine line)
    {
        _inventoryNumber = NextInventoryNumber();
        _name = name;
        _line = line;
        Console.WriteLine($"[machine] Базовая часть создана: {_name} (инв. № {_inventoryNumber})");
    }

    public string Name => _name;

    public int InventoryNumber => _inventoryNumber;

    // protected-свойство: линия нужна наследникам (глубокое копирование),
    // остальному коду доступ не нужен
    protected ProductionLine Line
    {
        get => _line;
        set => _line = value;
    }

    // Статический метод: вызывается через имя класса, без объекта
    public static int NextInventoryNumber() => ++_lastNumber;

    // Абстрактный метод: реализации нет, она есть только у наследников
    public abstract void Process(Part part);

    // Клонирование через базовый класс
    public abstract BaseMachine Clone();

    // Виртуальный метод с реализацией: наследник может дополнить его
    // (base.Describe()) или заменить полностью
    public virtual string Describe() => $"{Header()}, инв. № {_inventoryNumber}";

    // Передача текущего объекта (this) линии
    public void MoveToLine(ProductionLine line) => line.Announce(this);

    // Переименовать линию: общий ресурс — изменение видно всем копиям
    public void RenameLine(string name) => _line.Rename(name);

    // Общая часть описания: нужна наследникам, остальному коду — нет
    protected string Header() => $"{_name} [линия {_line.Name}]";

    // Сравнение по содержимому: станки равны при совпадении инвентарного номера
    public override bool Equals(object? obj) =>
        obj is BaseMachine other && _inventoryNumber == other._inventoryNumber;

    public override int GetHashCode() => _inventoryNumber.GetHashCode();
}
