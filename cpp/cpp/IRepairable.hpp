#pragma once

namespace furniture
{

    // Интерфейс «подлежит ремонту»: контракт ремонтопригодности.
    // Реализуют станки; деталь ремонту не подлежит — ей контракт не достаётся.
    class IRepairable
    {
    public:
        virtual ~IRepairable() = default;

        // Отремонтировать объект
        virtual void Repair() = 0;

        // Требуется ли ремонт сейчас
        [[nodiscard]] virtual bool NeedsRepair() const = 0;
    };

}
