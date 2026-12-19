#include <iostream>
#include "Product.hpp"
#include "Part.hpp"
#include "Machine.hpp"

using namespace furniture;

// Функция демонстрирует работу с объектами по ссылке и по указателю
void ProcessOnMachine(Part& part, Machine* machine)
{
    std::cout << "\n--- Передача детали через ссылку и указатель ---" << std::endl;
    machine->AssignPart(&part);
    machine->StartProcessing();
}

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ДЕМОНСТРАЦИЯ ПАМЯТИ И ЖИЗНЕННОГО ЦИКЛА ===" << std::endl;

    // 1. Статическая инициализация объекта (в стеке)
    Machine staticMachine("Sanding_Shop1", MachineType::eSanding);

    // 2. Динамическая инициализация через new/delete
    Part* dynamicPart = new Part("Tabletop_Oak", Material::eSolidWood);

    // 3. Динамический массив объектов (требуется конструктор по умолчанию)
    std::cout << "\n--- Создание динамического массива объектов ---" << std::endl;
    Part* partsArray = new Part[3];
    delete[] partsArray;

    // 4. Массив указателей на динамические объекты
    std::cout << "\n--- Создание массива указателей на динамические объекты ---" << std::endl;
    Part** partsPtrArray = new Part * [2];
    partsPtrArray[0] = new Part("Leg_1", Material::eSolidWood);
    partsPtrArray[1] = new Part("Leg_2", Material::eSolidWood);

    delete partsPtrArray[0];
    delete partsPtrArray[1];
    delete[] partsPtrArray;

    // === КОМПОЗИЦИЯ (Product -> Part) ===
    std::cout << "\n=== КОМПОЗИЦИЯ (Product -> Part) ===" << std::endl;
    std::cout << "Входим во вложенный блок. Создаём изделие и добавляем детали..." << std::endl;
    {
        Product table("Dining Table", ProductType::eTable);
        table.AddPart(new Part("Tabletop", Material::eSolidWood));
        table.AddPart(new Part("Leg 1", Material::eSolidWood));

        std::cout << "\n[Попытка нарушения правила: сборка с некомплектом]" << std::endl;
        table.Assemble();

        table.PrintState();
    }
    std::cout << "Вышли из блока. Изделие и его детали (композиция) уничтожены.\n" << std::endl;

    // === АГРЕГАЦИЯ ===
    std::cout << "=== АГРЕГАЦИЯ (Machine -> Part) ===" << std::endl;
    Part* independentPart = new Part("Test_MDF_Board", Material::eMDF);

    {
        std::cout << "Входим в блок. Создаём станок и назначаем ему внешнюю деталь..." << std::endl;
        Machine sander("Sanding_Shop2", MachineType::eSanding);
        sander.AssignPart(independentPart);

        std::cout << "\n[Попытка нарушения правила: шлифовка МДФ]" << std::endl;
        sander.StartProcessing();

        std::cout << "\n[Попытка нарушения правила: обработка на сломанном станке]" << std::endl;
        sander.BreakDown();
        sander.StartProcessing();
    }
    std::cout << "Вышли из блока. Станок (агрегатор) уничтожен." << std::endl;

    std::cout << "\n[Проверка жизни агрегированного объекта]:" << std::endl;
    independentPart->PrintState();

    delete independentPart;
    delete dynamicPart;

    // === РАБОТА ПО ССЫЛКЕ И УКАЗАТЕЛЮ ===
    std::cout << "\n=== РАБОТА ПО ССЫЛКЕ И УКАЗАТЕЛЮ ===" << std::endl;
    Part partForRef("Rail", Material::eSolidWood);
    Machine* machinePtr = new Machine("Cutting_1", MachineType::eCutting);

    ProcessOnMachine(partForRef, machinePtr);

    delete machinePtr;

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ СТАТИЧЕСКИХ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}