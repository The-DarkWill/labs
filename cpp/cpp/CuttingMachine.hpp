#pragma once
#include "BaseMachine.hpp"

namespace furniture
{

    class Part;

    // Станок распила. Правило нуля: специальные операции не написаны —
    // компилятор генерирует их сам. Копия такого станка по умолчанию
    // делит линию с оригиналом (поверхностное копирование).
    class CuttingMachine : public BaseMachine
    {
    public:
        CuttingMachine(std::string_view name, std::shared_ptr<ProductionLine> line);

        void Process(Part& part) const override;

        // Дополняет метод базового класса вызовом BaseMachine::Describe()
        std::string Describe() const override;

        std::unique_ptr<BaseMachine> Clone() const override;

    private:
        static constexpr auto TAG = "cutting";
    };

}
