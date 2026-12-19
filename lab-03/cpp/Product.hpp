#pragma once
#include <memory>
#include <string>
#include <string_view>
#include <vector>
#include "Enums.hpp"

namespace furniture
{

    class Part;

    // Готовое изделие, собираемое из комплекта деталей.
    // Связь с деталями — композиция: изделие владеет деталями через
    // std::unique_ptr (владелец один) и уничтожает их автоматически.
    class Product
    {
    public:
        Product(std::string_view name, ProductType type);

        Product(const Product&) = delete;
        Product(Product&&) = delete;
        Product& operator=(const Product&) = delete;
        Product& operator=(Product&&) = delete;

        ~Product();

        // Добавить деталь в комплект (владение переходит изделию)
        void AddPart(std::unique_ptr<Part> part);

        // Собрать изделие из комплекта
        void Assemble();

        // Вывести текущее состояние изделия
        void PrintState() const;

        // Геттер названия изделия
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Геттер типа изделия
        [[nodiscard]] auto GetType() const
        {
            return m_type;
        }

        // Геттер количества деталей в комплекте
        [[nodiscard]] auto GetPartsCount() const
        {
            return m_parts.size();
        }

    private:
        static constexpr auto TAG = "product";

        // Требуемое число деталей для типа изделия
        [[nodiscard]] static int RequiredPartsCount(ProductType type);

        std::string m_name;
        ProductType m_type;
        std::vector<std::unique_ptr<Part>> m_parts{};
    };

}
