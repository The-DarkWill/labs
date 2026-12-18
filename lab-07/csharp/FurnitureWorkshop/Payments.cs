namespace FurnitureWorkshop;

// АНАЛОГ std::variant + std::visit: сумма наборов типов фиксирована,
// каждый способ оплаты — свой наследник со своими данными.
// switch по объекту проверяет варианты; в C#, в отличие от sealed-иерархии
// Java, компилятор не требует полноты — отсюда ветка по умолчанию.
public abstract record Payment;

public record Cash(Money Amount) : Payment;

public record Card(Money Amount, string LastDigits) : Payment;

public record Installment(Money Amount, int Months) : Payment;

public static class Payments
{
    public static string Describe(Payment payment) => payment switch
    {
        Cash cash => $"наличными {cash.Amount}",
        Card card => $"картой *{card.LastDigits} {card.Amount}",
        Installment installment => $"рассрочка: {installment.Amount} на " +
            $"{installment.Months} мес.",
        _ => throw new ArgumentOutOfRangeException(nameof(payment)),
    };
}
