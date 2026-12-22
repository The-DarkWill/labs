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
#include "IRepairable.hpp"
#include "WoodworkExceptions.hpp"
#include "Part.hpp"

using namespace furniture;

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛР5. ПОЛИМОРФИЗМ ===" << std::endl;

    // 1. Иерархия + статическое конфигурирование:
    // объект поведения (режим) задаётся при создании и не меняется
    std::cout << "\n--- Иерархия и статическое конфигурирование ---" << std::endl;
    auto mainLine = std::make_shared<ProductionLine>("Линия-А");

    std::vector<std::unique_ptr<BaseMachine>> machines;
    machines.push_back(std::make_unique<CuttingMachine>("Распил_1", mainLine, std::make_unique<FastMode>()));
    machines.push_back(std::make_unique<SandingMachine>("Шлифовка_1", mainLine, 120, std::make_unique<StandardMode>()));
    machines.push_back(std::make_unique<AssemblyMachine>("Сборка_1", mainLine, std::make_unique<StandardMode>()));

    std::cout << "\nОбработка деталей: у каждого станка свой режим объекта поведения:" << std::endl;
    for (const auto& machine : machines)
    {
        Part part("Столешница_01", Material::eSolidWood);
        machine->Process(part);
    }

    // 2. Раннее и позднее связывание
    std::cout << "\n--- Раннее и позднее связывание ---" << std::endl;
    std::unique_ptr<BaseMachine> item = std::make_unique<CuttingMachine>("Распил_2", mainLine, std::make_unique<StandardMode>());
    std::cout << "item->GetKind():  " << item->GetKind()
        << "  <- невиртуальный: раннее связывание, по типу указателя" << std::endl;
    std::cout << "item->Describe(): " << item->Describe()
        << "  <- виртуальный: позднее связывание, по типу объекта" << std::endl;

    CuttingMachine concrete{ "Распил_3", mainLine, std::make_unique<StandardMode>() };
    std::cout << "concrete.GetKind(): " << concrete.GetKind()
        << "  <- тот же вызов на объекте наследника" << std::endl;

    // 3. Динамическое конфигурирование: подмена объекта поведения
    std::cout << "\n--- Динамическое конфигурирование (SetMode) ---" << std::endl;
    Part chair("Ножка_1", Material::eSolidWood);
    std::cout << "Было:  ";
    machines[1]->Process(chair);
    // цех перешёл на ускоренный режим — поведение станка изменилось
    machines[1]->SetMode(std::make_unique<FastMode>());
    std::cout << "Стало: ";
    machines[1]->Process(chair);

    // 4. Исключения: правило 2, обработчики от частного к общему
    std::cout << "\n--- Исключения: правило 2 (МДФ) ---" << std::endl;
    Part mdfPart("Фасад_МДФ", Material::eMDF);
    try  // защищённый блок
    {
        machines[1]->Process(mdfPart);  // бросит MdfSandingException
    }
    catch (const MdfSandingException& error)  // частный тип — первым, по const&
    {
        std::cout << "Нарушение правила 2: " << error.what() << std::endl;
    }
    catch (const WoodworkException& error)    // общий тип — последним
    {
        std::cout << "Нарушение правила: " << error.what() << std::endl;
    }

    // 5. Правило 4 + dynamic_cast + ремонт через интерфейс
    std::cout << "\n--- Правило 4 и ремонт через IRepairable ---" << std::endl;
    machines[1]->BreakDown();
    try
    {
        machines[1]->Process(chair);
    }
    catch (const WoodworkException& error)  // общий тип перехватит BrokenMachineException
    {
        std::cout << "Нарушение правила 4: " << error.what() << std::endl;
    }

    // dynamic_cast: умеет ли объект это вообще?
    if (auto* repairable = dynamic_cast<IRepairable*>(machines[1].get()))
    {
        repairable->Repair();  // станок реализует IRepairable — чиним
    }
    std::cout << "После ремонта: ";
    machines[1]->Process(chair);

    if (dynamic_cast<IRepairable*>(machines[0].get()) == nullptr)
    {
        std::cout << "Распил_1: контракт IRepairable не реализует — ремонтом не занимается."
            << std::endl;
    }

    // 6. Клонирование через базовый класс: тип и режим сохраняются
    std::cout << "\n--- Клонирование через BaseMachine ---" << std::endl;
    std::vector<std::unique_ptr<BaseMachine>> clones;
    for (const auto& machine : machines)
    {
        clones.push_back(machine->Clone());
    }
    std::cout << "Клон распила обрабатывает деталь (ускоренный режим сохранён):" << std::endl;
    Part shelf("Полка_1", Material::eSolidWood);
    clones[0]->Process(shelf);

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}
