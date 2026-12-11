namespace FurnitureWorkshop;

// Деталь — промежуточный продукт производства.
// В C# объект живёт в куче, а переменная хранит ссылку на него.
public class Part
{
    private readonly string _name;
    private readonly Material _material;
    private bool _isReadyForNextStage;

    public Part(string name, Material material)
    {
        _name = name;
        _material = material;
        _isReadyForNextStage = false;
        Console.WriteLine($"[part] Создана деталь: {name}");
    }

    public string Name => _name;

    public Material Material => _material;

    public bool IsReadyForNextStage => _isReadyForNextStage;

    // Перевести деталь в состояние готовности к следующему этапу
    public void PrepareForNextStage()
    {
        _isReadyForNextStage = true;
        Console.WriteLine($"[part] {_name} подготовлена к следующему этапу.");
    }

    public override string ToString()
    {
        string readiness = _isReadyForNextStage ? "да" : "нет";
        return $"Деталь {_name}, материал: {_material}, готова к следующему этапу: {readiness}";
    }
}
