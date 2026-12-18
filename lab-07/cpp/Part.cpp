#include "Part.hpp"
#include <iostream>

namespace furniture
{

    Part::Part()
        : m_name{ BASE_NAME }
        , m_material{ Material::eSolidWood }
        , m_isReadyForNextStage{ false }
    {
        std::cout << "[" << TAG << "] Создана деталь (по умолчанию): " << m_name << std::endl;
    }

    Part::Part(std::string_view name, Material material)
        : m_name{ name }
        , m_material{ material }
        , m_isReadyForNextStage{ false }
    {
        std::cout << "[" << TAG << "] Создана деталь: " << m_name << std::endl;
    }

    Part::~Part()
    {
        std::cout << "[" << TAG << "] Уничтожена деталь: " << m_name << std::endl;
    }

    void Part::PrepareForNextStage()
    {
        m_isReadyForNextStage = true;
        std::cout << "[" << TAG << "] " << m_name << " подготовлена к следующему этапу." << std::endl;
    }

    void Part::PrintState() const
    {
        std::cout << "[" << TAG << "] Имя: " << m_name
            << ", Материал: " << static_cast<int>(m_material)
            << ", Готова: " << (m_isReadyForNextStage ? "Да" : "Нет") << std::endl;
    }

}