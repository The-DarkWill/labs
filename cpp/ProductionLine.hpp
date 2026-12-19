#pragma once
#include <string>
#include <string_view>

namespace furniture
{

    class BaseMachine;

    // Производственная линия — общий ресурс цеха.
    // Несколько станков могут быть закреплены за одной линией;
    // копия станка по умолчанию делит линию с оригиналом.
    class ProductionLine
    {
    public:
        explicit ProductionLine(std::string_view name);

        // Геттер названия линии
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Переименовать линию: изменение видно всем, кто делит этот объект
        void Rename(std::string_view name);

        // Линия печатает, какой станок на ней закреплён
        void Announce(const BaseMachine& machine) const;

    private:
        static constexpr auto TAG = "line";

        std::string m_name{};
    };

}
