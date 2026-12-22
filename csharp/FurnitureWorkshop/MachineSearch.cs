namespace FurnitureWorkshop;

// Статический класс: две перегруженные функции поиска станка.
// Имя одно — Find, списки параметров разные: версию выбирает компилятор
// по типам аргументов (статический полиморфизм).
public static class MachineSearch
{
    // Перегрузка 1: найти станок по названию
    public static BaseMachine? Find(List<BaseMachine> machines, string name)
    {
        foreach (BaseMachine machine in machines)
        {
            if (machine.Name == name)
            {
                return machine;
            }
        }

        return null;
    }

    // Перегрузка 2: найти станок по инвентарному номеру
    public static BaseMachine? Find(List<BaseMachine> machines, int inventoryNumber)
    {
        foreach (BaseMachine machine in machines)
        {
            if (machine.InventoryNumber == inventoryNumber)
            {
                return machine;
            }
        }

        return null;
    }
}
