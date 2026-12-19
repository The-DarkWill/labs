namespace FurnitureWorkshop;

// Базовое исключение предметной области мебельного цеха — наследник Exception.
public class WoodworkException : Exception
{
    public WoodworkException(string message)
        : base(message)
    {
    }
}

// ПРАВИЛО 2: попытка шлифовки МДФ — разрушает защитный слой плиты
public class MdfSandingException : WoodworkException
{
    public MdfSandingException(string machineName)
        : base($"Шлифовка МДФ запрещена: станок «{machineName}». Деталь отправлена в брак.")
    {
    }
}

// ПРАВИЛО 4: сломанный станок (или станок на ТО) не может работать
public class BrokenMachineException : WoodworkException
{
    public BrokenMachineException(string machineName)
        : base($"Станок «{machineName}» не работает: требуется ремонт/ТО.")
    {
    }
}
