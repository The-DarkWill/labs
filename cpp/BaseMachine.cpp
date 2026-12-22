#include "BaseMachine.hpp"
#include "ProductionLine.hpp"
#include "IProcessingMode.hpp"
#include "WoodworkExceptions.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    int BaseMachine::NextInventoryNumber()
    {
        return ++s_lastNumber;
    }

    BaseMachine::BaseMachine(std::string_view name,
        std::shared_ptr<ProductionLine> line,
        std::unique_ptr<IProcessingMode> mode)
        : m_inventoryNumber{ NextInventoryNumber() }
        , m_name{ name }
        , m_line{ std::move(line) }
        , m_mode{ std::move(mode) }
    {
        std::cout << "[" << TAG << "] Базовая часть создана: " << m_name
            << " (инв. № " << m_inventoryNumber << ")" << std::endl;
    }

    BaseMachine::~BaseMachine() noexcept
    {
        std::cout << "[" << TAG << "] Базовая часть уничтожена: " << m_name << std::endl;
    }

    // Защищённый копирующий конструктор: копирует поля,
    // режим клонируется через интерфейс (unique_ptr не копируется)
    BaseMachine::BaseMachine(const BaseMachine& other)
        : m_inventoryNumber{ other.m_inventoryNumber }
        , m_name{ other.m_name }
        , m_line{ other.m_line }
        , m_mode{ other.m_mode->Clone() }
        , m_working{ other.m_working }
    {
    }

    const std::shared_ptr<ProductionLine>& BaseMachine::GetLine() const
    {
        return m_line;
    }

    void BaseMachine::ReplaceLine(std::shared_ptr<ProductionLine> line)
    {
        m_line = std::move(line);
    }

    std::string BaseMachine::Describe() const
    {
        return Header() + ", инв. № " + std::to_string(m_inventoryNumber);
    }

    void BaseMachine::MoveToLine(ProductionLine& line) const
    {
        line.Announce(*this);
    }

    void BaseMachine::RenameLine(std::string_view name)
    {
        m_line->Rename(name);
    }

    void BaseMachine::BreakDown()
    {
        m_working = false;
        std::cout << "[" << TAG << "] " << m_name << " сломан!" << std::endl;
    }

    void BaseMachine::SetMode(std::unique_ptr<IProcessingMode> mode)
    {
        m_mode = std::move(mode);  // поведение изменилось — объект поведения подменён
    }

    BaseMachine& BaseMachine::operator=(const BaseMachine& other)
    {
        if (this == &other)  // this: защита от самоприсваивания
        {
            return *this;
        }
        m_name = other.m_name;
        m_line = other.m_line;
        // режим (объект поведения) при присваивании не переносится:
        // unique_ptr нельзя скопировать из const other
        return *this;
    }

    std::string BaseMachine::Header() const
    {
        return m_name + " [линия " + std::string(m_line->GetName()) + "]";
    }

    const IProcessingMode& BaseMachine::GetMode() const
    {
        return *m_mode;
    }

    void BaseMachine::EnsureWorking() const
    {
        // ПРАВИЛО 4: станок в нерабочем состоянии обработку не начинает
        if (!m_working)
        {
            throw BrokenMachineException{ m_name };
        }
    }

    bool BaseMachine::IsWorking() const
    {
        return m_working;
    }

    void BaseMachine::Restore()
    {
        m_working = true;
    }

    BaseMachine::BaseMachine(BaseMachine&& other) noexcept
        : m_inventoryNumber{ other.m_inventoryNumber }
        , m_name{ std::move(other.m_name) }
        , m_line{ std::move(other.m_line) }
        , m_mode{ std::move(other.m_mode) }
        , m_working{ other.m_working }
    {
        std::cout << "[" << TAG << "] Базовая часть перемещена." << std::endl;
    }

    BaseMachine& BaseMachine::operator=(BaseMachine&& other) noexcept
    {
        if (this != &other)
        {
            m_inventoryNumber = other.m_inventoryNumber;
            m_name = std::move(other.m_name);
            m_line = std::move(other.m_line);
            m_mode = std::move(other.m_mode);
            m_working = other.m_working;
        }
        return *this;
    }

}
