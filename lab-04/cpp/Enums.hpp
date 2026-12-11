#pragma once

namespace furniture
{

    // Типы готовой мебели
    enum class ProductType
    {
        eTable,
        eChair,
        eWardrobe
    };

    // Типы материалов сырья
    enum class Material
    {
        eSolidWood,
        eMDF,
        eMetal
    };

    // Типы станков по технологическим этапам
    enum class MachineType
    {
        eCutting,
        eSanding,
        ePainting,
        eAssembly
    };

    // Состояния работоспособности станка
    enum class MachineState
    {
        eWorking,
        eBroken,
        eMaintenance
    };
}