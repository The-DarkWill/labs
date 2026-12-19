#pragma once
#include <string>
#include <string_view>
#include "Enums.hpp"

namespace furniture
{

    // Деталь — промежуточный продукт, проходящий этапы обработки
    class Part
    {
    public:
        // Конструктор по умолчанию
        Part();

        // Основной конструктор с параметрами
        Part(std::string_view name, Material material);

        // Запрет копирующих операций
        Part(const Part&) = delete;
        Part(Part&&) = delete;
        Part& operator=(const Part&) = delete;
        Part& operator=(Part&&) = delete;

        // Деструктор с сообщением об уничтожении
        ~Part();

        // Перевод детали в состояние готовности к следующему этапу
        void PrepareForNextStage();

        // Печать текущего состояния детали
        void PrintState() const;

        // Получение названия детали
        [[nodiscard]] std::string_view GetName() const
        {
            return m_name;
        }

        // Получение типа материала детали
        [[nodiscard]] auto GetMaterial() const
        {
            return m_material;
        }

        // Проверка готовности к следующему этапу
        [[nodiscard]] auto IsReadyForNextStage() const
        {
            return m_isReadyForNextStage;
        }

    private:
        static constexpr auto TAG = "part";
        static constexpr auto BASE_NAME = "unnamed";

        std::string m_name{ BASE_NAME };
        Material    m_material{ Material::eSolidWood };
        bool        m_isReadyForNextStage{ false };
    };

}