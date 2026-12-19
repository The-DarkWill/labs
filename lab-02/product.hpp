#pragma once
#include <string>
#include <string_view>
#include <vector>
#include "Enums.hpp"

namespace furniture
{

    class Part;

    // Изделие — готовая мебель, собираемая из комплекта деталей.
    // Связь с деталями — композиция.
    class Product
    {
    public:
        Product(std::string_view name, ProductType type);

        Product(const Product&) = delete;
        Product(Product&&) = delete;
        Product& operator=(const Product&) = delete;
        Product& operator=(Product&&) = delete;

        ~Product();

        // Добавить деталь в комплект
        void AddPart(Part* part);

        // Собрать изделие из комплекта
        void Assemble();

        // Печать состояния изделия
        void PrintState() const;

        // Получение названия изделия
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Получение типа изделия
        [[nodiscard]] auto GetType() const
        {
            return m_type;
        }

        // Получение количества деталей в комплекте
        [[nodiscard]] auto GetPartsCount() const
        {
            return m_parts.size();
        }

    private:
        static constexpr auto TAG = "product";

        std::string         m_name;
        ProductType         m_type;
        std::vector<Part*>  m_parts{};
    };

}