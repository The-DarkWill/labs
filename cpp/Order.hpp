#pragma once
#include <ostream>
#include <string>
#include "Rubles.hpp"

namespace furniture
{

    // Категория заказа: индекс дневного штрафа в std::array у цеха
    enum class OrderCategory
    {
        eStandard,   // обычный
        eUrgent,     // срочный
        eWholesale   // оптовый
    };

    // Заказ мебельному цеху: лежит в std::list — очереди заказов.
    // Заказ опознаётся парой «заказчик + изделие», поэтому operator==
    // сравнивает именно их; цена, просрочка и статус — изменяемое состояние.
    class Order
    {
    private:
        std::string m_customer{};
        std::string m_item{};
        Rubles m_price{};
        OrderCategory m_category{ OrderCategory::eStandard };
        int m_overdueDays{ 0 };
        bool m_completed{ false };

    public:
        Order(std::string customer, std::string item, Rubles price,
            OrderCategory category, int overdueDays = 0, bool completed = false)
            : m_customer{ std::move(customer) }
            , m_item{ std::move(item) }
            , m_price{ price }
            , m_category{ category }
            , m_overdueDays{ overdueDays }
            , m_completed{ completed }
        {
        }

        [[nodiscard]] const std::string& Customer() const
        {
            return m_customer;
        }

        [[nodiscard]] const std::string& Item() const
        {
            return m_item;
        }

        // Проекция для min_element / max_element
        [[nodiscard]] const Rubles& Price() const
        {
            return m_price;
        }

        [[nodiscard]] OrderCategory Category() const
        {
            return m_category;
        }

        // Проекция для max_element по просрочке
        [[nodiscard]] int OverdueDays() const
        {
            return m_overdueDays;
        }

        [[nodiscard]] bool Completed() const
        {
            return m_completed;
        }

        // Равенство — по тому, ЧТО это за заказ, а не по текущему состоянию
        [[nodiscard]] bool operator==(const Order& other) const
        {
            return m_customer == other.m_customer && m_item == other.m_item;
        }

        // ДРУЖЕСТВЕННАЯ функция из ЛР 6: печатает закрытые поля
        friend std::ostream& operator<<(std::ostream& out, const Order& order)
        {
            return out << order.m_customer << " («" << order.m_item
                << "», " << order.m_price << ", просрочка "
                << order.m_overdueDays << " дн."
                << (order.m_completed ? ", выполнен)" : ")");
        }
    };

}
