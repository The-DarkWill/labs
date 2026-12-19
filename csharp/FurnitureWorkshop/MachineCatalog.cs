namespace FurnitureWorkshop;

// Обобщённый класс: каталог станков одного типа.
// Ограничение where T : BaseMachine — аналог requires std::derived_from:
// T обязан быть наследником абстрактного BaseMachine, поэтому каталог
// может вызывать Name, Describe(), IsWorking() без проверок типов.
// Попытка создать MachineCatalog<Part> не скомпилируется.
public class MachineCatalog<T> where T : BaseMachine
{
    private readonly string _name;
    private List<T> _machines = new();

    public MachineCatalog(string name) => _name = name;

    public string Name => _name;

    // Обычный (необобщённый) метод: добавить станок в каталог
    public void Add(T machine) => _machines.Add(machine);

    // Обычное свойство: число станков
    public int Count => _machines.Count;

    // Индексатор: возвращает T — методы конкретного типа доступны без приведений
    public T this[int index] => _machines[index];

    // Обычный метод: число работающих станков
    public int CountWorking()
    {
        int count = 0;
        foreach (T machine in _machines)
        {
            if (machine.IsWorking)
            {
                ++count;
            }
        }

        return count;
    }

    // АНАЛОГ ДРУЖЕСТВЕННОСТИ: модификатор internal.
    // Друзей в C# нет, а MachineCatalog<BaseMachine> и MachineCatalog<U> —
    // разные закрытые типы: приватные члены одного другому недоступны.
    // internal открывает метод всей сборке (и всем инстанциациям каталога),
    // но скрывает его от внешнего кода. Точнее друга — только атрибут
    // [InternalsVisibleTo] ("дружественная сборка").
    internal List<T> ReleaseAll()
    {
        List<T> released = _machines;
        _machines = new List<T>();
        return released;
    }

    // ОБОБЩЁННЫЙ МЕТОД: свой параметр U помимо параметра класса T.
    // Переносит в себя все станки из каталога более узкого типа U.
    // IEnumerable ковариантен, поэтому List<U> при U : T читается как список T.
    public void TakeAll<U>(MachineCatalog<U> other) where U : T =>
        _machines.AddRange(other.ReleaseAll());
}
