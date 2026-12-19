#pragma once
#include <concepts>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>
#include "BaseMachine.hpp"

namespace furniture
{

    // Шаблонный класс: каталог станков одного типа.
    // Ограничение концептом: T — наследник абстрактного BaseMachine,
    // поэтому каталог может вызывать GetName(), Describe(), IsWorking().
    // Попытка создать MachineCatalog<Part> не скомпилируется.
    template <typename T>
        requires std::derived_from<T, BaseMachine>
    class MachineCatalog
    {
    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_machines{};

    public:
        explicit MachineCatalog(std::string_view name)
            : m_name{ name }
        {
        }

        // Нешаблонный метод: добавить станок в каталог
        void Add(std::unique_ptr<T> machine)
        {
            m_machines.push_back(std::move(machine));
        }

        // Нешаблонный метод: число станков
        [[nodiscard]] std::size_t Size() const
        {
            return m_machines.size();
        }

        // Индексация: возвращает T&, все методы типа доступны без dynamic_cast
        T& operator[](std::size_t index)
        {
            return *m_machines.at(index);  // at проверяет границы
        }

        // Нешаблонный метод: число работающих станков
        [[nodiscard]] std::size_t CountWorking() const
        {
            std::size_t count = 0;
            for (const auto& machine : m_machines)
            {
                if (machine->IsWorking())
                {
                    ++count;
                }
            }
            return count;
        }

        // Отдать все станки, остаться пустым.
        // Публичный: его вызывают шаблонные методы TakeAll других
        // инстанциаций (MachineCatalog<BaseMachine> и MachineCatalog<U> —
        // разные классы с разными приватными членами).
        std::vector<std::unique_ptr<T>> ReleaseAll()
        {
            return std::exchange(m_machines, {});
        }

        // ШАБЛОННЫЙ МЕТОД: свой параметр U помимо параметра класса T.
        // Переносит в себя все станки из каталога более узкого типа U.
        template <typename U>
            requires std::derived_from<U, T>
        void TakeAll(MachineCatalog<U>& other)
        {
            for (auto& machine : other.ReleaseAll())
            {
                m_machines.push_back(std::move(machine));
            }
        }
    };

}
