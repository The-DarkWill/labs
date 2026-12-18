# Экспорт диаграмм в PNG

draw.io CLI в системе недоступен, поэтому PNG-файлы сюда не положены (чтобы не сдавать битые файлы).

## Как экспортировать вручную

1. Откройте `../src/use-case.drawio` и `../src/class-model.drawio` в draw.io Desktop.
2. Меню **File → Export as → PNG…**
3. Настройки экспорта:
   - Zoom: 200% (или «Fit page» для class-model — диаграмма широкая);
   - Transparent Background: выключить (белый фон);
   - Border Width: 10.
4. Сохраните как `use-case.png` и `class-model.png` **в эту папку** (`docs/diagrams/export/`).

Альтернатива через CLI (если draw.io Desktop установлен, из PowerShell):

```powershell
& "$env:LOCALAPPDATA\Programs\draw.io\draw.io.exe" -x -f png -s 2 -o docs/diagrams/export/use-case.png docs/diagrams/src/use-case.drawio
& "$env:LOCALAPPDATA\Programs\draw.io\draw.io.exe" -x -f png -s 2 -o docs/diagrams/export/class-model.png docs/diagrams/src/class-model.drawio
```
