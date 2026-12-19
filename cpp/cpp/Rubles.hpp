#pragma once
#include <iomanip>
#include <iostream>
#include <span>

namespace furniture
{

    // Денежная сумма: хранит копейки, поддерживает арифметику,
    // сравнения и вывод в поток как обычные числа.
    class Rubles
    {
    private:
        long long m_kopecks{ 0 };

    public:
        Rubles() = default;

        explicit Rubles(long long rubles, int kopecks = 0)
            : m_kopecks{ rubles * 100 + kopecks }
        {
        }

        // Составное присваивание — метод: меняет сам объект
        Rubles& operator+=(Rubles other)
        {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        // Бинарный + — свободная функция-друг, выражен через +=
        friend Rubles operator+(Rubles left, Rubles right)
        {
            left += right;
            return left;
        }

        // Цена * количество
        friend Rubles operator*(Rubles price, int count)
        {
            price.m_kopecks *= count;
            return price;
        }

        // Чтобы работало и 12 * price
        friend Rubles operator*(int count, Rubles price)
        {
            return price * count;
        }

        // Равенство: объявлено явно, чтобы пары == и <=> не могли разойтись
        bool operator==(const Rubles&) const = default;

        // Все шесть сравнений: ==, !=, <, <=, >, >=
        auto operator<=>(const Rubles&) const = default;

        // ДРУЖЕСТВЕННАЯ ФУНКЦИЯ: оператор вывода не может быть методом
        // (левый операнд — поток), но ему нужны закрытые копейки.
        // Класс сам объявляет друга — инкапсуляция не нарушается.
        friend std::ostream& operator<<(std::ostream& out, Rubles money)
        {
            return out << money.m_kopecks / 100 << ","
                << std::setw(2) << std::setfill('0') << money.m_kopecks % 100
                << std::setfill(' ') << " руб.";
        }
    };

    // std::span: «окно» на чужие элементы. Владеет только указателем и
    // длиной, поэтому принимает вектор, std::array и часть любого из них.
    // Суммирует через += — operator+ и operator+= из этого же заголовка.
    inline Rubles Total(std::span<const Rubles> amounts)
    {
        Rubles sum{};
        for (const Rubles amount : amounts)
        {
            sum += amount;
        }
        return sum;
    }

}
