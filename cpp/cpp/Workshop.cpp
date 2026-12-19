#include "Workshop.hpp"
#include <algorithm>
#include <iterator>
#include <ranges>

namespace furniture
{

    void Workshop::SortMachinesByName()
    {
        std::ranges::sort(m_machines, [](const auto& left, const auto& right) {
            return left->GetName() < right->GetName();
        });
    }

    void Workshop::PrioritizeOrders()
    {
        // свой sort списка: сначала самые просроченные
        m_orders.sort([](const Order& left, const Order& right) {
            return left.OverdueDays() > right.OverdueDays();
        });
    }

    const Order* Workshop::CheapestOrder() const
    {
        auto cheapest = std::ranges::min_element(m_orders, std::ranges::less{}, &Order::Price);
        return cheapest != m_orders.end() ? &*cheapest : nullptr;
    }

    const Order* Workshop::MostOverdueOrder() const
    {
        auto mostOverdue = std::ranges::max_element(m_orders, std::ranges::less{}, &Order::OverdueDays);
        return mostOverdue != m_orders.end() ? &*mostOverdue : nullptr;
    }

    std::vector<Order> Workshop::OverdueOrders() const
    {
        std::vector<Order> overdue;
        std::ranges::copy_if(m_orders, std::back_inserter(overdue), [](const Order& order) {
            return order.OverdueDays() > 0 && !order.Completed();
        });
        return overdue;
    }

    std::vector<Order> Workshop::ArchiveOrders() const
    {
        std::vector<Order> archive;
        std::ranges::copy(m_orders, std::back_inserter(archive));
        return archive;
    }

    std::vector<Rubles> Workshop::Fines() const
    {
        std::vector<Rubles> fines;
        fines.reserve(m_orders.size());
        std::ranges::transform(m_orders, std::back_inserter(fines),
            [this](const Order& order) {
                return m_dailyFines[static_cast<std::size_t>(order.Category())]
                    * order.OverdueDays();
            });
        return fines;
    }

    bool Workshop::HasLongOverdue() const
    {
        return std::ranges::any_of(m_orders, [](const Order& order) {
            return order.OverdueDays() > 30;
        });
    }

    void Workshop::RemoveOrder(const Order& order)
    {
        auto position = std::ranges::find(m_orders, order);
        if (position != m_orders.end())
        {
            m_orders.erase(position);
        }
    }

    std::size_t Workshop::DropCompleted()
    {
        return static_cast<std::size_t>(
            std::erase_if(m_orders, [](const Order& order) { return order.Completed(); }));
    }

    std::size_t Workshop::CountOverdue() const
    {
        return static_cast<std::size_t>(std::ranges::count_if(m_orders,
            [this](const Order& order) {
                return order.OverdueDays() > m_overdueLimit;  // this->m_overdueLimit
            }));
    }

    std::size_t Workshop::CountBroken() const
    {
        return static_cast<std::size_t>(std::ranges::count_if(m_machines,
            [](const auto& machine) { return !machine->IsWorking(); }));
    }

}
