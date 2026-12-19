#include "AssemblyMachine.hpp"
#include "IProcessingMode.hpp"
#include "Part.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    AssemblyMachine::AssemblyMachine(std::string_view name,
        std::shared_ptr<ProductionLine> line,
        std::unique_ptr<IProcessingMode> mode)
        : BaseMachine{ name, std::move(line), std::move(mode) }
    {
        std::cout << "[" << TAG << "] Сборочный станок создан: " << GetName() << std::endl;
    }

    void AssemblyMachine::Process(Part& part) const
    {
        // ПРАВИЛО 4: неработающий станок бросает BrokenMachineException
        EnsureWorking();

        std::cout << "[" << TAG << "] Деталь «" << part.GetName() << "» установлена в изделие за "
            << GetMode().Passes() << " проход(ов) (режим: " << GetMode().GetName() << ")."
            << std::endl;
        part.PrepareForNextStage();
    }

    std::string AssemblyMachine::Describe() const
    {
        // замена полностью: BaseMachine::Describe() не вызывается
        return "Сборочный станок «" + std::string(GetName()) + "», инв. № "
            + std::to_string(GetInventoryNumber());
    }

    std::unique_ptr<BaseMachine> AssemblyMachine::Clone() const
    {
        return std::make_unique<AssemblyMachine>(*this);
    }

    // Контракт IRepairable: ремонт — замена сборочной оснастки
    void AssemblyMachine::Repair()
    {
        Restore();
        std::cout << "[" << TAG << "] Ремонт: заменена сборочная оснастка." << std::endl;
    }

    bool AssemblyMachine::NeedsRepair() const
    {
        return !IsWorking();
    }

}
