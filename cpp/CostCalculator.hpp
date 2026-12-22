#pragma once
#include <functional>
#include <utility>
#include "Order.hpp"

namespace furniture
{

    // Поведение объекта в поле std::function (сравнение с объектом
    // поведения из ЛР 5 — в отчёте). Правило одно — одна функция,
    // поэтому отдельный интерфейс не нужен: политику задаёт лямбда,
    // и её можно заменить другой лямбдой во время работы.
    class CostCalculator
    {
    private:
        std::function<Rubles(const Order&)> m_policy{};

    public:
        explicit CostCalculator(std::function<Rubles(const Order&)> policy)
            : m_policy{ std::move(policy) }
        {
        }

        void SetPolicy(std::function<Rubles(const Order&)> policy)
        {
            m_policy = std::move(policy);
        }

        [[nodiscard]] Rubles CostFor(const Order& order) const
        {
            return m_policy(order);
        }
    };

}
