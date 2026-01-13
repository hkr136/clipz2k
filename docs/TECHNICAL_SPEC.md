# CLIPZ2K — Техническая спецификация

## 🛠️ Технологический стек

### Фреймворк
- **JUCE 7.x** — кроссплатформенный фреймворк для аудио-плагинов
- Лицензия: GPLv3 (бесплатно для open-source проектов)

### Форматы плагинов
- **VST3** — Windows, macOS, Linux
- **AU** (Audio Unit) — macOS
- **AAX** — Pro Tools (опционально, требует аккаунт разработчика)
- **Standalone** — для тестирования

### Компиляторы и сборка
- **Windows:** Visual Studio 2022, MSVC
- **macOS:** Xcode 14+, Clang
- **Linux:** GCC 11+ (опционально)

### Системные требования
- **Windows:** 10/11, 64-bit
- **macOS:** 10.13+ (High Sierra), Intel и Apple Silicon
- **CPU:** SSE2 поддержка (практически любой современный процессор)
- **RAM:** минимально влияет (< 50 MB)

---

## 📁 Структура проекта

```
CLIPZ2K/
├── CLIPZ2K.jucer                    # Projucer файл проекта
├── CMakeLists.txt                   # CMake конфигурация (альтернатива)
│
├── Source/
│   ├── PluginProcessor.h            # Основной аудио-процессор
│   ├── PluginProcessor.cpp
│   ├── PluginEditor.h               # GUI редактор
│   ├── PluginEditor.cpp
│   │
│   ├── DSP/
│   │   ├── Clipper.h                # Базовый класс клиппера
│   │   ├── Clipper.cpp
│   │   ├── ClipperModes.h           # Алгоритмы клиппинга
│   │   ├── ClipperModes.cpp
│   │   ├── Oversampler.h            # Обёртка над juce::dsp::Oversampling
│   │   ├── Oversampler.cpp
│   │   └── Parameters.h             # Определения параметров
│   │
│   ├── GUI/
│   │   ├── LookAndFeel_Y2K.h        # Кастомный Y2K стиль
│   │   ├── LookAndFeel_Y2K.cpp
│   │   ├── ChromeKnob.h             # Хромированная крутилка
│   │   ├── ChromeKnob.cpp
│   │   ├── NeonButton.h             # Кнопка с неоновым свечением
│   │   ├── NeonButton.cpp
│   │   ├── LevelMeter.h             # VU/Peak метер
│   │   ├── LevelMeter.cpp
│   │   ├── WaveformDisplay.h        # Осциллограф
│   │   ├── WaveformDisplay.cpp
│   │   └── HeaderPanel.h            # Заголовок с логотипом
│   │
│   └── Utils/
│       ├── Constants.h              # Константы (цвета, размеры)
│       └── Helpers.h                # Вспомогательные функции
│
├── Resources/
│   ├── Fonts/
│   │   └── y2k_font.ttf            # Шрифт в стиле Y2K
│   └── Images/
│       ├── background.png           # Фоновая текстура
│       ├── knob_film.png           # Плёнка для крутилки
│       └── logo.png                # Логотип
│
├── Presets/
│   └── Factory/
│       ├── Init.xml
│       ├── Gentle Warmth.xml
│       ├── Hyperflip Starter.xml
│       └── ...
│
├── docs/
│   ├── CONCEPT.md
│   ├── ROADMAP.md
│   ├── TECHNICAL_SPEC.md
│   └── UI_DESIGN.md
│
└── README.md
```

---

## 🔊 DSP-архитектура

### Сигнальная цепь

```
Input L/R
    │
    ▼
┌─────────────────┐
│   Input Gain    │  ← Drive parameter (0..+48 dB)
│   (linear)      │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   Upsample      │  ← 1x, 2x, 4x, 8x
│   (polyphase)   │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   Pre-Filter    │  ← Лёгкий high-shelf для контроля
│   (optional)    │     высоких перед клиппингом
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│    CLIPPER      │  ← Основная обработка
│   (per-sample)  │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Post-Filter    │  ← DC blocker + 
│                 │     anti-aliasing (если нужно)
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   Downsample    │  ← Возврат к исходному sample rate
│   (polyphase)   │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│  Output Gain    │  ← Ceiling + Output параметры
│                 │
└────────┬────────┘
         │
         ▼
┌─────────────────┐
│   Dry/Wet Mix   │  ← Mix parameter (0..100%)
│                 │
└────────┬────────┘
         │
         ▼
Output L/R
```

### Алгоритмы клиппинга

#### 1. Hard Clip
```cpp
float hardClip(float x, float threshold) {
    return std::clamp(x, -threshold, threshold);
}
```
- Жёсткое ограничение
- Максимум гармоник (нечётные)
- Самый "громкий" режим

#### 2. Soft Clip (tanh)
```cpp
float softClip(float x, float drive) {
    return std::tanh(x * drive);
}
```
- Плавное насыщение
- Музыкальный характер
- Хороший баланс громкости и качества

#### 3. Tube (асимметричный)
```cpp
float tubeClip(float x, float drive) {
    float shaped = x / (1.0f + std::abs(x * drive));
    // Добавляем асимметрию для чётных гармоник
    if (x > 0) shaped *= 1.1f;
    return shaped;
}
```
- Имитация лампового насыщения
- Чётные + нечётные гармоники
- Тёплый характер

#### 4. Tape
```cpp
float tapeClip(float x, float drive) {
    float driven = x * drive;
    if (std::abs(driven) < 1.0f) {
        return std::sin(driven * M_PI * 0.5f);
    }
    return (driven > 0) ? 1.0f : -1.0f;
}
```
- Мягкая компрессия
- Характер магнитной ленты
- Приятный "винтажный" звук

#### 5. Crush (bit reduction)
```cpp
float crushClip(float x, float bits) {
    float levels = std::pow(2.0f, bits);
    return std::round(x * levels) / levels;
}
```
- Квантование амплитуды
- Lo-fi эффект
- Грязный цифровой характер

#### 6. Fold (wave folding)
```cpp
float foldClip(float x, float threshold) {
    while (std::abs(x) > threshold) {
        if (x > threshold) x = 2.0f * threshold - x;
        else if (x < -threshold) x = -2.0f * threshold - x;
    }
    return x;
}
```
- Сворачивание волны
- Сложные гармоники
- Самый агрессивный и "безумный" режим

### Oversampling

Используем `juce::dsp::Oversampling`:

```cpp
// Инициализация
juce::dsp::Oversampling<float> oversampler(
    2,                              // channels
    3,                              // order (2^3 = 8x max)
    juce::dsp::Oversampling<float>::filterHalfBandPolyphaseIIR,
    true                            // isMaximumQuality
);

// В prepareToPlay()
oversampler.initProcessing(samplesPerBlock);

// В processBlock()
auto oversampledBlock = oversampler.processSamplesUp(inputBlock);
// ... обработка ...
oversampler.processSamplesDown(outputBlock);
```

Режимы:
- **1x** — без oversampling (низкий CPU, больше aliasing)
- **2x** — `order = 1`
- **4x** — `order = 2` (рекомендуется)
- **8x** — `order = 3` (максимальное качество)

---

## ⚙️ Параметры плагина

### AudioProcessorValueTreeState Parameters

```cpp
// Parameters.h

namespace ParamIDs {
    inline constexpr auto drive     = "drive";
    inline constexpr auto ceiling   = "ceiling";
    inline constexpr auto mix       = "mix";
    inline constexpr auto output    = "output";
    inline constexpr auto clipMode  = "clipMode";
    inline constexpr auto oversample = "oversample";
}

// Создание параметров
juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    
    // Drive: 0 to 48 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::drive, "Drive",
        juce::NormalisableRange<float>(0.0f, 48.0f, 0.1f, 0.5f),
        12.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; }
    ));
    
    // Ceiling: -12 to 0 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::ceiling, "Ceiling",
        juce::NormalisableRange<float>(-12.0f, 0.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; }
    ));
    
    // Mix: 0 to 100%
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::mix, "Mix",
        juce::NormalisableRange<float>(0.0f, 100.0f, 1.0f),
        100.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String((int)v) + "%"; }
    ));
    
    // Output: -24 to +12 dB
    params.push_back(std::make_unique<juce::AudioParameterFloat>(
        ParamIDs::output, "Output",
        juce::NormalisableRange<float>(-24.0f, 12.0f, 0.1f),
        0.0f,
        juce::String(),
        juce::AudioProcessorParameter::genericParameter,
        [](float v, int) { return juce::String(v, 1) + " dB"; }
    ));
    
    // Clip Mode: 0-5
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParamIDs::clipMode, "Clip Mode",
        juce::StringArray{"Hard", "Soft", "Tube", "Tape", "Crush", "Fold"},
        1  // Default: Soft
    ));
    
    // Oversampling: 0-3
    params.push_back(std::make_unique<juce::AudioParameterChoice>(
        ParamIDs::oversample, "Oversampling",
        juce::StringArray{"1x", "2x", "4x", "8x"},
        2  // Default: 4x
    ));
    
    return { params.begin(), params.end() };
}
```

### Таблица параметров

| ID | Название | Тип | Диапазон | Default | Описание |
|----|----------|-----|----------|---------|----------|
| `drive` | Drive | Float | 0 — 48 dB | 12 dB | Входное усиление |
| `ceiling` | Ceiling | Float | -12 — 0 dB | 0 dB | Максимальный выходной уровень |
| `mix` | Mix | Float | 0 — 100% | 100% | Dry/Wet баланс |
| `output` | Output | Float | -24 — +12 dB | 0 dB | Выходное усиление |
| `clipMode` | Clip Mode | Choice | 0-5 | 1 | Режим клиппинга |
| `oversample` | Oversampling | Choice | 0-3 | 2 | Коэффициент oversampling |

---

## 🎨 GUI-спецификация

### Размеры окна

- **Базовый размер:** 500 x 400 px
- **Минимальный:** 400 x 320 px
- **Максимальный:** 800 x 640 px
- **Соотношение:** 5:4 (фиксированное)

### Компоненты

См. отдельный документ: `UI_DESIGN.md`

---

## 🧪 Тестирование

### Unit-тесты
- Тест каждого алгоритма клиппинга
- Тест граничных значений параметров
- Тест oversampling (сравнение спектров)

### Интеграционные тесты
- Загрузка в тестовом хосте JUCE
- Сохранение/загрузка состояния
- Автоматизация параметров

### Manual тестирование в DAW
- Ableton Live 11/12
- FL Studio 20/21
- Reaper 6/7
- Logic Pro X
- Pro Tools (если AAX)

### Производительность
- CPU usage < 5% на типичном процессоре (i5/Ryzen 5) при 4x oversampling
- Латентность документирована для каждого режима oversampling
- Без утечек памяти

---

## 📝 Coding Guidelines

### Naming Conventions
- **Classes:** `PascalCase` — `ChromeKnob`, `LevelMeter`
- **Functions:** `camelCase` — `processBlock()`, `getParameterValue()`
- **Variables:** `camelCase` — `sampleRate`, `numChannels`
- **Constants:** `SCREAMING_SNAKE_CASE` или `kPascalCase` — `MAX_DRIVE_DB`, `kDefaultMix`
- **Parameters:** `camelCase` — `drive`, `clipMode`

### Code Style
- Отступы: 4 пробела
- Фигурные скобки: на новой строке для функций, на той же для if/for
- Комментарии: на английском
- Максимальная длина строки: 120 символов

### Пример

```cpp
class Clipper
{
public:
    Clipper();
    ~Clipper() = default;
    
    void prepare(double sampleRate, int samplesPerBlock);
    void process(juce::AudioBuffer<float>& buffer);
    void setMode(ClipMode mode);
    
private:
    float processSample(float input);
    
    ClipMode currentMode = ClipMode::Soft;
    float threshold = 1.0f;
    double sampleRate = 44100.0;
};
```

---

## 🔗 Зависимости

### JUCE модули
- `juce_audio_basics`
- `juce_audio_devices`
- `juce_audio_formats`
- `juce_audio_plugin_client`
- `juce_audio_processors`
- `juce_audio_utils`
- `juce_core`
- `juce_data_structures`
- `juce_dsp` — для Oversampling
- `juce_events`
- `juce_graphics`
- `juce_gui_basics`
- `juce_gui_extra`

### Внешние библиотеки
Пока не планируются. Всё на чистом JUCE.

---

*Документ создан: 2026-01-13*
