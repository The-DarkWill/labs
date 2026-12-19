#pragma once
#include <concepts>
#include <stdexcept>

namespace furniture
{

    // Концепт: тип — целое или число с плавающей точкой.
    // Без ограничения шаблон принял бы что угодно, и ошибка возникла бы
    // где-то внутри тела; с концептом компилятор отказывает сразу.
    template <typename T>
    concept Numeric = std::integral<T> || std::floating_point<T>;

    // Шаблонная функция: процент выполненной работы цеха.
    // Формула одна, а типы разные: число станков — целое, доля смены — дробная.
    template <Numeric T>
    [[nodiscard]] double Percent(T part, T whole)
    {
        if (whole == 0)
        {
            throw std::invalid_argument{ "Percent: whole == 0" };
        }
        return 100.0 * static_cast<double>(part) / static_cast<double>(whole);
    }

}
