#include <clocale>
#include <iostream>
#include <memory>
#include "Product.hpp"
#include "Part.hpp"
#include "Machine.hpp"

using namespace furniture;

// Передача объектов в функцию невладеющими параметрами: ссылка на shared_ptr
// и обычный указатель допустимы, если функция объектами не владеет
// и нигде их не сохраняет.
void ProcessOnMachine(const std::shared_ptr<Part>& part, Machine* machine)
{
    std::cout << "\n--- Передача детали через ссылку и указатель ---" << std::endl;
    machine->AssignPart(part);
    machine->StartProcessing();
}

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ДЕМОНСТРАЦИЯ УМНЫХ УКАЗАТЕЛЕЙ И ЖИЗНЕННОГО ЦИКЛА ===" << std::endl;

    // 1. Статический объект (в стеке)
    Machine staticMachine("Sanding_Shop1", MachineType::eSanding);

    // 2. unique_ptr: владелец один. Вместо new/delete из ЛР2.
    std::cout << "\n--- unique_ptr: один владелец ---" << std::endl;
    std::unique_ptr<Part> dynamicPart = std::make_unique<Part>("Tabletop_Oak", Material::eSolidWood);

    {
        std::unique_ptr<Part> movedPart = std::move(dynamicPart);

        if (!dynamicPart)
        {
            std::cout << "[main] dynamicPart пуст: владение передано через std::move." << std::endl;
        }
    } // movedPart уничтожен здесь — объект уничтожен без delete

    std::cout << "[main] Вышли из блока: объект уничтожен автоматически." << std::endl;

    // 3. Динамический массив объектов: make_unique<T[]>
    std::cout << "\n--- unique_ptr<T[]>: динамический массив объектов ---" << std::endl;
    {
        std::unique_ptr<Part[]> partsArray = std::make_unique<Part[]>(3);
        std::cout << "[main] Массив из 3 деталей создан." << std::endl;
    } // все элементы уничтожены автоматически в правильном порядке

    // 4. Массив умных указателей на отдельные объекты
    std::cout << "\n--- Массив unique_ptr ---" << std::endl;
    {
        std::unique_ptr<Part> partsPtrArray[2];
        partsPtrArray[0] = std::make_unique<Part>("Leg_1", Material::eSolidWood);
        partsPtrArray[1] = std::make_unique<Part>("Leg_2", Material::eSolidWood);
    } // каждый элемент освобождён сам

    // 5. shared_ptr: счётчик владельцев
    std::cout << "\n--- shared_ptr: несколько владельцев ---" << std::endl;
    std::shared_ptr<Part> countedPart = std::make_shared<Part>("Corner_Bracket", Material::eMetal);
    std::cout << "[main] use_count: " << countedPart.use_count() << std::endl;
    {
        std::shared_ptr<Part> secondOwner = countedPart;
        std::cout << "[main] use_count после копии: " << countedPart.use_count() << std::endl;
    }
    std::cout << "[main] use_count после выхода копии из блока: " << countedPart.use_count() << std::endl;

    // === Композиция (Product -> Part) ===
    std::cout << "\n=== КОМПОЗИЦИЯ (Product -> Part) ===" << std::endl;
    std::cout << "Входим во вложенный блок. Изделие владеет деталями через unique_ptr..." << std::endl;
    {
        Product table("Dining Table", ProductType::eTable);
        table.AddPart(std::make_unique<Part>("Tabletop", Material::eSolidWood));
        table.AddPart(std::make_unique<Part>("Leg 1", Material::eSolidWood));

        std::cout << "\n[Попытка нарушения правила: сборка с некомплектом]" << std::endl;
        table.Assemble();

        table.PrintState();
    } // детали уничтожаются автоматически вместе с изделием
    std::cout << "[main] Вышли из блока. Изделие и детали (композиция) уничтожены." << std::endl;

    // === Агрегация (Machine -> Part) ===
    std::cout << "\n=== АГРЕГАЦИЯ (Machine -> Part) ===" << std::endl;
    std::shared_ptr<Part> independentPart = std::make_shared<Part>("Test_MDF_Board", Material::eMDF);

    {
        Machine sander("Sanding_Shop2", MachineType::eSanding);
        sander.AssignPart(independentPart);

        std::cout << "\n[Попытка нарушения правила: шлифовка МДФ]" << std::endl;
        sander.StartProcessing();

        sander.AssignPart(independentPart);
        std::cout << "\n[Попытка нарушения правила: обработка на сломанном станке]" << std::endl;
        sander.BreakDown();
        sander.StartProcessing();
    } // станок уничтожен, деталь осталась жива
    std::cout << "[main] Вышли из блока. Станок (агрегатор) уничтожен." << std::endl;

    std::cout << "\n[Проверка жизни детали после смерти станка]:" << std::endl;
    independentPart->PrintState();

    // 6. weak_ptr: наблюдатель. Пока объект жив — lock() возвращает его.
    std::cout << "\n--- weak_ptr: наблюдатель ---" << std::endl;
    Machine inspector("Inspection_1", MachineType::eAssembly);
    inspector.AssignPart(independentPart);
    inspector.PrintState();

    std::cout << "\n[Последний владелец отказался от объекта]" << std::endl;
    independentPart.reset();

    std::cout << "\n[Попытка работы с уничтоженной деталью]" << std::endl;
    inspector.StartProcessing();
    inspector.PrintState();

    // === Работа по ссылке и указателю ===
    std::cout << "\n=== РАБОТА ПО ССЫЛКЕ И УКАЗАТЕЛЮ ===" << std::endl;
    std::shared_ptr<Part> railPart = std::make_shared<Part>("Rail", Material::eSolidWood);
    std::unique_ptr<Machine> cuttingMachine = std::make_unique<Machine>("Cutting_1", MachineType::eCutting);

    ProcessOnMachine(railPart, cuttingMachine.get());

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ СТАТИЧЕСКИХ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}
