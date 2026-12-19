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
#include "Part.hpp"

using namespace furniture;

int main()
{
    setlocale(LC_ALL, "Russian");

    std::cout << "=== ЛР4. НАСЛЕДОВАНИЕ ===" << std::endl;

    // 1. Строки: обработка артикула детали (конкатенация, поиск, подстрока, сравнение)
    std::cout << "\n--- Строки ---" << std::endl;
    std::string kind = "Столешница";
    std::string materialName = "Дуб";
    std::string article = kind + " из " + materialName;  // конкатенация
    article += " (партия 7)";                             // дописать в конец
    std::cout << "Артикул: " << article << std::endl;

    const std::size_t pos = article.find("Дуб");          // поиск: позиция или npos
    if (pos != std::string::npos)
    {
        // «Дуб» в UTF-8 занимает 6 байт (по 2 на букву) — substr работает по байтам
        const std::string material = article.substr(pos, 6);
        std::cout << "Найден материал: " << material << " (позиция " << pos << ")" << std::endl;
    }
    if (kind == "Столешница")                             // сравнение содержимого
    {
        std::cout << "Сравнение: «Столешница» == «Столешница»" << std::endl;
    }

    // 2. Иерархия и полиморфизм: массив unique_ptr<BaseMachine>
    std::cout << "\n--- Иерархия и полиморфизм ---" << std::endl;
    auto mainLine = std::make_shared<ProductionLine>("Линия-А");

    std::vector<std::unique_ptr<BaseMachine>> machines;
    machines.push_back(std::make_unique<CuttingMachine>("Распил_1", mainLine));
    machines.push_back(std::make_unique<SandingMachine>("Шлифовка_1", mainLine, 120));
    machines.push_back(std::make_unique<AssemblyMachine>("Сборка_1", mainLine));

    std::cout << "\nСледующий инвентарный номер: " << BaseMachine::NextInventoryNumber()
        << " (статический счётчик — один на весь цех)" << std::endl;

    std::cout << "\nОбработка деталей через указатель на базовый класс:" << std::endl;
    for (const auto& machine : machines)
    {
        Part part("Столешница_01", Material::eSolidWood);
        machine->Process(part);  // вызывается реализация нужного наследника
    }

    std::cout << "\nDescribe(): переопределение с вызовом базы и без неё:" << std::endl;
    for (const auto& machine : machines)
    {
        std::cout << "  " << machine->Describe() << std::endl;
    }

    // 3. Конструкторы: по умолчанию и перемещения
    std::cout << "\n--- Конструкторы: по умолчанию и перемещения ---" << std::endl;
    SandingMachine defaultSander;
    SandingMachine movedSander = std::move(defaultSander);  // данные забираются, а не копируются

    // 4. Виртуальный деструктор
    std::cout << "\n--- Виртуальный деструктор ---" << std::endl;
    {
        std::unique_ptr<BaseMachine> item = std::make_unique<SandingMachine>("Шлифовка_2", mainLine, 80);
        item.reset();  // уничтожение через указатель на базу: ~SandingMachine, затем ~BaseMachine
    }

    // 5. Поверхностная копия: правило нуля (CuttingMachine)
    std::cout << "\n--- Поверхностная копия (правило нуля, CuttingMachine) ---" << std::endl;
    CuttingMachine cuttingSource{ "Распил_2", mainLine };
    CuttingMachine shallowCopy = cuttingSource;  // копия делит линию с оригиналом
    shallowCopy.RenameLine("Линия-B");           // меняет ОБЩУЮ линию
    std::cout << "Оригинал после переименования через копию: "
        << cuttingSource.Describe() << std::endl;

    // 6. Глубокая копия: правило пяти + Clone()
    std::cout << "\n--- Глубокая копия (правило пяти, SandingMachine) ---" << std::endl;
    SandingMachine sandingSource{ "Шлифовка_3", mainLine, 240 };
    std::unique_ptr<BaseMachine> deepCopy = sandingSource.Clone();
    deepCopy->RenameLine("Линия-C");             // меняет только линию копии
    std::cout << "Оригинал:        " << sandingSource.Describe() << std::endl;
    std::cout << "Глубокая копия:  " << deepCopy->Describe() << std::endl;

    // 7. this: самоприсваивание и передача текущего объекта
    std::cout << "\n--- this: самоприсваивание и передача *this ---" << std::endl;
    sandingSource = sandingSource;               // не должно ломать объект
    sandingSource.MoveToLine(*mainLine);         // станок передаёт себя (*this) линии

    // 8. Клонирование через базовый класс
    std::cout << "\n--- Клонирование через BaseMachine ---" << std::endl;
    std::vector<std::unique_ptr<BaseMachine>> clones;
    for (const auto& machine : machines)
    {
        clones.push_back(machine->Clone());      // копия нужного типа через указатель на базу
    }
    std::cout << "Клон шлифовки обрабатывает МДФ — правило 2 работает и у клона:" << std::endl;
    Part mdfPart("Фасад_МДФ", Material::eMDF);
    clones[1]->Process(mdfPart);

    std::cout << "\n=== КОНЕЦ ПРОГРАММЫ. УНИЧТОЖЕНИЕ ОБЪЕКТОВ ===" << std::endl;
    return 0;
}
