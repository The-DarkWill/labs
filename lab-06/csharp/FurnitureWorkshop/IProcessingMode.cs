namespace FurnitureWorkshop;

// Интерфейс объекта поведения: режим обработки станка.
// Контракт без состояния: название и число проходов.
public interface IProcessingMode
{
    // Название режима
    string Name { get; }

    // Число проходов обработки детали
    int Passes { get; }
}
