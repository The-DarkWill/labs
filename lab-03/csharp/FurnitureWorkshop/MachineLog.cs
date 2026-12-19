namespace FurnitureWorkshop;

// Журнал обработки — вспомогательный ресурс.
// Деструктора в C# нет, поэтому ресурс освобождается явно:
// Dispose() вызывается гарантированно при выходе из блока using.
public class MachineLog : IDisposable
{
    private readonly string _title;
    private bool _disposed;

    public MachineLog(string title)
    {
        _title = title;
        Console.WriteLine($"[+] Журнал открыт: {_title}");
    }

    public void Write(string line)
    {
        Console.WriteLine($"      {line}");
    }

    public void Dispose()
    {
        if (_disposed)
        {
            return;
        }

        _disposed = true;
        Console.WriteLine($"[-] Журнал закрыт: {_title} (ресурс освобождён при выходе из блока using)");
    }
}
