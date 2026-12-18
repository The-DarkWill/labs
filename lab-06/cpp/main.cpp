#include <clocale>
#include <iostream>
#include <memory>
#include <string>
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
#include "Part.hpp"

using namespace furniture;

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛР6. СТАТИЧЕСКИЙ ПОЛИМОРФИЗМ ===" << std::endl;

    auto mainLine = std::make_shared<ProductionLine>("Линия-А");

    // 1. Перегрузка функций: поиск по названию и по инвентарному номеру
    std::cout << "\n--- Перегрузка функций (Find) ---" << std::endl;
    MachineStorage machines;
    machines.push_back(std::make_unique<CuttingMachine>("Распил_1", mainLine, std::make_unique<StandardMode>()));
    machines.push_back(std::make_unique<SandingMachine>("Шлифовка_1", mainLine, 120, std::make_unique<StandardMode>()));
    machines.push_back(std::make_unique<AssemblyMachine>("Сборка_1", mainLine, std::make_unique<StandardMode>()));

    const BaseMachine* byName = Find(machines, "Шлифовка_1");
    const BaseMachine* byNumber = Find(machines, 3);
    const BaseMachine* missing = Find(machines, 99);

    std::cout << "Перегрузка 1 (строка):  " << (byName ? byName->Describe() : "не найден") << std::endl;
    std::cout << "Перегрузка 2 (число):   " << (byNumber ? byNumber->Describe() : "не найден") << std::endl;
    std::cout << "Перегрузка 1, промах:   " << (missing != nullptr ? "найден" : "nullptr") << std::endl;

    // 2. Перегрузка операторов: денежная сумма
    std::cout << "\n--- Перегрузка операторов (Rubles) ---" << std::endl;
    const Rubles price{ 250, 50 };   // цена детали 250 руб. 50 коп.
    const Rubles fine{ 10 };         // штраф 10 руб. в день

    Rubles total = price * 2 + fine; // * и + — свободные функции-друзья
    total += Rubles{ 0, 99 };        // += — составной метод

    std::cout << "Итого: " << total << std::endl;          // 511,99 руб.
    std::cout << std::boolalpha;
    std::cout << "(fine < price): " << (fine < price) << std::endl;          // true
    std::cout << "(fine == Rubles{10,0}): " << (fine == Rubles{ 10, 0 }) << std::endl; // true

    // 3. Дружественный operator<< для иерархии:
    // статический выбор оператора + динамический выбор Describe() внутри
    std::cout << "\n--- operator<< для иерархии (через BaseMachine&) ---" << std::endl;
    for (const auto& machine : machines)
    {
        std::cout << *machine << std::endl;  // печатается настоящий тип объекта
    }

    // 4. Шаблонная функция с концептом
    std::cout << "\n--- Шаблонная функция Percent (концепт Numeric) ---" << std::endl;
    std::cout << "Percent(2, 3) = " << Percent(2, 3) << "% — создана Percent<int>" << std::endl;
    std::cout << "Percent(1.5, 6.0) = " << Percent(1.5, 6.0) << "% — создана Percent<double>" << std::endl;
    // Percent(std::string{ "2" }, std::string{ "3" });  // не скомпилируется:
    // error C7602: "Percent": связанные ограничения не соблюдаются
    // (концепт Numeric: std::string не является числом)
    // Percent(2, 3.0);  // тоже не скомпилируется: T из аргументов — int и double

    // 5. Шаблонный класс MachineCatalog<T> с ограничением derived_from
    std::cout << "\n--- Шаблонный класс MachineCatalog<T> ---" << std::endl;
    MachineCatalog<CuttingMachine> cuttingCatalog{ "Участок распила" };
    cuttingCatalog.Add(std::make_unique<CuttingMachine>("Распил_4", mainLine, std::make_unique<StandardMode>()));
    cuttingCatalog.Add(std::make_unique<CuttingMachine>("Распил_5", mainLine, std::make_unique<StandardMode>()));

    MachineCatalog<AssemblyMachine> assemblyCatalog{ "Участок сборки" };
    assemblyCatalog.Add(std::make_unique<AssemblyMachine>("Сборка_2", mainLine, std::make_unique<StandardMode>()));

    MachineCatalog<BaseMachine> generalCatalog{ "Весь цех" };
    generalCatalog.Add(std::make_unique<CuttingMachine>("Распил_6", mainLine, std::make_unique<StandardMode>()));

    std::cout << cuttingCatalog.CountWorking() << " из " << cuttingCatalog.Size()
        << " станков участка распила работают" << std::endl;
    std::cout << "cuttingCatalog[1].Describe(): " << cuttingCatalog[1].Describe()
        << "  <- T& без dynamic_cast" << std::endl;

    // Шаблонный метод TakeAll: U = AssemblyMachine — наследник T = BaseMachine
    generalCatalog.TakeAll(assemblyCatalog);
    std::cout << "TakeAll(assemblyCatalog): в общем каталоге " << generalCatalog.Size()
        << " станков, в участке сборки " << assemblyCatalog.Size() << std::endl;

    // MachineCatalog<Part> partCatalog{ "Детали" };  // не скомпилируется:
    // error C7602: constraints not satisfied
    // (концепт std::derived_from: Part — не наследник BaseMachine)

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}
