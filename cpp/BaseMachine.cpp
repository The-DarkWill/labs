#include "BaseMachine.hpp"
#include "ProductionLine.hpp"
#include <iostream>
#include <utility>

namespace furniture
{

    int BaseMachine::NextInventoryNumber()
    {
        return ++s_lastNumber;
    }

    BaseMachine::BaseMachine(std::string_view name, std::shared_ptr<ProductionLine> line)
        : m_inventoryNumber{ NextInventoryNumber() }  // статический счётчик цеха
        , m_name{ name }
        , m_line{ std::move(line) }
    {
        std::cout << "[" << TAG << "] Базовая часть создана: " << m_name
            << " (инв. № " << m_inventoryNumber << ")" << std::endl;
    }

    BaseMachine::~BaseMachine()
    {
        std::cout << "[" << TAG << "] Базовая часть уничтожена: " << m_name << std::endl;
    }

    std::string BaseMachine::Describe() const
    {
        return Header() + ", инв. № " + std::to_string(m_inventoryNumber);
    }

    void BaseMachine::MoveToLine(ProductionLine& line) const
    {
        line.Announce(*this);  // передача текущего объекта (*this) линии
    }

    void BaseMachine::RenameLine(std::string_view name)
    {
        m_line->Rename(name);
    }

    BaseMachine& BaseMachine::operator=(const BaseMachine& other)
    {
        if (this == &other)  // this: защита от самоприсваивания
        {
            return *this;
        }
        m_name = other.m_name;
        m_line = other.m_line;
        return *this;  // возврат *this: работает цепочка a = b = c
    }

    std::string BaseMachine::Header() const
    {
        return m_name + " [линия " + std::string(m_line->GetName()) + "]";
    }

    const std::shared_ptr<ProductionLine>& BaseMachine::GetLine() const
    {
        return m_line;
    }

    void BaseMachine::ReplaceLine(std::shared_ptr<ProductionLine> line)
    {
        m_line = std::move(line);
    }

    BaseMachine::BaseMachine(BaseMachine&& other) noexcept
        : m_inventoryNumber{ other.m_inventoryNumber }
        , m_name{ std::move(other.m_name) }
        , m_line{ std::move(other.m_line) }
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
        }
        return *this;
    }

}
