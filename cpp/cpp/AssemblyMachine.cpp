#include "AssemblyMachine.hpp"
#include "Part.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    AssemblyMachine::AssemblyMachine(std::string_view name, std::shared_ptr<ProductionLine> line)
        : BaseMachine{ name, std::move(line) }
    {
        std::cout << "[" << TAG << "] Сборочный станок создан: " << GetName() << std::endl;
    }

    void AssemblyMachine::Process(Part& part) const
    {
        std::cout << "[" << TAG << "] Деталь «" << part.GetName()
            << "» установлена в изделие." << std::endl;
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

}
