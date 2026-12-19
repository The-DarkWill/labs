#pragma once
#include "BaseMachine.hpp"
#include "IRepairable.hpp"

namespace furniture
{

    class Part;

    // Станок шлифовки. МНОЖЕСТВЕННОЕ НАСЛЕДОВАНИЕ: состояние и поведение —
    // от абстрактного BaseMachine, контракт ремонтопригодности — от IRepairable.
    // Правило пяти: глубокая копия линии.
    class SandingMachine : public BaseMachine, public IRepairable
    {
    public:
        SandingMachine();  // по умолчанию: база требует режим — берём StandardMode
        SandingMachine(std::string_view name,
            std::shared_ptr<ProductionLine> line,
            int grit,
            std::unique_ptr<IProcessingMode> mode);

        SandingMachine(const SandingMachine& other);  // глубокая копия
        SandingMachine(SandingMachine&& other) noexcept = default;
        SandingMachine& operator=(const SandingMachine& other);
        SandingMachine& operator=(SandingMachine&& other) noexcept = default;
        ~SandingMachine() noexcept override;  // сообщения — для порядка вызовов

        // ПРАВИЛО 2: шлифовка МДФ запрещена — теперь это исключение
        void Process(Part& part) const override;

        std::string Describe() const override;

        std::unique_ptr<BaseMachine> Clone() const override;

        // IRepairable: контракт ремонтопригодности
        void Repair() override;
        [[nodiscard]] bool NeedsRepair() const override;

    private:
        static constexpr auto TAG = "sanding";

        int m_grit{ 80 };  // зернистость шлифовальной ленты
    };

}
