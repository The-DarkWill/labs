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
            << ". Комплект деталей будет уничтожен автоматически (unique_ptr)..."
            << std::endl;
        // delete не нужен: unique_ptr в m_parts уничтожат каждую деталь
        // сразу после тела деструктора.
    }

    void Product::AddPart(std::unique_ptr<Part> part)
    {
        std::cout << "[" << TAG << "] В " << m_name
            << " добавлена деталь: " << part->GetName() << std::endl;
        m_parts.push_back(std::move(part));
    }

    void Product::Assemble()
    {
        // ПРАВИЛО 6: Комплектность при сборке
        const int requiredCount = RequiredPartsCount(m_type);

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

    int Product::RequiredPartsCount(ProductType type)
    {
        int requiredCount = 0;
        if (type == ProductType::eTable)
        {
            requiredCount = 5;
        }
        else if (type == ProductType::eChair)
        {
            requiredCount = 6;
        }
        else if (type == ProductType::eWardrobe)
        {
            requiredCount = 10;
        }
        return requiredCount;
    }

}
