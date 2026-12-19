#include "ProductionLine.hpp"
#include "BaseMachine.hpp"
#include <iostream>

namespace furniture
{

    ProductionLine::ProductionLine(std::string_view name)
        : m_name{ name }
    {
    }

    void ProductionLine::Rename(std::string_view name)
    {
        m_name = name;
    }

    void ProductionLine::Announce(const BaseMachine& machine) const
    {
        std::cout << "[" << TAG << "] Линия «" << m_name
            << "»: закреплён станок «" << machine.GetName() << "»" << std::endl;
    }

}
