#pragma once
#include <algorithm>
#include <array>
#include <list>
#include <map>
#include <ranges>
#include <string>
#include <vector>
#include "BaseMachine.hpp"
#include "Order.hpp"
#include "Rubles.hpp"

namespace furniture
{

    // Цех: хранение объектов переведено на стандартные контейнеры.
    // vector — парк станков (владеет объектами через unique_ptr);
    // list   — очередь заказов (заказы уходят из середины и встают в конец);
    // map    — долги заказчиков по имени (обход в алфавитном порядке);
    // array  — дневной штраф по категориям заказа (размер всегда 3).
    class Workshop
    {
    private:
        std::vector<std::unique_ptr<BaseMachine>> m_machines{};
        std::list<Order> m_orders{};
        std::map<std::string, Rubles> m_debts{};
        const std::array<Rubles, 3> m_dailyFines{};
        int m_overdueLimit{ 10 };  // льготные дни просрочки без внимания

    public:
        explicit Workshop(std::array<Rubles, 3> dailyFines)
            : m_dailyFines{ std::move(dailyFines) }
        {
        }

        void AddMachine(std::unique_ptr<BaseMachine> machine)
        {
            m_machines.push_back(std::move(machine));
        }

        void AcceptOrder(Order order)
        {
            m_orders.push_back(std::move(order));
        }

        // operator[] у map создаёт элемент, если ключа нет, затем +=
        void AddDebt(const std::string& customer, Rubles amount)
        {
            m_debts[customer] += amount;
        }

        [[nodiscard]] const std::vector<std::unique_ptr<BaseMachine>>& Machines() const
        {
            return m_machines;
        }

        [[nodiscard]] const std::list<Order>& Orders() const
        {
            return m_orders;
        }

        [[nodiscard]] const std::map<std::string, Rubles>& Debts() const
        {
            return m_debts;
        }

        [[nodiscard]] const std::array<Rubles, 3>& DailyFines() const
        {
            return m_dailyFines;
        }

        // АЛГОРИТМ sort: парк по имени (_ranges-версия принимает контейнер целиком)
        void SortMachinesByName();

        // Список сортирует сам себя: std::sort по индексу с list не работает
        void PrioritizeOrders();

        // АЛГОРИТМЫ min_element / max_element с проекцией — какое поле сравнивать
        [[nodiscard]] const Order* CheapestOrder() const;
        [[nodiscard]] const Order* MostOverdueOrder() const;

        // АЛГОРИТМ copy_if: просроченные невыполненные заказы — в отдельный вектор
        [[nodiscard]] std::vector<Order> OverdueOrders() const;

        // АЛГОРИТМ copy: снимок очереди целиком
        [[nodiscard]] std::vector<Order> ArchiveOrders() const;

        // АЛГОРИТМ transform: штраф по каждому заказу по категории и дням
        [[nodiscard]] std::vector<Rubles> Fines() const;

        // АЛГОРИТМ any_of: есть ли заказ с просрочкой больше месяца
        [[nodiscard]] bool HasLongOverdue() const;

        // Заказ забрали из очереди: АЛГОРИТМ find через operator== + erase
        void RemoveOrder(const Order& order);

        // Выполненные заказы покидают очередь: std::erase_if = remove_if + erase
        [[nodiscard]] std::size_t DropCompleted();

        // Захват [this]: лямбда читает поле объекта m_overdueLimit
        [[nodiscard]] std::size_t CountOverdue() const;

        [[nodiscard]] std::size_t CountBroken() const;

        // ПРЕДСТАВЛЕНИЯ: ленивые фильтр и проекция, копий не создаёт.
        // Имена заказчиков с долгом больше порога (порог захватывает лямбда).
        [[nodiscard]] auto DebtorsOver(Rubles threshold) const
        {
            return m_debts
                | std::views::filter([threshold](const auto& entry) {
                      return entry.second > threshold;
                  })
                | std::views::transform([](const auto& entry) {
                      return entry.first;
                  });
        }
    };

}
