#pragma once
#include <stdexcept>
#include <string>
#include <string_view>

namespace furniture
{

    // Базовое исключение предметной области мебельного цеха.
    // Наследник std::runtime_error: нарушение правила обнаруживается
    // во время работы программы.
    class WoodworkException : public std::runtime_error
    {
    public:
        explicit WoodworkException(const std::string& message)
            : std::runtime_error{ message }
        {
        }
    };

    // ПРАВИЛО 2: попытка шлифовки МДФ — разрушает защитный слой плиты
    class MdfSandingException final : public WoodworkException
    {
    public:
        explicit MdfSandingException(std::string_view machineName)
            : WoodworkException{ "Шлифовка МДФ запрещена: станок «"
                + std::string{ machineName } + "». Деталь отправлена в брак." }
        {
        }
    };

    // ПРАВИЛО 4: сломанный станок (или станок на ТО) не может работать
    class BrokenMachineException final : public WoodworkException
    {
    public:
        explicit BrokenMachineException(std::string_view machineName)
            : WoodworkException{ "Станок «" + std::string{ machineName }
                + "» не работает: требуется ремонт/ТО." }
        {
        }
    };

}
