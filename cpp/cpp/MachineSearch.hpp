#pragma once
#include <algorithm>
#include <memory>
#include <string_view>
#include <vector>
#include "BaseMachine.hpp"

namespace furniture
{

    using MachineStorage = std::vector<std::unique_ptr<BaseMachine>>;

    // Обе перегрузки из ЛР 6 сохранили имя и набор параметров, но ручной
    // цикл заменил АЛГОРИТМ find_if: версия выбирается компилятором по-прежнему.
    // Перегрузка 1: найти станок по названию
    inline const BaseMachine* Find(const MachineStorage& machines, std::string_view name)
    {
        auto found = std::ranges::find_if(machines, [name](const auto& machine) {
            return machine->GetName() == name;
        });
        return found != machines.end() ? found->get() : nullptr;
    }

    // Перегрузка 2: найти станок по инвентарному номеру
    inline const BaseMachine* Find(const MachineStorage& machines, int inventoryNumber)
    {
        auto found = std::ranges::find_if(machines, [inventoryNumber](const auto& machine) {
            return machine->GetInventoryNumber() == inventoryNumber;
        });
        return found != machines.end() ? found->get() : nullptr;
    }

}
