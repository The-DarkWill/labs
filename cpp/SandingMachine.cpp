#include "SandingMachine.hpp"
#include "Part.hpp"
#include "ProductionLine.hpp"
#include "ProcessingModes.hpp"
#include "WoodworkExceptions.hpp"
#include <iostream>

namespace furniture
{

    SandingMachine::SandingMachine()
        : BaseMachine{ "Шлифовка_без_имени",
            std::make_shared<ProductionLine>("Резервная линия"),
            std::make_unique<StandardMode>() }
        , m_grit{ 80 }
    {
        std::cout << "[" << TAG << "] Станок шлифовки создан по умолчанию." << std::endl;
    }

    SandingMachine::SandingMachine(std::string_view name,
        std::shared_ptr<ProductionLine> line,
        int grit,
        std::unique_ptr<IProcessingMode> mode)
        : BaseMachine{ name, std::move(line), std::move(mode) }  // сначала — базовая часть
        , m_grit{ grit }                                         // затем — поля наследника
    {
        std::cout << "[" << TAG << "] Станок шлифовки создан: " << GetName()
            << " (зерно " << m_grit << ")" << std::endl;
    }

    // Глубокая копия: копия получает собственный экземпляр линии
    SandingMachine::SandingMachine(const SandingMachine& other)
        : BaseMachine{ other }
        , m_grit{ other.m_grit }
    {
        ReplaceLine(std::make_shared<ProductionLine>(*other.GetLine()));
        std::cout << "[" << TAG << "] Станок шлифовки скопирован (глубокая копия): "
            << GetName() << std::endl;
    }

    SandingMachine::~SandingMachine() noexcept
    {
        std::cout << "[" << TAG << "] Станок шлифовки уничтожен: " << GetName() << std::endl;
    }

    SandingMachine& SandingMachine::operator=(const SandingMachine& other)
    {
        if (this == &other)  // this: защита от самоприсваивания
        {
            std::cout << "[" << TAG << "] Самоприсваивание проигнорировано." << std::endl;
            return *this;
        }
        BaseMachine::operator=(other);  // сначала оператор базового класса
        m_grit = other.m_grit;
        return *this;  // возврат *this: работает цепочка a = b = c
    }

    void SandingMachine::Process(Part& part) const
    {
        // ПРАВИЛО 4: неработающий станок бросает BrokenMachineException
        EnsureWorking();

        // ПРАВИЛО 2: шлифовка МДФ запрещена — нарушение становится исключением
        if (part.GetMaterial() == Material::eMDF)
        {
            throw MdfSandingException{ GetName() };
        }

        std::cout << "[" << TAG << "] Шлифовка детали «" << part.GetName() << "» выполнена за "
            << GetMode().Passes() << " проход(ов) (режим: " << GetMode().GetName()
            << ", зерно " << m_grit << ")." << std::endl;
        part.PrepareForNextStage();
    }

    std::string SandingMachine::Describe() const
    {
        return BaseMachine::Describe() + " — станок шлифовки";
    }

    std::unique_ptr<BaseMachine> SandingMachine::Clone() const
    {
        return std::make_unique<SandingMachine>(*this);
    }

    // Контракт IRepairable: ремонт своими руками — замена шлифовальной ленты
    void SandingMachine::Repair()
    {
        Restore();  // базовый защищённый метод возвращает рабочее состояние
        std::cout << "[" << TAG << "] Ремонт: заменена шлифовальная лента." << std::endl;
    }

    bool SandingMachine::NeedsRepair() const
    {
        return !IsWorking();
    }

}
