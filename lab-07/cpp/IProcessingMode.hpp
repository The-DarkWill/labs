#pragma once
#include <memory>
#include <string_view>

namespace furniture
{

    // Интерфейс объекта поведения: режим обработки станка.
    // Контракт: знает своё название, число проходов и умеет клонировать себя.
    // Полей нет — только контракт.
    class IProcessingMode
    {
    public:
        virtual ~IProcessingMode() = default;

        // Название режима
        [[nodiscard]] virtual std::string_view GetName() const = 0;

        // Число проходов обработки детали
        [[nodiscard]] virtual int Passes() const = 0;

        // Клонирование: копия нужного класса через указатель на интерфейс
        [[nodiscard]] virtual std::unique_ptr<IProcessingMode> Clone() const = 0;
    };

}
