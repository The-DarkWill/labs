#pragma once
#include "BaseMachine.hpp"

namespace furniture
{

    class Part;

    // Станок шлифовки. Правило пяти: написаны деструктор и копирующие
    // операции (глубокая копия линии), перемещающие объявлены явно.
    class SandingMachine : public BaseMachine
    {
    public:
        SandingMachine();  // по умолчанию
        SandingMachine(std::string_view name, std::shared_ptr<ProductionLine> line, int grit);

        SandingMachine(const SandingMachine& other);  // глубокая копия
        SandingMachine(SandingMachine&& other) noexcept = default;
        SandingMachine& operator=(const SandingMachine& other);  // this-защита
        SandingMachine& operator=(SandingMachine&& other) noexcept = default;
        ~SandingMachine() override;  // сообщения — для порядка вызовов

        // ПРАВИЛО 2 предметной области: запрет шлифовки МДФ
        void Process(Part& part) const override;

        std::unique_ptr<BaseMachine> Clone() const override;

    private:
        static constexpr auto TAG = "sanding";

        int m_grit{ 80 };  // зернистость шлифовальной ленты
    };

}
