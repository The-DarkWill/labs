#pragma once
#include <memory>
#include <string>
#include <string_view>

namespace furniture
{

    class ProductionLine;
    class Part;

    // Абстрактный базовый класс станка: общие поля (имя, инвентарный номер,
    // линия) и общее поведение. Метод Process — чисто виртуальный:
    // каждый тип станка обрабатывает деталь по-своему.
    // Создать объект BaseMachine нельзя — только объект наследника.
    class BaseMachine
    {
    public:
        BaseMachine(std::string_view name, std::shared_ptr<ProductionLine> line);

        // Виртуальный деструктор: станки уничтожаются через указатель на базу.
        // Без virtual удаление наследника через BaseMachine* —
        // неопределённое поведение: деструктор наследника не вызовется.
        virtual ~BaseMachine();

        // Чисто виртуальный метод: у каждого типа станка своя обработка
        virtual void Process(Part& part) const = 0;

        // Виртуальный метод с реализацией: наследник может дополнить его
        // (вызвав BaseMachine::Describe()) или заменить полностью
        virtual std::string Describe() const;

        // Клонирование через базовый класс: возвращает копию нужного типа,
        // даже когда известен только указатель на BaseMachine
        [[nodiscard]] virtual std::unique_ptr<BaseMachine> Clone() const = 0;

        // Закрепить станок на линии: передаём текущий объект (*this) линии
        void MoveToLine(ProductionLine& line) const;

        // Переименовать линию: общий ресурс — изменение видно всем копиям
        void RenameLine(std::string_view name);

        // Геттер названия станка
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Геттер инвентарного номера
        [[nodiscard]] int GetInventoryNumber() const
        {
            return m_inventoryNumber;
        }

        // Статический метод: генерирует следующий инвентарный номер.
        // Вызывается без объекта — номер является свойством всего цеха.
        static int NextInventoryNumber();

        // Правило пяти: оператор присваивания копированием с защитой
        // от самоприсваивания (this)
        BaseMachine& operator=(const BaseMachine& other);

    protected:
        // Правило пяти: специальные операции объявлены явно.
        // Копирующий конструктор защищён: им пользуются наследники и Clone(),
        // случайно «срезать» объект до базовой части снаружи нельзя.
        BaseMachine(const BaseMachine& other) = default;
        BaseMachine(BaseMachine&& other) noexcept;
        BaseMachine& operator=(BaseMachine&& other) noexcept;

        // Общая часть описания: нужна наследникам, остальному коду — нет
        [[nodiscard]] std::string Header() const;

        // Линия станка: нужна наследникам при глубоком копировании
        [[nodiscard]] const std::shared_ptr<ProductionLine>& GetLine() const;

        // Заменить линию своей копией (шаг глубокого копирования)
        void ReplaceLine(std::shared_ptr<ProductionLine> line);

    private:
        static constexpr auto TAG = "machine";

        // inline static (C++17): одно значение на весь цех, а не на каждый станок
        inline static int s_lastNumber{ 0 };

        int m_inventoryNumber{};
        std::string m_name{};
        std::shared_ptr<ProductionLine> m_line{};
    };

}
