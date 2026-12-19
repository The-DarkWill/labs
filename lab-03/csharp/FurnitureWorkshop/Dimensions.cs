namespace FurnitureWorkshop;

// Размеры детали — маленькое значение без собственной «личности».
// Структура ведёт себя как объект в C++: присваивание копирует значение целиком.
public struct Dimensions
{
    public int LengthMm;
    public int WidthMm;

    public override string ToString() => $"{LengthMm}x{WidthMm} мм";
}
