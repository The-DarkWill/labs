#include "CuttingMachine.hpp"
#include "Part.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    CuttingMachine::CuttingMachine(std::string_view name, std::shared_ptr<ProductionLine> line)
        : BaseMachine{ name, std::move(line) }  // вызов конструктора базы — в списке инициализации
    {
        std::cout << "[" << TAG << "] Станок распила создан: " << GetName() << std::endl;
    }

    void CuttingMachine::Process(Part& part) const
    {
        std::cout << "[" << TAG << "] Распил детали «" << part.GetName()
            << "» выполнен." << std::endl;
        part.PrepareForNextStage();
    }

    std::string CuttingMachine::Describe() const
    {
        // дополняет версию базового класса явным вызовом
        return BaseMachine::Describe() + " — станок распила";
    }

    std::unique_ptr<BaseMachine> CuttingMachine::Clone() const
    {
        // копирующий конструктор CuttingMachine сгенерирован правилом нуля
        return std::make_unique<CuttingMachine>(*this);
    }

}
