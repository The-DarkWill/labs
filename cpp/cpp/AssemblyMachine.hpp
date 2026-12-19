#pragma once
#include "BaseMachine.hpp"

namespace furniture
{

    class Part;

    // Сборочный станок. final: продолжение иерархии не имеет смысла —
    // от сборочного станка наследоваться нельзя.
    class AssemblyMachine final : public BaseMachine
    {
    public:
        AssemblyMachine(std::string_view name, std::shared_ptr<ProductionLine> line);

        void Process(Part& part) const override;

        // Заменяет метод базового класса полностью, без вызова версии базы
        std::string Describe() const override;

        std::unique_ptr<BaseMachine> Clone() const override;

    private:
        static constexpr auto TAG = "assembly";
    };

}
