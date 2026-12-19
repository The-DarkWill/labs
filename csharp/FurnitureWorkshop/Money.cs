namespace FurnitureWorkshop;

// Денежная сумма: копейки закрыты, арифметика и сравнения — перегруженные операторы.
// В C# оператор — это public static метод класса; составной += отдельно
// не перегружают: компилятор строит его из operator+.
// == и != обязательно перегружаются парой и требуют переопределения
// Equals и GetHashCode (иначе компилятор выдаёт предупреждения).
// IComparable: сортировка и MinBy/MaxBy сравнивают по копейкам.
public class Money : IComparable<Money>
{
    private readonly long _kopecks;

    public Money(long rubles, int kopecks = 0)
        : this(rubles * 100 + kopecks)
    {
    }

    private Money(long kopecks) => _kopecks = kopecks;

    // Арифметический оператор: сумма стоимостей и штрафов
    public static Money operator +(Money left, Money right) =>
        new(left._kopecks + right._kopecks);

    // Цена * количество
    public static Money operator *(Money price, int count) =>
        new(price._kopecks * count);

    // Чтобы работало и 12 * price
    public static Money operator *(int count, Money price) => price * count;

    // Сравнение на равенство: по копейкам, с учётом null
    public static bool operator ==(Money? left, Money? right) =>
        left?.Equals(right) ?? right is null;

    // != обязан быть парой к ==
    public static bool operator !=(Money? left, Money? right) => !(left == right);

    // == опирается на Equals: логика равенства в одном месте
    public override bool Equals(object? obj) =>
        obj is Money money && _kopecks == money._kopecks;

    // Равные объекты обязаны иметь равные хеш-коды
    public override int GetHashCode() => _kopecks.GetHashCode();

    // АНАЛОГ friend operator<<: в C# вывод объекта в поток идёт через
    // переопределение ToString — интерполяция и WriteLine вызывают её сами.
    public override string ToString() => $"{_kopecks / 100},{_kopecks % 100:D2} руб.";

    // IComparable: сумма больше, если копеек больше
    public int CompareTo(Money? other) =>
        other is null ? 1 : _kopecks.CompareTo(other._kopecks);

    // АНАЛОГ std::span: «окно» на чужие элементы, ничем не владеет.
    // Принимает массив целиком и часть массива через AsSpan.
    public static Money Total(ReadOnlySpan<Money> amounts)
    {
        Money sum = new(0);
        foreach (Money amount in amounts)
        {
            sum += amount;
        }

        return sum;
    }
}
