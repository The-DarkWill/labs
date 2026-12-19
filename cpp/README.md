# Лабораторная работа №5, часть 1 — C++: полиморфизм

Продолжение ЛР 4. В иерархию станков добавлены интерфейсы, объекты поведения (стратегия режимов обработки) и исключения: проверки правил предметной области теперь бросают исключения вместо печати сообщений. `new` и `delete` в проекте по-прежнему нет.

## Сборка и запуск (нужен MSVC, из Developer Command Prompt)

```bash
cd cpp
cl /EHsc /std:c++20 /W4 /utf-8 Part.cpp ProductionLine.cpp BaseMachine.cpp CuttingMachine.cpp SandingMachine.cpp AssemblyMachine.cpp main.cpp /Fe:app.exe
app.exe
```

Если в консоли Windows вместо русских букв вопросительные знаки — выполните `chcp 65001`.

## Что демонстрирует программа

| Требование | Где |
|---|---|
| Интерфейс `I*` | `IProcessingMode` (объект поведения) и `IRepairable` (ремонтопригодность): только чисто виртуальные методы + виртуальный деструктор, без полей |
| Использование интерфейса | `IRepairable` реализуют `SandingMachine` и `AssemblyMachine`; код `RepairEquipment(IRepairable&)` не знает конкретных классов |
| Множественное наследование | `class SandingMachine : public BaseMachine, public IRepairable` |
| Раннее и позднее связывание | невиртуальный `GetKind()` через указатель на базу → «станок» (раннее); виртуальный `Describe()` → версия наследника (позднее) |
| `dynamic_cast` | через `BaseMachine*`: станки → `IRepairable*` (ремонт), `CuttingMachine` → `nullptr` («ремонтом не занимается») |
| Конфигурирование | `IProcessingMode` + `StandardMode` (2 прохода) / `FastMode` (1 проход); станок хранит `unique_ptr<IProcessingMode>`; статическое — в конструкторе, динамическое — `SetMode()` |
| Исключения | правила 2 и 4 из ЛР 2 бросают исключения: `MdfSandingException`, `BrokenMachineException` — наследники `WoodworkException : std::runtime_error`; `catch` от частного к общему, по `const&` |
| `noexcept` | деструкторы и перемещающие операции `BaseMachine` помечены `noexcept` |

## Иерархия

```
IProcessingMode (interface)          IRepairable (interface)
├── StandardMode (2 прохода)         реализуют SandingMachine,
└── FastMode (1 проход)              AssemblyMachine; CuttingMachine — нет

BaseMachine (abstract) ── хранит unique_ptr<IProcessingMode>
├── CuttingMachine
├── SandingMachine : BaseMachine, IRepairable
└── AssemblyMachine final : BaseMachine, IRepairable
```

## Исключения предметной области

- `WoodworkException : std::runtime_error` — базовое исключение цеха;
- `MdfSandingException` — правило 2 (шлифовка МДФ запрещена), бросается в `SandingMachine::Process`;
- `BrokenMachineException` — правило 4 (станок не работает), бросается в `BaseMachine::EnsureWorking()`.

Обработчики идут от частного типа к общему (`MdfSandingException` → `WoodworkException`), перехватывают по `const&`, пустых `catch` и перехвата «на всякий случай» нет.
