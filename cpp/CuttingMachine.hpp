#pragma once
#include "BaseMachine.hpp"

namespace furniture
{

    class Part;

    // Станок распила. Правило нуля: специальные операции не написаны.
    class CuttingMachine : public BaseMachine
    {
    public:
        CuttingMachine(std::string_view name,
            std::shared_ptr<ProductionLine> line,
            std::unique_ptr<IProcessingMode> mode);

        ~CuttingMachine() noexcept override = default;

        // Правило 4 проверяется в EnsureWorking() базового класса
        void Process(Part& part) const override;

        // Дополняет метод базового класса вызовом BaseMachine::Describe()
        std::string Describe() const override;

        std::unique_ptr<BaseMachine> Clone() const override;

        // Скрывает BaseMachine::GetKind(): раннее связывание —
        // через указатель на базу вызовется версия базы
        [[nodiscard]] std::string_view GetKind() const
        {
            return "станок распила";
        }

    private:
        static constexpr auto TAG = "cutting";
    };

}
