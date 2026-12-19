#pragma once
#include <memory>
#include "IProcessingMode.hpp"

namespace furniture
{

    // Стандартный режим: полная обработка, два прохода.
    class StandardMode final : public IProcessingMode
    {
    public:
        [[nodiscard]] std::string_view GetName() const override
        {
            return "стандартный";
        }

        [[nodiscard]] int Passes() const override
        {
            return 2;
        }

        [[nodiscard]] std::unique_ptr<IProcessingMode> Clone() const override
        {
            return std::make_unique<StandardMode>(*this);
        }
    };

    // Ускоренный режим: один проход, быстрее, но грубее.
    class FastMode final : public IProcessingMode
    {
    public:
        [[nodiscard]] std::string_view GetName() const override
        {
            return "ускоренный";
        }

        [[nodiscard]] int Passes() const override
        {
            return 1;
        }

        [[nodiscard]] std::unique_ptr<IProcessingMode> Clone() const override
        {
            return std::make_unique<FastMode>(*this);
        }
    };

}
