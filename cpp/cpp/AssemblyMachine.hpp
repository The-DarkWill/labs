#pragma once
#include "BaseMachine.hpp"
#include "IRepairable.hpp"

namespace furniture
{

    class Part;

    // Сборочный станок. final: от него не наследуются.
    // МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ: BaseMachine + контракт IRepairable.
    class AssemblyMachine final : public BaseMachine, public IRepairable
    {
    public:
        AssemblyMachine(std::string_view name,
            std::shared_ptr<ProductionLine> line,
            std::unique_ptr<IProcessingMode> mode);

        ~AssemblyMachine() noexcept override = default;

        void Process(Part& part) const override;

        // Заменяет метод базового класса полностью, без вызова версии базы
        std::string Describe() const override;

        std::unique_ptr<BaseMachine> Clone() const override;

        // IRepairable: контракт ремонтопригодности
        void Repair() override;
        [[nodiscard]] bool NeedsRepair() const override;

    private:
        static constexpr auto TAG = "assembly";
    };

}
