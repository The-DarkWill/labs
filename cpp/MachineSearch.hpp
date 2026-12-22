#pragma once
#include <memory>
#include <string_view>
#include <vector>
#include "BaseMachine.hpp"

namespace furniture
{

    using MachineStorage = std::vector<std::unique_ptr<BaseMachine>>;

    // Перегрузка 1: найти станок по названию
    inline const BaseMachine* Find(const MachineStorage& machines, std::string_view name)
    {
        for (const auto& machine : machines)
        {
            if (machine->GetName() == name)
            {
                return machine.get();
            }
        }
        return nullptr;
    }

    // Перегрузка 2: найти станок по инвентарному номеру
    inline const BaseMachine* Find(const MachineStorage& machines, int inventoryNumber)
    {
        for (const auto& machine : machines)
        {
            if (machine->GetInventoryNumber() == inventoryNumber)
            {
                return machine.get();
            }
        }
        return nullptr;
    }

}
