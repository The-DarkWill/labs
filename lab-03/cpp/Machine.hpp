#pragma once
#include <memory>
#include <string>
#include <string_view>
#include "Enums.hpp"

namespace furniture
{

    class Part;

    // Станок выполняет одну технологическую операцию над деталью.
    // Связь с деталью — агрегация: станок деталью не владеет,
    // а наблюдает за ней через std::weak_ptr.
    // Живость детали проверяется через lock(): если владелец уничтожил
    // объект, lock() вернёт пустой указатель, и станок это обработает.
    class Machine
    {
    public:
        Machine(std::string_view name, MachineType type);

        Machine(const Machine&) = delete;
        Machine(Machine&&) = delete;
        Machine& operator=(const Machine&) = delete;
        Machine& operator=(Machine&&) = delete;

        ~Machine();

        // Назначить деталь для обработки (владение остаётся у внешнего владельца)
        void AssignPart(const std::shared_ptr<Part>& part);

        // Запустить обработку назначенной детали
        void StartProcessing();

        // Перевести станок в состояние поломки
        void BreakDown();

        // Вывести текущее состояние станка
        void PrintState() const;

        // Геттеры текущего состояния станка
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Геттер типа станка
        [[nodiscard]] auto GetType() const
        {
            return m_type;
        }

        // Геттер состояния станка
        [[nodiscard]] auto GetState() const
        {
            return m_state;
        }

    private:
        static constexpr auto TAG = "machine";

        std::string  m_name;
        MachineType  m_type;
        MachineState m_state{ MachineState::eWorking };
        std::weak_ptr<Part> m_currentPart{};
    };

}
