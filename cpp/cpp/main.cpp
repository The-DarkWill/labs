#include <algorithm>
#include <iostream>
#include <memory>
#include <string>
#include <variant>
#include <vector>
#include "ProductionLine.hpp"
#include "BaseMachine.hpp"
#include "CuttingMachine.hpp"
#include "SandingMachine.hpp"
#include "AssemblyMachine.hpp"
#include "ProcessingModes.hpp"
#include "Rubles.hpp"
#include "MachineSearch.hpp"
#include "Statistics.hpp"
#include "MachineCatalog.hpp"
#include "Order.hpp"
#include "Payments.hpp"
#include "CostCalculator.hpp"
#include "Workshop.hpp"

using namespace furniture;

// ОБОБЩЁННАЯ ЛЯМБДА: параметр auto — оператор() инстанцируется для каждого
// типа контейнера, как шаблонная функция из ЛР 6. Одна лямбда печатает
// std::array, std::list, std::vector и представление std::views.
auto printAll = [](const auto& container) {
    for (const auto& element : container)
    {
        std::cout << element << "; ";
    }
    std::cout << "\n";
};

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛР7. КОНТЕЙНЕРЫ, АЛГОРИТМЫ И ЛЯМБДА-ФУНКЦИИ ===" << std::endl;

    auto mainLine = std::make_shared<ProductionLine>("Линия-А");

    // 1. КОНТЕЙНЕРЫ
    std::cout << "\n--- Контейнеры цеха ---" << std::endl;

    // std::array: дневной штраф за просрочку по категориям заказа.
    // Размер известен всегда и не меняется — массив фиксированной длины.
    const std::array<Rubles, 3> dailyFines{
        Rubles{ 10 }, Rubles{ 20 }, Rubles{ 5 }  // обычный, срочный, оптовый
    };
    std::cout << "Ставки штрафа (std::array, обобщённая лямбда): ";
    printAll(dailyFines);

    // std::vector<std::unique_ptr<BaseMachine>>: парк станков. Массив станков
    // из п. 12 ЛР 4 теперь живёт в векторе: объекты базового и производного
    // классов рядом, вектор владеет ими, new/delete не нужны.
    Workshop workshop{ dailyFines };
    workshop.AddMachine(std::make_unique<CuttingMachine>("Распил_1", mainLine, std::make_unique<StandardMode>()));
    workshop.AddMachine(std::make_unique<SandingMachine>("Шлифовка_1", mainLine, 120, std::make_unique<StandardMode>()));
    workshop.AddMachine(std::make_unique<AssemblyMachine>("Сборка_1", mainLine, std::make_unique<StandardMode>()));
    workshop.AddMachine(std::make_unique<CuttingMachine>("Распил_2", mainLine, std::make_unique<FastMode>()));

    std::cout << "\nПарк станков (std::vector, вывод через ссылку на BaseMachine):"
        << std::endl;
    std::ranges::for_each(workshop.Machines(),
        [](const auto& machine) { std::cout << *machine << std::endl; });

    // std::list: очередь заказов — встают в конец, уходят из середины
    workshop.AcceptOrder({ "Иванов", "стол", Rubles{ 12000 }, OrderCategory::eStandard, 3 });
    workshop.AcceptOrder({ "Петров", "стул", Rubles{ 4000 }, OrderCategory::eStandard, 12 });
    workshop.AcceptOrder({ "Сидорова", "шкаф", Rubles{ 25000 }, OrderCategory::eUrgent, 40 });
    workshop.AcceptOrder({ "Козлов", "стул", Rubles{ 4500 }, OrderCategory::eWholesale, 0, true });
    workshop.AcceptOrder({ "Кузнецов", "полка", Rubles{ 3000 }, OrderCategory::eStandard, 0 });

    std::cout << "\nОчередь заказов (std::list):" << std::endl;
    printAll(workshop.Orders());

    // std::map: долги заказчиков; обход идёт в порядке ключей (по алфавиту)
    workshop.AddDebt("Иванов", Rubles{ 300 });
    workshop.AddDebt("Петров", Rubles{ 1200 });
    workshop.AddDebt("Сидорова", Rubles{ 150 });
    workshop.AddDebt("Петров", Rubles{ 100 });  // ключ есть — Rubles сложится

    std::cout << "\nДолги заказчиков (std::map, по алфавиту):" << std::endl;
    for (const auto& [customer, debt] : workshop.Debts())  // структурное связывание
    {
        std::cout << customer << ": " << debt << std::endl;
    }

    // 2. АЛГОРИТМЫ
    std::cout << "\n--- Алгоритмы ---" << std::endl;

    workshop.SortMachinesByName();  // std::ranges::sort по имени станка
    std::cout << "После ranges::sort парк по алфавиту:" << std::endl;
    std::ranges::for_each(workshop.Machines(),
        [](const auto& machine) { std::cout << "  " << machine->GetName() << std::endl; });

    workshop.PrioritizeOrders();  // свой sort списка: просроченные сверху
    std::cout << "Очередь после sort по просрочке:" << std::endl;
    printAll(workshop.Orders());

    // min_element / max_element с проекцией — какое поле сравнивать
    const Order* cheapest = workshop.CheapestOrder();
    const Order* mostOverdue = workshop.MostOverdueOrder();
    std::cout << "min_element по цене: " << (cheapest ? cheapest->Customer() : std::string{ "нет" })
        << " (" << (cheapest ? cheapest->Price() : Rubles{}) << ")" << std::endl;
    std::cout << "max_element по просрочке: "
        << (mostOverdue ? mostOverdue->Customer() : std::string{ "нет" })
        << " (" << (mostOverdue ? mostOverdue->OverdueDays() : 0) << " дн.)" << std::endl;

    // find_if внутри перегрузок Find из ЛР 6: ручного цикла больше нет
    const BaseMachine* foundMachine = Find(workshop.Machines(), "Сборка_1");
    std::cout << "find_if нашёл станок: " << (foundMachine ? foundMachine->GetName() : std::string{ "не найден" })
        << std::endl;
    std::cout << "Промах по имени: " << (Find(workshop.Machines(), "Фрезер") == nullptr ? "nullptr" : "найден")
        << std::endl;

    // copy_if: просроченные невыполненные заказы — в отдельный вектор
    const std::vector<Order> overdue = workshop.OverdueOrders();
    std::cout << "copy_if: просроченных заказов " << overdue.size() << ": " << std::endl;
    printAll(overdue);

    // copy: снимок очереди целиком
    const std::vector<Order> archive = workshop.ArchiveOrders();
    std::cout << "copy: в архиве заказов " << archive.size() << std::endl;

    // transform: штраф по каждому заказу — ставка категории умножается на дни
    const std::vector<Rubles> fines = workshop.Fines();
    std::cout << "transform: штрафы по заказам: ";
    printAll(fines);

    // any_of: есть ли заказ с просрочкой больше месяца
    std::cout << std::boolalpha;
    std::cout << "any_of (просрочка > 30 дней): " << workshop.HasLongOverdue() << std::endl;

    // std::span принимает вектор, массив и часть диапазона — одна функция Total
    std::cout << "Total(fines):                " << Total(fines) << std::endl;
    std::cout << "Total(span{fines}.first(2)): " << Total(std::span{ fines }.first(2)) << std::endl;
    std::cout << "Total(dailyFines):           " << Total(dailyFines) << std::endl;

    // ПРЕДСТАВЛЕНИЯ: filter и transform ленивы, копий не создают.
    // Представление сохраняют в обычную переменную: filter_view хранит
    // кэш первого найденного элемента, поэтому const-обход не компилируется.
    auto debtors = workshop.DebtorsOver(Rubles{ 200 });
    std::cout << "Должники с долгом больше 200 руб. (views::filter | views::transform): ";
    for (const auto& name : debtors)
    {
        std::cout << name << "; ";
    }
    std::cout << "\n";

    // 5. ЗАХВАТ ПЕРЕМЕННЫХ: по значению и по ссылке
    std::cout << "\n--- Захват по значению и по ссылке ---" << std::endl;
    int limit = 5;
    auto byValue = [limit](const Order& order) { return order.OverdueDays() > limit; };
    auto byReference = [&limit](const Order& order) { return order.OverdueDays() > limit; };
    limit = 12;  // копия в byValue осталась 5, ссылка в byReference видит 12

    const std::list<Order>& orders = workshop.Orders();
    std::cout << "count_if с копией [limit]   (сравнивает с 5):  "
        << std::ranges::count_if(orders, byValue) << std::endl;
    std::cout << "count_if со ссылкой [&limit] (сравнивает с 12): "
        << std::ranges::count_if(orders, byReference) << std::endl;

    // Захват [this] в методе класса: лямбда читает поле m_overdueLimit
    std::cout << "Заказов сверх льготных дней (CountOverdue, захват [this]): "
        << workshop.CountOverdue() << std::endl;

    workshop.Machines()[3]->BreakDown();  // Распил_2 сломался
    std::cout << "Сломанных станков (count_if): " << workshop.CountBroken() << std::endl;

    // find через operator== + erase: заказ забрали из очереди
    workshop.RemoveOrder(Order{ "Кузнецов", "полка", Rubles{}, OrderCategory::eStandard });
    // std::erase_if: выполненные заказы покидают очередь
    const std::size_t dropped = workshop.DropCompleted();
    std::cout << "\nИз очереди ушло " << dropped << " заказ(ов), осталось "
        << workshop.Orders().size() << ":" << std::endl;
    printAll(workshop.Orders());

    // 3. std::variant + std::visit
    std::cout << "\n--- Оплата заказов (std::variant) ---" << std::endl;
    const std::vector<Payment> payments{
        Cash{ Rubles{ 1200 } },
        Card{ Rubles{ 4800 }, "4421" },
        Installment{ Rubles{ 9600 }, 6 },
    };
    for (const Payment& payment : payments)
    {
        std::cout << "Оплата: " << payment << std::endl;
    }

    // 6. std::function В ПОЛЕ: поведение задаётся лямбдой и заменяется другой
    std::cout << "\n--- Правило цены в std::function ---" << std::endl;
    const Order sample{ "Иванов", "стол", Rubles{ 12000 }, OrderCategory::eStandard };
    CostCalculator calculator{ [](const Order& order) { return order.Price(); } };
    std::cout << "Стандартное правило:  " << calculator.CostFor(sample) << std::endl;
    // срочный заказ: цена x2 — поведение сменилось, класс не менялся
    calculator.SetPolicy([](const Order& order) { return order.Price() * 2; });
    std::cout << "Срочное правило (x2): " << calculator.CostFor(sample) << std::endl;

    // 7. ОБОБЩЁННАЯ ЛЯМБДА на контейнерах трёх разных типов
    std::cout << "\n--- Обобщённая лямбда printAll на разных контейнерах ---" << std::endl;
    std::cout << "std::vector<Rubles>  : ";
    printAll(fines);
    std::cout << "std::array<Rubles,3> : ";
    printAll(dailyFines);
    std::cout << "std::list<Order>     : ";
    printAll(workshop.Orders());

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}
