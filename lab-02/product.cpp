#include "Product.hpp"
#include "Part.hpp"
#include <iostream>

namespace furniture
{

    Product::Product(std::string_view name, ProductType type)
        : m_name{ name }
        , m_type{ type }
    {
        std::cout << "[" << TAG << "] Создано изделие: " << m_name << std::endl;
    }

    Product::~Product()
    {
        std::cout << "[" << TAG << "] Уничтожение изделия " << m_name
            << ". Уничтожаем комплект деталей..." << std::endl;
        for (Part* part : m_parts)
        {
            delete part;
        }
        std::cout << "[" << TAG << "] Изделие " << m_name << " полностью уничтожено." << std::endl;
    }

    void Product::AddPart(Part* part)
    {
        m_parts.push_back(part);
        std::cout << "[" << TAG << "] В " << m_name
            << " добавлена деталь: " << part->GetName() << std::endl;
    }

    void Product::Assemble()
    {
        // ПРАВИЛО 6: Комплектность при сборке
        int requiredCount = 0;
        if (m_type == ProductType::eTable)
        {
            requiredCount = 5;
        }
        else if (m_type == ProductType::eChair)
        {
            requiredCount = 6;
        }
        else if (m_type == ProductType::eWardrobe)
        {
            requiredCount = 10;
        }

        if (static_cast<int>(m_parts.size()) < requiredCount)
        {
            std::cerr << "[Ошибка] Сборка невозможна! Неполный комплект для " << m_name
                << ". Требуется: " << requiredCount
                << ", есть: " << m_parts.size() << std::endl;
            return;
        }

        std::cout << "[" << TAG << "] " << m_name << " успешно собрано из "
            << m_parts.size() << " деталей!" << std::endl;
    }

    void Product::PrintState() const
    {
        std::cout << "[" << TAG << "] " << m_name
            << ", Тип: " << static_cast<int>(m_type)
            << ", Деталей в комплекте: " << m_parts.size() << std::endl;
    }

}