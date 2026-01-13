# CLIPZ2K — Waveform Display (Осциллограф)

## 🎯 Задача

Реализовать компонент визуализации аудио-сигнала в реальном времени в ASCII-стиле, соответствующем общей эстетике плагина (японский веб 2000-х).

---

## 📐 Спецификация

### Расположение в интерфейсе

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ ★·.·´¯`·.·★ C L I P Z 2 K ★·.·´¯`·.·★                          ┃
┃─────────────────────────────────────────────────────────────────┃
┃  ┌─ INPUT ─────────────────────────────────────────────────┐   ┃
┃  │ ░░░░░▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓█████████████████ │   ┃
┃  └─────────────────────────────────────────────────────────┘   ┃
┃  ┌─ OUTPUT ────────────────────────────────────────────────┐   ┃
┃  │ ░░░░░░░░░░▒▒▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓████████████████ │   ┃
┃  └─────────────────────────────────────────────────────────┘   ┃
┃                                                                 ┃
┃     [KNOBS: DRIVE, CEILING, MIX, OUTPUT]                       ┃
┃                                                                 ┃
┃     [MODE BUTTONS: HARD, SOFT, TUBE, TAPE, CRUSH, FOLD]        ┃
┃                                                                 ┃
┃  ┌─ OVERSAMPLE ─┐  ┌─ WAVEFORM ─────────────────────────┐      ┃  <-- ЗДЕСЬ
┃  │[1x][2x]      │  │    /\    /\        /\              │      ┃
┃  │[4x][8x]      │  │   /  \  /  \      /  \    /\       │      ┃
┃  │  (≧◡≦) ♪    │  │──/────\/────\────/────\──/──\──────│      ┃
┃  └──────────────┘  │               \    \  \/           │      ┃
┃                    │                \                   │      ┃
┃                    └────────────────────────────────────┘      ┃
┃─────────────────────────────────────────────────────────────────┃
┃  v1.0.0 ★ FREE ★                                 (◕‿◕✿)       ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Размеры
- **Ширина:** ~280-300 px
- **Высота:** ~70-80 px
- **Расположение:** справа от кнопок Oversample, внизу окна

---

## 🎨 Визуальный стиль

### ASCII-рамка

```
┌─ WAVEFORM ──────────────────────────────┐
│                                          │
│         (визуализация волны)             │
│                                          │
└──────────────────────────────────────────┘
```

### Цвета (из Constants.h)

```cpp
// Основная линия волны
Colours::sakuraPink   // #FF6B9D — розовый

// Центральная линия (zero-crossing)
Colours::border       // #444455 — серый, пунктирный

// Клиппинг (когда сигнал срезается)
Colours::levelClip    // #CC3333 — красный

// Фон
Colours::bgDark       // #1A1A1F — тёмный

// Рамка
Colours::border       // #444455
```

### Особенности отображения

1. **Центральная линия** — пунктирная, показывает нулевой уровень
2. **Волна** — линия sakuraPink, толщина 1.5px
3. **Клиппинг** — участки, где сигнал обрезается, подсвечиваются красным
4. **Обновление** — 30 FPS (синхронно с метрами)

---

## 🔧 Техническая реализация

### Класс WaveformDisplay

```cpp
// Source/GUI/WaveformDisplay.h

#pragma once
#include <JuceHeader.h>
#include "../Utils/Constants.h"

namespace CLIPZ2K {

class WaveformDisplay : public juce::Component
{
public:
    WaveformDisplay();
    ~WaveformDisplay() override = default;
    
    //==========================================================================
    void paint(juce::Graphics& g) override;
    void resized() override;
    
    //==========================================================================
    // Вызывается из processBlock для добавления семплов
    void pushBuffer(const juce::AudioBuffer<float>& buffer);
    
    // Вызывается из timerCallback для обновления отображения
    void update();
    
private:
    //==========================================================================
    void drawFrame(juce::Graphics& g, juce::Rectangle<int> bounds);
    void drawCenterLine(juce::Graphics& g, juce::Rectangle<float> bounds);
    void drawWaveform(juce::Graphics& g, juce::Rectangle<float> bounds);
    
    //==========================================================================
    // Кольцевой буфер для хранения семплов
    static constexpr int bufferSize = 2048;
    std::array<float, bufferSize> circularBuffer{};
    std::atomic<int> writePosition { 0 };
    
    // Буфер для отображения (копируется из кольцевого)
    static constexpr int displaySamples = 256;
    std::array<float, displaySamples> displayBuffer{};
    
    // Флаг клиппинга
    bool isClipping = false;
    
    //==========================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(WaveformDisplay)
};

} // namespace CLIPZ2K
```

### Реализация (.cpp)

```cpp
// Source/GUI/WaveformDisplay.cpp

#include "WaveformDisplay.h"

namespace CLIPZ2K {

WaveformDisplay::WaveformDisplay()
{
    circularBuffer.fill(0.0f);
    displayBuffer.fill(0.0f);
}

//==============================================================================
void WaveformDisplay::pushBuffer(const juce::AudioBuffer<float>& buffer)
{
    // Берём левый канал (или моно)
    const float* channelData = buffer.getReadPointer(0);
    const int numSamples = buffer.getNumSamples();
    
    // Проверяем клиппинг
    isClipping = false;
    
    for (int i = 0; i < numSamples; ++i)
    {
        float sample = channelData[i];
        
        // Записываем в кольцевой буфер
        int pos = writePosition.load();
        circularBuffer[pos] = sample;
        writePosition.store((pos + 1) % bufferSize);
        
        // Проверяем клиппинг
        if (std::abs(sample) >= 0.99f)
            isClipping = true;
    }
}

//==============================================================================
void WaveformDisplay::update()
{
    // Копируем последние displaySamples из кольцевого буфера
    int readPos = (writePosition.load() - displaySamples + bufferSize) % bufferSize;
    
    for (int i = 0; i < displaySamples; ++i)
    {
        displayBuffer[i] = circularBuffer[(readPos + i) % bufferSize];
    }
}

//==============================================================================
void WaveformDisplay::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    
    drawFrame(g, bounds);
    
    auto innerBounds = bounds.reduced(4).toFloat();
    
    // Фон
    g.setColour(Colours::bgDark);
    g.fillRect(innerBounds);
    
    drawCenterLine(g, innerBounds);
    drawWaveform(g, innerBounds);
}

//==============================================================================
void WaveformDisplay::drawFrame(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    // ASCII-рамка
    g.setColour(Colours::border);
    g.drawRect(bounds);
    
    // Лейбл
    g.setColour(Colours::bgDark);
    g.fillRect(bounds.getX() + 4, bounds.getY() - 2, 75, 5);
    
    g.setColour(Colours::creamWhite);
    g.setFont(10.0f);
    
    juce::String label = juce::CharPointer_UTF8("─ WAVEFORM ─");
    g.drawText(label, bounds.getX() + 4, bounds.getY() - 6, 80, 12,
               juce::Justification::left);
}

//==============================================================================
void WaveformDisplay::drawCenterLine(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    g.setColour(Colours::border);
    
    float y = bounds.getCentreY();
    
    // Пунктирная линия
    for (float x = bounds.getX(); x < bounds.getRight(); x += 6.0f)
    {
        g.drawLine(x, y, juce::jmin(x + 3.0f, bounds.getRight()), y, 1.0f);
    }
}

//==============================================================================
void WaveformDisplay::drawWaveform(juce::Graphics& g, juce::Rectangle<float> bounds)
{
    if (displayBuffer[0] == 0.0f && displayBuffer[displaySamples - 1] == 0.0f)
        return;  // Нет сигнала
    
    juce::Path wavePath;
    
    float xStep = bounds.getWidth() / static_cast<float>(displaySamples - 1);
    float centreY = bounds.getCentreY();
    float amplitude = bounds.getHeight() * 0.45f;
    
    wavePath.startNewSubPath(bounds.getX(), centreY);
    
    for (int i = 0; i < displaySamples; ++i)
    {
        float sample = displayBuffer[i];
        float x = bounds.getX() + i * xStep;
        float y = centreY - sample * amplitude;
        
        // Ограничиваем в пределах bounds
        y = juce::jlimit(bounds.getY() + 2, bounds.getBottom() - 2, y);
        
        if (i == 0)
            wavePath.startNewSubPath(x, y);
        else
            wavePath.lineTo(x, y);
    }
    
    // Цвет в зависимости от клиппинга
    g.setColour(isClipping ? Colours::levelClip : Colours::sakuraPink);
    g.strokePath(wavePath, juce::PathStrokeType(1.5f));
}

//==============================================================================
void WaveformDisplay::resized()
{
    // Ничего особенного
}

} // namespace CLIPZ2K
```

---

## 🔗 Интеграция

### 1. Добавить в PluginProcessor

```cpp
// PluginProcessor.h
#include "GUI/WaveformDisplay.h"

class CLIPZ2KAudioProcessor : public juce::AudioProcessor
{
public:
    // ...
    
    // Для доступа из Editor
    const juce::AudioBuffer<float>& getWaveformBuffer() const { return waveformBuffer; }
    
private:
    juce::AudioBuffer<float> waveformBuffer;  // Буфер для визуализации
};

// PluginProcessor.cpp — в processBlock()
void CLIPZ2KAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, ...)
{
    // ... существующая обработка ...
    
    // Копируем для waveform (после обработки)
    waveformBuffer.makeCopyOf(buffer);
}
```

### 2. Добавить в PluginEditor

```cpp
// PluginEditor.h
#include "GUI/WaveformDisplay.h"

class CLIPZ2KAudioProcessorEditor : public juce::AudioProcessorEditor, public juce::Timer
{
private:
    CLIPZ2K::WaveformDisplay waveformDisplay;
    // ...
};

// PluginEditor.cpp — конструктор
CLIPZ2KAudioProcessorEditor::CLIPZ2KAudioProcessorEditor(...)
{
    // ...
    addAndMakeVisible(waveformDisplay);
}

// PluginEditor.cpp — timerCallback()
void CLIPZ2KAudioProcessorEditor::timerCallback()
{
    // ... существующий код метров ...
    
    // Обновляем waveform
    waveformDisplay.pushBuffer(audioProcessor.getWaveformBuffer());
    waveformDisplay.update();
    
    repaint();
}

// PluginEditor.cpp — resized()
void CLIPZ2KAudioProcessorEditor::resized()
{
    // ... существующий layout ...
    
    // Waveform справа от oversample кнопок
    auto waveformBounds = bounds.removeFromTop(80);
    waveformBounds.removeFromLeft(170);  // После oversample кнопок
    waveformBounds.reduce(5, 5);
    waveformDisplay.setBounds(waveformBounds);
}
```

---

## 📝 Чеклист реализации

- [ ] Создать `Source/GUI/WaveformDisplay.h`
- [ ] Создать `Source/GUI/WaveformDisplay.cpp`
- [ ] Добавить буфер `waveformBuffer` в `PluginProcessor`
- [ ] Копировать данные в `waveformBuffer` после обработки
- [ ] Добавить `WaveformDisplay` компонент в `PluginEditor`
- [ ] Интегрировать в `timerCallback()` для обновления
- [ ] Настроить layout в `resized()`
- [ ] Добавить файлы в `CMakeLists.txt`
- [ ] Протестировать отображение

---

## 🎨 Дополнительные идеи (опционально)

### 1. Показ до/после клиппинга
Две линии разных цветов — исходный сигнал и обработанный.

### 2. Гистограмма вместо волны
ASCII-стиль bars: `▁▂▃▄▅▆▇█`

### 3. Freeze кнопка
Заморозить отображение для анализа.

### 4. Zoom
Масштабирование по времени.

---

*Документ создан: 2026-01-13*
