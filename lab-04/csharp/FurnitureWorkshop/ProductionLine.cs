namespace FurnitureWorkshop;

// Производственная линия — общий ресурс цеха.
// Несколько станков могут быть закреплены за одной линией;
// поверхностная копия станка делит линию с оригиналом.
public class ProductionLine
{
    private string _name;

    public ProductionLine(string name)
    {
        _name = name;
    }

    public string Name => _name;

    // Переименовать линию: изменение видно всем, кто делит этот объект
    public void Rename(string name) => _name = name;

    // Линия печатает, какой станок на ней закреплён
    public void Announce(BaseMachine machine) =>
        Console.WriteLine($"[line] Линия «{_name}»: закреплён станок «{machine.Name}»");
}
