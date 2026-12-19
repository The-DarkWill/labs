#pragma once
#include <memory>
#include <ostream>
#include <string>
#include <string_view>

namespace furniture
{

    class ProductionLine;
    class Part;
    class IProcessingMode;

    // Абстрактный базовый класс станка. Общие поля (имя, инвентарный номер,
    // линия, режим обработки) и общее поведение. Метод Process — чисто
    // виртуальный: каждый тип станка обрабатывает деталь по-своему.
    class BaseMachine
    {
    public:
        BaseMachine(std::string_view name,
            std::shared_ptr<ProductionLine> line,
            std::unique_ptr<IProcessingMode> mode);

        // Виртуальный деструктор: станки уничтожаются через указатель на базу.
        // noexcept: деструктор не должен бросать исключений — при свёртке
        // стека это аварийно завершило бы программу.
        virtual ~BaseMachine() noexcept;

        // Чисто виртуальный метод: у каждого типа станка своя обработка
        virtual void Process(Part& part) const = 0;

        // Виртуальный метод с реализацией: наследник может дополнить его
        // (вызвав BaseMachine::Describe()) или заменить полностью
        virtual std::string Describe() const;

        // Клонирование через базовый класс
        [[nodiscard]] virtual std::unique_ptr<BaseMachine> Clone() const = 0;

        // Закрепить станок на линии: передаём текущий объект (*this) линии
        void MoveToLine(ProductionLine& line) const;

        // Переименовать линию: общий ресурс — изменение видно всем копиям
        void RenameLine(std::string_view name);

        // Перевести станок в состояние поломки (правило 4)
        void BreakDown();

        // Динамическое конфигурирование: подмена объекта поведения
        // во время работы — станок меняет режим обработки
        void SetMode(std::unique_ptr<IProcessingMode> mode);

        // Невиртуальный метод: выбирается при компиляции по типу
        // указателя или ссылки (раннее связывание)
        [[nodiscard]] std::string_view GetKind() const
        {
            return "станок";
        }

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

        // Работоспособность: используется каталогом (CountWorking) и Repair()
        [[nodiscard]] bool IsWorking() const
        {
            return m_working;
        }

        // Статический метод: генерирует следующий инвентарный номер
        static int NextInventoryNumber();

        // Правило пяти: оператор присваивания копированием с защитой
        // от самоприсваивания (this)
        BaseMachine& operator=(const BaseMachine& other);

    protected:
        // Правило пяти: специальные операции объявлены явно.
        // Копирующий конструктор защищён (защита от срезки) и реализован
        // вручную: копирует поля, а режим клонирует через интерфейс.
        BaseMachine(const BaseMachine& other);
        BaseMachine(BaseMachine&& other) noexcept;
        BaseMachine& operator=(BaseMachine&& other) noexcept;

        // Общая часть описания: нужна наследникам, остальному коду — нет
        [[nodiscard]] std::string Header() const;

        // Линия станка: нужна наследникам при глубоком копировании
        [[nodiscard]] const std::shared_ptr<ProductionLine>& GetLine() const;

        // Заменить линию своей копией (шаг глубокого копирования)
        void ReplaceLine(std::shared_ptr<ProductionLine> line);

        // Режим обработки: объект поведения, нужен наследникам в Process
        [[nodiscard]] const IProcessingMode& GetMode() const;

        // ПРАВИЛО 4: бросает BrokenMachineException, если станок не работает
        void EnsureWorking() const;

        // Вернуть станок в рабочее состояние (вызывается из Repair())
        void Restore();

    private:
        static constexpr auto TAG = "machine";

        inline static int s_lastNumber{ 0 };

        int m_inventoryNumber{};
        std::string m_name{};
        std::shared_ptr<ProductionLine> m_line{};
        std::unique_ptr<IProcessingMode> m_mode{};  // объект поведения
        bool m_working{ true };
    };

    // Оператор вывода для иерархии: печатает описание настоящего типа объекта
    // (позднее связывание через виртуальный Describe()). friend не нужен:
    // Describe() открытый.
    inline std::ostream& operator<<(std::ostream& out, const BaseMachine& machine)
    {
        return out << machine.Describe();
    }

}
