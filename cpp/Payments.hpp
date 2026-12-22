#pragma once
#include <iostream>
#include <string>
#include <variant>
#include "Rubles.hpp"

namespace furniture
{

    // Способы оплаты заказа: значение бывает ровно одного из этих типов.
    struct Cash
    {
        Rubles amount{};
    };

    struct Card
    {
        Rubles amount{};
        std::string lastDigits{};
    };

    struct Installment
    {
        Rubles amount{};
        int months{};
    };

    using Payment = std::variant<Cash, Card, Installment>;

    // Собирает несколько лямбд в один объект: их operator() становятся
    // перегрузками одного имени, и std::visit выбирает нужную по типу.
    // C++20 сам выводит типы, если передать лямбды прямо в скобках.
    template <typename... Handlers>
    struct Overloaded : Handlers...
    {
        using Handlers::operator()...;
    };

}

// Обработка платежа: visit вызывает лямбду с тем типом, который сейчас хранится
inline std::ostream& operator<<(std::ostream& out, const furniture::Payment& payment)
{
    std::visit(furniture::Overloaded{
        [](const furniture::Cash& cash) {
            std::cout << "наличными " << cash.amount;
        },
        [](const furniture::Card& card) {
            std::cout << "картой *" << card.lastDigits << " " << card.amount;
        },
        [](const furniture::Installment& installment) {
            std::cout << "рассрочка: " << installment.amount << " на "
                << installment.months << " мес.";
        },
    }, payment);
    return out;
}
