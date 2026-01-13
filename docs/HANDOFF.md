# CLIPZ2K — Документ передачи проекта

## 🎯 Краткое описание

**CLIPZ2K** — бесплатный VST3/AU плагин-клиппер/лимитер для жанров DariaCore, Hyperflip, Breakcore.

**Особенность:** интерфейс в стиле японского веба 2000-х с ASCII-артом и каомодзи.

---

## 📁 Структура проекта

```
CLIPZ2K/
├── CMakeLists.txt                  # Сборка (JUCE 7)
│
├── Source/
│   ├── PluginProcessor.h/cpp       # Аудио-процессор
│   ├── PluginEditor.h/cpp          # GUI
│   │
│   ├── DSP/
│   │   ├── Clipper.h               # Главный процессор + oversampling
│   │   └── ClipperModes.h          # 6 алгоритмов клиппинга
│   │
│   ├── GUI/                        # (пока пусто, для новых компонентов)
│   │
│   └── Utils/
│       └── Constants.h             # Цвета, параметры, ASCII-символы, каомодзи
│
├── docs/
│   ├── CONCEPT.md                  # Концепция проекта
│   ├── ROADMAP.md                  # План разработки
│   ├── TECHNICAL_SPEC.md           # Техническая спецификация
│   ├── UI_DESIGN.md                # Дизайн интерфейса
│   ├── WAVEFORM_DISPLAY.md         # Спецификация waveform (TO DO)
│   └── HANDOFF.md                  # Этот документ
│
├── Resources/
│   ├── Fonts/                      # Шрифты (пока пусто)
│   └── Images/                     # Картинки (пока пусто)
│
└── Presets/Factory/                # Пресеты (пока пусто)
```

---

## ✅ Что уже реализовано

### DSP (полностью работает)

| Функция | Файл | Статус |
|---------|------|--------|
| Hard Clip | `ClipperModes.h` | ✅ |
| Soft Clip (tanh) | `ClipperModes.h` | ✅ |
| Tube Clip | `ClipperModes.h` | ✅ |
| Tape Clip | `ClipperModes.h` | ✅ |
| Crush (bit reduction) | `ClipperModes.h` | ✅ |
| Fold (wave folding) | `ClipperModes.h` | ✅ |
| Oversampling 1x/2x/4x/8x | `Clipper.h` | ✅ |

### Параметры (APVTS)

| Параметр | ID | Диапазон | Default |
|----------|----|----------|---------|
| Drive | `drive` | 0-48 dB | 12 dB |
| Ceiling | `ceiling` | -12-0 dB | 0 dB |
| Mix | `mix` | 0-100% | 100% |
| Output | `output` | -24 - +12 dB | 0 dB |
| Clip Mode | `clipMode` | 0-5 | 1 (Soft) |
| Oversample | `oversample` | 0-3 | 2 (4x) |

### GUI (базовая версия)

| Компонент | Статус |
|-----------|--------|
| Header с ASCII-декором | ✅ |
| Level Meters (░▒▓█) | ✅ |
| 4 Knob'а (Drive, Ceiling, Mix, Output) | ✅ |
| Mode Buttons (6 режимов) | ✅ |
| Oversample Buttons | ✅ |
| Footer с каомодзи | ✅ |
| **Waveform Display** | ❌ TO DO |

---

## 🔨 Следующая задача: Waveform Display

**Спецификация:** см. `docs/WAVEFORM_DISPLAY.md`

### Краткий план:

1. Создать `Source/GUI/WaveformDisplay.h` и `.cpp`
2. Реализовать кольцевой буфер для семплов
3. Отрисовка в ASCII-стиле (линия + рамка)
4. Интегрировать в `PluginEditor`
5. Обновлять в `timerCallback()` (30 FPS)

---

## 🎨 Визуальный стиль

### Эстетика
- **Японский веб 2000-х** — перегруженный, "всратый" декор
- **ASCII-арт** — рамки из символов `┌─┐└─┘`, блоки `░▒▓█`
- **Каомодзи** — (◕‿◕✿) (≧◡≦) (╯°□°)╯
- **НЕ неон/хром** — приглушённые цвета

### Цветовая палитра (из Constants.h)

```cpp
sakuraPink   = #FF6B9D   // Основной акцент
skyBlue      = #7EB5FF   // Вторичный акцент  
lavender     = #C4A7FF   // Декор
creamWhite   = #FFFEF0   // Текст
bgDark       = #1A1A1F   // Фон
bgPanel      = #252530   // Панели
border       = #444455   // Рамки
levelOk      = #7FCC7F   // Зелёный (норм)
levelWarn    = #CCCC66   // Жёлтый (warn)
levelClip    = #CC3333   // Красный (clip)
```

---

## 🔧 Сборка

### Требования
- JUCE 7.x
- CMake 3.22+
- C++17 компилятор

### Команды

```bash
cd CLIPZ2K
mkdir build && cd build
cmake .. -DJUCE_DIR=/path/to/JUCE
cmake --build . --config Release
```

### Форматы
- VST3 (Windows, macOS, Linux)
- AU (macOS)
- Standalone (для тестирования)

---

## 📚 Документация

| Файл | Содержимое |
|------|------------|
| `CONCEPT.md` | Философия, референсы, ключевые особенности |
| `ROADMAP.md` | План разработки (6 фаз), критерии готовности |
| `TECHNICAL_SPEC.md` | DSP-архитектура, алгоритмы, параметры, структура кода |
| `UI_DESIGN.md` | Визуальная концепция, цвета, компоненты, примеры кода |
| `WAVEFORM_DISPLAY.md` | Спецификация waveform дисплея (текущая задача) |

---

## 📝 Git история

```
6376771 feat: implement core plugin functionality
e55ddab Initial commit: project documentation and structure
```

---

## ⚠️ Важные заметки

1. **JUCE лицензия** — используем GPLv3 (бесплатно для open-source)

2. **Unicode** — все строки с каомодзи через `juce::CharPointer_UTF8()`

3. **Oversampling** — меняет латентность, нужно вызывать `setLatencySamples()`

4. **Параметры** — используем `AudioProcessorValueTreeState` (APVTS)

5. **GUI обновление** — через `Timer` с 30 FPS

---

## 🎯 Приоритеты

1. **Высокий:** Waveform Display
2. **Средний:** Пресеты, улучшение GUI
3. **Низкий:** Дополнительные режимы, MIDI Learn

---

*Документ создан: 2026-01-13*
