namespace FurnitureWorkshop;

// Категория заказа: индекс дневного штрафа в массиве цеха (T[] — аналог std::array)
public enum OrderCategory
{
    Standard,   // обычный
    Urgent,     // срочный
    Wholesale,  // оптовый
}

// Заказ мебельному цеху: лежит в LinkedList<T> — очереди заказов.
// Заказ опознаётся парой «заказчик + изделие», поэтому Equals сравнивает
// именно их (LinkedList.Find ищет через Equals); цена, просрочка и статус —
// изменяемое состояние.
public class Order
{
    private readonly string _customer;
    private readonly string _item;
    private readonly Money _price;
    private readonly OrderCategory _category;
    private readonly int _overdueDays;
    private readonly bool _completed;

    public Order(string customer, string item, Money price,
        OrderCategory category, int overdueDays = 0, bool completed = false)
    {
        _customer = customer;
        _item = item;
        _price = price;
        _category = category;
        _overdueDays = overdueDays;
        _completed = completed;
    }

    public string Customer => _customer;

    public string Item => _item;

    // Проекция для MinBy / MaxBy
    public Money Price => _price;

    public OrderCategory Category => _category;

    // Проекция для MaxBy по просрочке
    public int OverdueDays => _overdueDays;

    public bool Completed => _completed;

    // Равенство — по тому, ЧТО это за заказ, а не по текущему состоянию
    public override bool Equals(object? obj) =>
        obj is Order order && _customer == order._customer && _item == order._item;

    // Равные объекты обязаны иметь равные хеш-коды
    public override int GetHashCode() =>
        HashCode.Combine(_customer, _item);

    // АНАЛОГ friend operator<< из ЛР 6: печатает закрытые поля
    public override string ToString() =>
        $"{_customer} («{_item}», {_price}, просрочка {_overdueDays} дн." +
        (_completed ? ", выполнен)" : ")");
}
