using System.Numerics;

namespace FurnitureWorkshop;

public static class Statistics
{
    // Обобщённый метод с ограничением INumber<T> (.NET 7+): T — любой числовой тип.
    // Аналог концепта Numeric из части 1: попытка вызвать Percent со строкой
    // не компилируется, а не падает где-то внутри.
    public static double Percent<T>(T part, T whole) where T : INumber<T>
    {
        if (whole == T.Zero)
        {
            throw new ArgumentException("Percent: whole == 0", nameof(whole));
        }

        return double.CreateChecked(part) / double.CreateChecked(whole) * 100.0;
    }
}
