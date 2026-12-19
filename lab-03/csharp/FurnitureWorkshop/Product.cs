namespace FurnitureWorkshop;

// Изделие — готовая мебель, собираемая из комплекта деталей.
// Композиция: целое само создаёт части в своём конструкторе
// и наружу их не отдаёт — работать с ними можно только через методы изделия.
public class Product
{
    private readonly string _name;
    private readonly ProductType _type;
    private readonly List<Part> _parts = new();

    public Product(string name, ProductType type)
    {
        _name = name;
        _type = type;

        switch (type)
        {
            case ProductType.Table:
                CreatePart("Столешница");
                CreatePart("Ножка 1");
                CreatePart("Ножка 2");
                CreatePart("Ножка 3");
                CreatePart("Ножка 4");
                break;
            case ProductType.Chair:
                CreatePart("Сиденье");
                CreatePart("Спинка");
                CreatePart("Ножка 1");
                CreatePart("Ножка 2");
                CreatePart("Ножка 3");
                CreatePart("Ножка 4");
                break;
            case ProductType.Wardrobe:
                CreatePart("Боковина 1");
                CreatePart("Боковина 2");
                CreatePart("Крышка");
                CreatePart("Дно");
                CreatePart("Задняя стенка");
                CreatePart("Дверца 1");
                CreatePart("Дверца 2");
                CreatePart("Полка 1");
                CreatePart("Полка 2");
                CreatePart("Цоколь");
                break;
        }

        Console.WriteLine($"[product] Изделие {_name} создано. Деталей в комплекте: {_parts.Count}.");
    }

    public string Name => _name;

    public ProductType Type => _type;

    public int PartsCount => _parts.Count;

    // Правило 6: комплектность при сборке.
    // Для стола требуется 5 деталей, для стула — 6, для шкафа — 10.
    public static int RequiredPartsCount(ProductType type) => type switch
    {
        ProductType.Table => 5,
        ProductType.Chair => 6,
        ProductType.Wardrobe => 10,
        _ => 0,
    };

    // Контролёр качества забраковал деталь — она окончательно изымается из комплекта.
    public void RejectPart(string partName)
    {
        int removed = _parts.RemoveAll(part => part.Name == partName);
        if (removed > 0)
        {
            Console.WriteLine($"[product] Деталь {partName} забракована контролёром и изъята из комплекта {_name}.");
        }
        else
        {
            Console.WriteLine($"[Ошибка] Детали {partName} нет в комплекте изделия {_name}.");
        }
    }

    // Собрать изделие из комплекта с проверкой комплектности
    public void Assemble()
    {
        int required = RequiredPartsCount(_type);
        if (_parts.Count < required)
        {
            Console.WriteLine($"[Ошибка] Сборка невозможна! Неполный комплект для {_name}. Требуется: {required}, есть: {_parts.Count}");
            return;
        }

        Console.WriteLine($"[product] Изделие {_name} собрано из {_parts.Count} деталей.");
    }

    public override string ToString() =>
        $"Изделие {_name}, тип: {_type}, деталей в комплекте: {_parts.Count}";

    private void CreatePart(string partName)
    {
        Material material = _type == ProductType.Wardrobe ? Material.Mdf : Material.SolidWood;
        _parts.Add(new Part(partName, material));
    }
}
