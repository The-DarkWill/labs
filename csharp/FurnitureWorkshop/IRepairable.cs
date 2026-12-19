namespace FurnitureWorkshop;

// Интерфейс «подлежит ремонту»: контракт ремонтопригодности.
// Реализуют станки; деталь ремонту не подлежит — ей контракт не достаётся.
public interface IRepairable
{
    // Отремонтировать объект
    void Repair();

    // Требуется ли ремонт сейчас
    bool NeedsRepair { get; }
}
