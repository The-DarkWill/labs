#include "Machine.hpp"
#include "Part.hpp"
#include <iostream>

namespace furniture
{

    Machine::Machine(std::string_view name, MachineType type)
        : m_name{ name }
        , m_type{ type }
        , m_state{ MachineState::eWorking }
    {
        std::cout << "[" << TAG << "] Создан станок: " << m_name << std::endl;
    }

    Machine::~Machine()
    {
        std::cout << "[" << TAG << "] Уничтожен станок: " << m_name << std::endl;
    }

    void Machine::AssignPart(const std::shared_ptr<Part>& part)
    {
        m_currentPart = part;
        std::cout << "[" << TAG << "] " << m_name << ": назначена деталь для обработки." << std::endl;
    }

    void Machine::StartProcessing()
    {
        // ПРАВИЛО 4: Работоспособность станка
        if (m_state != MachineState::eWorking)
        {
            std::cerr << "[Ошибка] Станок " << m_name
                << " не может работать (состояние: "
                << static_cast<int>(m_state)
                << "). Требуется ремонт/ТО." << std::endl;
            return;
        }

        // weak_ptr не продлевает жизнь детали: пока объект жив,
        // lock() возвращает shared_ptr, после смерти владельца — пустой.
        std::shared_ptr<Part> currentPart = m_currentPart.lock();
        if (!currentPart)
        {
            std::cerr << "[Ошибка] Станок " << m_name
                << ": деталь больше не существует (lock() вернул пустой указатель)."
                << std::endl;
            return;
        }

        // ПРАВИЛО 2: Запрет шлифовки МДФ — разрушает защитный слой плиты
        if (m_type == MachineType::eSanding
            && currentPart->GetMaterial() == Material::eMDF)
        {
            std::cerr << "[Ошибка] Станок " << m_name
                << ": шлифовка МДФ запрещена. Деталь отправлена в брак." << std::endl;
            return;
        }

        std::cout << "[" << TAG << "] " << m_name << ": деталь успешно обработана." << std::endl;
        currentPart->PrepareForNextStage();
    }

    void Machine::BreakDown()
    {
        m_state = MachineState::eBroken;
        std::cout << "[" << TAG << "] " << m_name << " сломан!" << std::endl;
    }

    void Machine::PrintState() const
    {
        std::cout << "[" << TAG << "] " << m_name
            << ", Тип: " << static_cast<int>(m_type)
            << ", Состояние: " << static_cast<int>(m_state);

        std::shared_ptr<Part> currentPart = m_currentPart.lock();
        if (currentPart)
        {
            std::cout << ", Текущая деталь: " << currentPart->GetName() << std::endl;
        }
        else
        {
            std::cout << ", Текущая деталь: —" << std::endl;
        }
    }

}
