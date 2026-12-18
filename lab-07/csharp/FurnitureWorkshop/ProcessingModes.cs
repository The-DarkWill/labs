namespace FurnitureWorkshop;

// Стандартный режим: полная обработка, два прохода.
public sealed class StandardMode : IProcessingMode
{
    public string Name => "стандартный";

    public int Passes => 2;
}

// Ускоренный режим: один проход, быстрее, но грубее.
public sealed class FastMode : IProcessingMode
{
    public string Name => "ускоренный";

    public int Passes => 1;
}
