#pragma once
#include <string>
#include <string_view>
#include "Enums.hpp"

namespace furniture
{

    class Part;

    // Станок выполняет одну технологическую операцию над деталью.
    // Связь с деталью — агрегация.
    class Machine
    {
    public:
        Machine(std::string_view name, MachineType type);

        Machine(const Machine&) = delete;
        Machine(Machine&&) = delete;
        Machine& operator=(const Machine&) = delete;
        Machine& operator=(Machine&&) = delete;

        ~Machine();

        // Назначить деталь для обработки
        void AssignPart(Part* part);

        // Запустить обработку детали
        void StartProcessing();

        // Перевести станок в состояние поломки
        void BreakDown();

        // Печать состояния станка
        void PrintState() const;

        // Получение названия станка
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Получение типа станка
        [[nodiscard]] auto GetType() const
        {
            return m_type;
        }

        // Получение состояния станка
        [[nodiscard]] auto GetState() const
        {
            return m_state;
        }

    private:
        static constexpr auto TAG = "machine";

        std::string  m_name;
        MachineType  m_type;
        MachineState m_state{ MachineState::eWorking };
        Part* m_currentPart{ nullptr };
    };

}