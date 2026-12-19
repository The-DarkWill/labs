namespace FurnitureWorkshop;

// Цех: хранение объектов переведено на коллекции .NET.
// T[]                  — дневной штраф по категориям заказа (размер всегда 3);
// List<BaseMachine>    — парк станков (базовый и производные классы рядом);
// LinkedList<Order>    — очередь заказов: встают в конец, уходят из середины;
// SortedDictionary     — долги заказчиков: поиск по ключу, обход по алфавиту.
public class Workshop
{
    private readonly Money[] _dailyFines;
    private readonly List<BaseMachine> _machines = new();
    private LinkedList<Order> _orders = new();
    private readonly SortedDictionary<string, Money> _debts = new();
    private readonly int _overdueLimit = 10;  // льготные дни просрочки

    public Workshop(Money[] dailyFines) => _dailyFines = dailyFines;

    public void AddMachine(BaseMachine machine) => _machines.Add(machine);

    // Добавить в конец очереди
    public void AcceptOrder(Order order) => _orders.AddLast(order);

    // Нет ключа — положить, есть — сложить: SortedDictionary[ключ] += сумма
    public void AddDebt(string customer, Money amount)
    {
        if (_debts.TryGetValue(customer, out Money? current))
        {
            _debts[customer] = current + amount;
        }
        else
        {
            _debts[customer] = amount;
        }
    }

    public List<BaseMachine> Machines => _machines;

    public LinkedList<Order> Orders => _orders;

    public SortedDictionary<string, Money> Debts => _debts;

    public Money[] DailyFines => _dailyFines;

    // АЛГОРИТМ sort: List.Sort с лямбдой-сравнителем — парк по имени
    public void SortMachinesByName() =>
        _machines.Sort((left, right) =>
            string.Compare(left.Name, right.Name, StringComparison.CurrentCulture));

    // ОЧЕРЕДЬ не умеет сортироваться: OrderByDescending возвращает ленивую
    // последовательность, из неё собирается новая очередь
    public void PrioritizeOrders() =>
        _orders = new LinkedList<Order>(
            _orders.OrderByDescending(order => order.OverdueDays));

    // АНАЛОГ find_if: List.Find с лямбдой — поиск станка по имени
    public BaseMachine? FindMachine(string name) =>
        _machines.Find(machine => machine.Name == name);

    // АНАЛОГИ min_element / max_element: MinBy / MaxBy с проекцией
    public Order? CheapestOrder() => _orders.MinBy(order => order.Price);

    public Order? MostOverdueOrder() => _orders.MaxBy(order => order.OverdueDays);

    // АНАЛОГ copy_if: Where + ToList — просроченные невыполненные заказы
    public List<Order> OverdueOrders() =>
        _orders.Where(order => order.OverdueDays > 0 && !order.Completed).ToList();

    // АНАЛОГ copy: снимок очереди целиком
    public List<Order> ArchiveOrders() => _orders.ToList();

    // АНАЛОГ transform: Select — штраф по каждому заказу (ставка × дни)
    public Money[] Fines() =>
        _orders.Select(order => _dailyFines[(int)order.Category] * order.OverdueDays)
            .ToArray();

    // АНАЛОГ any_of: есть ли заказ с просрочкой больше месяца
    public bool HasLongOverdue() => _orders.Any(order => order.OverdueDays > 30);

    // АНАЛОГ find + erase: LinkedList.Find ищет через Equals, Remove убирает узел
    public void RemoveOrder(Order order)
    {
        LinkedListNode<Order>? node = _orders.Find(order);
        if (node is not null)
        {
            _orders.Remove(node);
        }
    }

    // Выполненные заказы покидают очередь (аналог std::erase_if)
    public int DropCompleted()
    {
        int removed = _orders.Count(order => order.Completed);
        _orders = new LinkedList<Order>(_orders.Where(order => !order.Completed));
        return removed;
    }

    // Списание окончательно сломанных станков: RemoveAll на списке
    public int WriteOffBrokenMachines() =>
        _machines.RemoveAll(machine => !machine.IsWorking);

    // Захват [this] из C++-части здесь не нужен: лямбда в методе и так
    // видит поля объекта — читает _overdueLimit без явного захвата
    public int CountOverdue() =>
        _orders.Count(order => order.OverdueDays > _overdueLimit);

    public int CountBroken() => _machines.Count(machine => !machine.IsWorking);

    // АНАЛОГ views::filter | views::transform: Where + Select — лениво,
    // перечисление вычисляется при обходе, копий словаря не создаёт
    public IEnumerable<string> DebtorsOver(Money threshold) =>
        _debts.Where(entry => entry.Value.CompareTo(threshold) > 0)
            .Select(entry => entry.Key);
}
