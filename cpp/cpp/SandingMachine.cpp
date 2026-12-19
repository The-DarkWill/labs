#include "SandingMachine.hpp"
#include "Part.hpp"
#include "ProductionLine.hpp"
#include <iostream>

namespace furniture
{

    SandingMachine::SandingMachine()
        : BaseMachine{ "Шлифовка_без_имени", std::make_shared<ProductionLine>("Резервная линия") }
        , m_grit{ 80 }
    {
        std::cout << "[" << TAG << "] Станок шлифовки создан по умолчанию." << std::endl;
    }

    SandingMachine::SandingMachine(std::string_view name, std::shared_ptr<ProductionLine> line, int grit)
        : BaseMachine{ name, std::move(line) }  // сначала — базовая часть
        , m_grit{ grit }                        // затем — поля наследника
    {
        std::cout << "[" << TAG << "] Станок шлифовки создан: " << GetName()
            << " (зерно " << m_grit << ")" << std::endl;
    }

    // Глубокая копия: копия получает собственный экземпляр линии
    SandingMachine::SandingMachine(const SandingMachine& other)
        : BaseMachine{ other }  // базовая часть (имя, номер, линия — пока общая)
        , m_grit{ other.m_grit }
    {
        // заменяем общую линию собственной копией — глубокое копирование
        ReplaceLine(std::make_shared<ProductionLine>(*other.GetLine()));
        std::cout << "[" << TAG << "] Станок шлифовки скопирован (глубокая копия): "
            << GetName() << std::endl;
    }

    SandingMachine::~SandingMachine()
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
        // ПРАВИЛО 2: шлифовка МДФ запрещена — разрушает защитный слой плиты
        if (part.GetMaterial() == Material::eMDF)
        {
            std::cerr << "[Ошибка] " << GetName()
                << ": шлифовка МДФ запрещена. Деталь отправлена в брак." << std::endl;
            return;
        }
        std::cout << "[" << TAG << "] Шлифовка детали «" << part.GetName()
            << "» выполнена (зерно " << m_grit << ")." << std::endl;
        part.PrepareForNextStage();
    }

    std::unique_ptr<BaseMachine> SandingMachine::Clone() const
    {
        // конструктор копирования SandingMachine — глубокая копия
        return std::make_unique<SandingMachine>(*this);
    }

}
