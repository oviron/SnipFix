<div align="center">

<a href="https://github.com/oviron/SnipFix"><img src="https://raw.githubusercontent.com/oviron/oviron/main/brand/banner-SnipFix.jpg" alt="SnipFix: точные цвета скриншотов в Windows при включённом HDR" width="100%"></a>

# SnipFix

[English](README.md) · **Русский**

<p>
<a href="https://github.com/oviron/SnipFix/releases/latest"><img src="https://img.shields.io/github/v/release/oviron/SnipFix?style=flat-square&color=1FD1B2&labelColor=162B3D" alt="Последний выпуск"></a>
<a href="https://github.com/oviron/SnipFix/actions/workflows/build.yml"><img src="https://img.shields.io/github/actions/workflow/status/oviron/SnipFix/build.yml?branch=master&style=flat-square&label=build&labelColor=162B3D" alt="Состояние сборки"></a>
<img src="https://img.shields.io/badge/Windows-10%201709%2B%20%7C%2011-2B6CB0?style=flat-square&labelColor=162B3D" alt="Windows 10 1709 и новее, Windows 11">
<a href="LICENSE"><img src="https://img.shields.io/badge/license-MIT-2B6CB0?style=flat-square&labelColor=162B3D" alt="Лицензия MIT"></a>
</p>

</div>

При включённом HDR скриншоты браузеров и программ на Electron (Edge, Chrome, Discord, VS Code, Steam) в Windows бывают
пересвечены. SnipFix — маленькая программа в трее, с которой их цвета остаются точными. Снимать можно тем же, чем и
раньше: «Ножницами», PrtScn или Snipaste.

**Статус:** стабильная, 64-разрядные Windows 10 1709 и новее и Windows 11. Поддержка Snipaste появилась в 1.1.0: время
срабатывания и горячие клавиши проверены со Snipaste 2.11.3, но ещё не на настоящем HDR-экране и не с версией из
Microsoft Store.

## Что исправляется

Окно Chromium в режиме HDR, яркость SDR-содержимого — 240 нит:

| Цвет на странице | Обычный скриншот | Со SnipFix |
|---|---|---|
| ![#00CE7A](https://img.shields.io/badge/%2300CE7A-00CE7A?style=flat-square) | ![#00FFCA](https://img.shields.io/badge/%2300FFCA-00FFCA?style=flat-square) | ![#00CE7A](https://img.shields.io/badge/%2300CE7A-00CE7A?style=flat-square) |
| ![#808080](https://img.shields.io/badge/%23808080-808080?style=flat-square) | ![#D2D2D2](https://img.shields.io/badge/%23D2D2D2-D2D2D2?style=flat-square) | ![#808080](https://img.shields.io/badge/%23808080-808080?style=flat-square) |

Это образцы, нарисованные по значениям цветов, а не скриншоты. Собственный корректор цветов HDR в «Ножницах» не
спасает: он меняет тона каждого снимка, и белый становится `#E1E1E1`.

## Возможности

- **«Ножницы»**, как бы вы их ни открыли: Win+Shift+S, PrtScn, кнопка «Создать».
- **Win+PrtScn и Alt+PrtScn**, а также просто PrtScn, если он не открывает «Ножницы».
- **Горячие клавиши Snipaste**: снимок (F1), снимок с копированием (Ctrl+F1), Custom snip или те, что вы задали сами.
- **Ваша яркость всегда возвращается**, даже если SnipFix завершили посреди снимка.
- **Один файл на 13,5 КБ**: без установщика и рантаймов. Между снимками программа спит.

## Установка

1. Скачайте `SnipFix.exe` из [последнего выпуска](https://github.com/oviron/SnipFix/releases/latest) и положите в
   папку, где он сможет остаться.
2. Запустите. В трее появится янтарный значок с буквой **H**, возможно, за стрелкой `^`.
3. Выключите коррекцию HDR в программе для скриншотов, иначе она изменит и без того верные цвета:
   - «Ножницы»: корректор цветов снимков HDR (HDR screenshot color corrector);
   - Snipaste: Adjust colors for screenshots taken on HDR monitors (Snip > Display). Она приглушает яркие цвета и может взять
     кадр, снятый до нажатия.

Файл не подписан, поэтому SmartScreen может показать предупреждение. Чтобы проверить загрузку, сравните результат с
файлом `SnipFix.exe.sha256` из того же выпуска:

```powershell
Get-FileHash .\SnipFix.exe
```

### Требования

- 64-разрядная Windows 10 1709 или новее либо Windows 11.
- Включённый HDR и яркость SDR-содержимого выше 80 нит. Иначе исправлять нечего, и SnipFix ничего не делает.

### Права

SnipFix работает от обычного пользователя и никогда не просит прав администратора. Перехват клавиатуры нужен, чтобы
заметить PrtScn и горячие клавиши Snipaste до начала снимка; нажатия не сохраняются и не меняются. Сетевого кода в
программе нет.

### Работа, автозапуск, выход

Делайте скриншоты как обычно. Экран темнеет примерно на четверть секунды: в этот момент и работает исправление.

В меню значка (правая кнопка мыши) есть «Запускать вместе с Windows» и «Выход», других настроек нет. Автозапуск помнит,
где лежит файл: если вы его перенесли, выключите и снова включите автозапуск. Меню на русском или английском, по языку
Windows.

## Как это работает

### В чём проблема

При включённом HDR Windows показывает обычные программы с яркостью, заданной ползунком «Яркость SDR-содержимого»
(допустим, 240 нит; 1.0 в scRGB — это 80 нит, то есть белый SDR равен 3.0). Обычные 8-битные окна делает ярче
композитор, а в снимок попадают их исходные пиксели, поэтому цвета точные.

Окна Chromium и Electron целиком переходят на буфер FP16 scRGB, как только показывают любую картинку не в точном sRGB:
фото в Display P3, HDR-изображение, даже PNG с блоками `gAMA` + `cHRM` (например, логотип рейтинга ESRB на Metacritic).
См. `ui/display/win/screen_win.cc` и `cc/paint/paint_image.cc` в исходниках Chromium. После этого они сами умножают
свои цвета SDR на 3, а любой способ захвата (GDI, Win+PrtScn, «Ножницы» без корректора) обрезает всё, что выше 1.0.

### Решение

На время снимка SnipFix ставит белый SDR на 80 нит, и множитель становится равен 1, а затем отправляет окнам Chromium
сообщение `WM_DISPLAYCHANGE`. Они читают уровень только при запуске и по этому сообщению и перерисовываются примерно за
30 мс. После снимка ваш уровень возвращается.

```mermaid
sequenceDiagram
    participant You as Вы
    participant Windows
    participant SnipFix
    participant Chromium as Окна Chromium
    You->>Windows: Win+Shift+S
    Windows-->>SnipFix: создано окно «Ножниц»
    SnipFix->>Windows: белый SDR на 80 нит
    SnipFix->>Chromium: WM_DISPLAYCHANGE
    Chromium->>Chromium: перерисовка с множителем 1
    Windows->>Windows: экран снят, цвета точные
    Windows-->>SnipFix: окно «Ножниц» показано
    SnipFix->>Windows: через 50 мс ваш уровень
    SnipFix->>Chromium: WM_DISPLAYCHANGE
```

| Снимок | Что запускает исправление | Когда возвращается ваш уровень |
|---|---|---|
| «Ножницы» | создание их окна поверх экрана (`SnipOverlayRootWindow`), примерно за 150 мс до захвата | через 50 мс после показа окна: кадр к этому времени уже снят |
| Win+PrtScn, Alt+PrtScn, PrtScn | нажатие, до того как его получит Windows | через 250 мс |
| Горячие клавиши Snipaste | нажатие, до того как его получит Snipaste | через 50 мс после показа окна Snipaste |

Клавиши Snipaste берутся из его `config.ini` (рядом со `Snipaste.exe` или в папке пакета у версии из Store) и
перечитываются при изменении файла.

**Экран не останется тёмным.** Если окно так и не появилось, уровень вернёт таймер: через 2 с для «Ножниц» и через 1 с
для Snipaste. Пока уровень понижен, исходное значение хранится в `HKCU\Software\SnipFix\Pending`: если SnipFix завершат
именно в этот момент, оно вернётся при следующем запуске.

## Ограничения

- Настоящее HDR-содержимое (игра, HDR-видео) в SDR-скриншоте по-прежнему обрезается.
- В Snipaste не поддерживаются снимки из значка в трее, командной строки и своих команд, снимки с задержкой, а также
  перенесённый в другое место `config.ini`.
- Windows не показывает обычной программе клавиши, нажатые, пока впереди окно администратора, поэтому PrtScn и клавиши
  Snipaste там не обрабатываются. «Ножницы» распознаются по окну, а не по клавише.
- Уровень белого SDR задаётся через `DisplayConfigSetDeviceInfo` с закрытым типом `0xFFFFFFEE`, как это делает ползунок в
  «Параметрах» (и Twinkle Tray). Обновление Windows может это изменить, тогда SnipFix просто перестанет помогать.

## Обновление и удаление

**Обновление:** выберите «Выход» в меню значка, замените `SnipFix.exe` новым и запустите. Автозапуск сохранится, если файл
лежит там же. Что изменилось, написано в [списке изменений](CHANGELOG.md) (на английском).

**Удаление:** снимите галочку «Запускать вместе с Windows», выберите «Выход» и удалите `SnipFix.exe`. Может остаться
пустой раздел реестра, его тоже можно удалить:

```powershell
reg delete "HKCU\Software\SnipFix" /f
```

## Если что-то не так

**Цвета тусклые, белый стал серым.** Не выключена коррекция HDR в «Ножницах» или Snipaste, см. [установку](#установка).

**Цвета всё равно пересвечены.** Проверьте, что значок есть в трее, что на снимке нет настоящего HDR-содержимого и что
способ съёмки не входит в [ограничения](#ограничения).

**Экран остался тёмным.** Запустите SnipFix ещё раз: он вернёт сохранённый уровень. Его можно задать и вручную ползунком
«Яркость SDR-содержимого» в настройках HDR экрана.

**При запуске ничего не происходит.** Вторая копия молча завершается. Поищите значок за стрелкой `^` в трее.

Другое? [Создайте issue](https://github.com/oviron/SnipFix/issues): укажите версию Windows, программу на снимке и способ
съёмки.

## Разработка

Чистый C и Windows API, без рантайма C. Выпуски собираются LLVM-MinGW 20261006, сборка воспроизводимая.

```sh
CC=x86_64-w64-mingw32-clang ./build.sh   # build/SnipFix.exe через LLVM-MinGW
./build.sh                               # то же через MinGW-w64 GCC
./build.sh test                          # модульные тесты конечного автомата, любая ОС
```

`tests/live_test.ps1` (PowerShell 7, включённый HDR, Microsoft Edge) проверяет запущенный SnipFix с настоящими
«Ножницами»: страница с эталонными цветами и PNG с `gAMA` + `cHRM` в отдельном Edge, все способы съёмки, время
затемнения, возврат яркости и восстановление после сбоя. Если запущен Snipaste, проверяется и он. С `-NoSnipFix` это
контрольный прогон без SnipFix: все проверки на окне FP16 тогда не проходят.

CI запускает модульные тесты с GCC и clang, собирает программу обоими компиляторами и проверяет, что exe импортирует
только `kernel32`, `user32`, `shell32`, `gdi32` и `advapi32`.

[Как участвовать](https://github.com/oviron/.github/blob/main/CONTRIBUTING.md) ·
[Безопасность](https://github.com/oviron/.github/blob/main/SECURITY.md)

## Другие проекты

- [Switchy](https://github.com/oviron/Switchy): переключение раскладки клавишей Caps Lock. Тот же подход: один крошечный
  exe без рантаймов.
- [discord-drover-rs](https://github.com/oviron/discord-drover-rs): прокси для Discord в Windows, на Rust.

## Лицензия

[MIT](LICENSE)
