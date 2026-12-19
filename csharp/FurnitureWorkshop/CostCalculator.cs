namespace FurnitureWorkshop;

// АНАЛОГ std::function в поле: поведение — одна функция, поэтому
// отдельный интерфейс не нужен; политику задаёт лямбда, и её можно
// заменить другой лямбдой (сравнение с объектом поведения из ЛР 5 —
// интерфейс IProcessingMode — в отчёте).
public class CostCalculator
{
    // Поле-поведение: принимает заказ, возвращает итоговую стоимость
    private Func<Order, Money> _policy;

    public CostCalculator(Func<Order, Money> policy) => _policy = policy;

    // Поведение можно заменить другой лямбдой
    public void SetPolicy(Func<Order, Money> policy) => _policy = policy;

    public Money CostFor(Order order) => _policy(order);
}
