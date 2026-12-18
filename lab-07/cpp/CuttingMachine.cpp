#include "CuttingMachine.hpp"
#include "IProcessingMode.hpp"
#include "Part.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    CuttingMachine::CuttingMachine(std::string_view name,
        std::shared_ptr<ProductionLine> line,
        std::unique_ptr<IProcessingMode> mode)
        : BaseMachine{ name, std::move(line), std::move(mode) }  // вызов конструктора базы
    {
        std::cout << "[" << TAG << "] Станок распила создан: " << GetName() << std::endl;
    }

    void CuttingMachine::Process(Part& part) const
    {
        // ПРАВИЛО 4: неработающий станок бросает BrokenMachineException
        EnsureWorking();

        std::cout << "[" << TAG << "] Распил детали «" << part.GetName() << "» выполнен за "
            << GetMode().Passes() << " проход(ов) (режим: " << GetMode().GetName() << ")."
            << std::endl;
        part.PrepareForNextStage();
    }

    std::string CuttingMachine::Describe() const
    {
        // дополняет версию базового класса явным вызовом
        return BaseMachine::Describe() + " — станок распила";
    }

    std::unique_ptr<BaseMachine> CuttingMachine::Clone() const
    {
        return std::make_unique<CuttingMachine>(*this);
    }

}
