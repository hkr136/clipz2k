# CLIPZ2K — Дизайн интерфейса (UI Design)

## 🎨 Визуальная концепция

### Эстетика: Японский веб 2000-х / Otaku Y2K

Вдохновение:
- **Японские веб-сайты 2000-х** — перегруженные, "всратые", с кучей декора
- **ASCII/Shift-JIS арт** — текстовые рисунки, рамки, узоры
- **Каомодзи** — японские текстовые эмоции (◕‿◕), (╯°□°)╯, ★~(◡‿◡✿)
- **Аниме-эстетика ранних 2000-х** — милое + хаотичное
- **Веб 1.0 / GeoCities** — мигающий текст, тайловые фоны, рамки
- **Visual Kei / J-Rock сайты** — декоративный хаос

### Настроение плагина

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃  ★ ГРОМКО ★ МИЛО ★ ХАОТИЧНО ★ НОСТАЛЬГИЧНО ★ ВСРАТО ★  ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Ключевые элементы

- **Каомодзи везде:** (◕‿◕✿) (≧◡≦) ★ ☆ ♪ ♫ ◆ ◇ 
- **ASCII-рамки и декор:** ═══ ─── ★·.·´¯`·.·★ ─═══─
- **Пиксельный/bitmap стиль:** чёткие края, без anti-aliasing
- **Тайловые паттерны на фоне:** звёздочки, сердечки, точки
- **Контрастные, но не неоновые цвета:** пастельные + яркие акценты

---

## 🎨 Цветовая палитра

### Концепция цветов

Вдохновение: японские веб-сайты 2000-х, аниме-форумы, Visual Kei.
Цвета должны быть **контрастными**, но **не кислотно-неоновыми**.
Допускается "грязноватость" и приглушённость.

### Основные цвета

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃                                                            ┃
┃  ██████  SAKURA PINK (Основной акцент)                    ┃
┃  #FF6B9D  rgb(255, 107, 157)                              ┃
┃  Использование: активные элементы, выделение, кнопки      ┃
┃                                                            ┃
┃  ██████  SKY BLUE (Вторичный акцент)                      ┃
┃  #7EB5FF  rgb(126, 181, 255)                              ┃
┃  Использование: ссылки, hover, вторичные элементы         ┃
┃                                                            ┃
┃  ██████  CREAM WHITE (Текст, светлые элементы)            ┃
┃  #FFFEF0  rgb(255, 254, 240)                              ┃
┃  Использование: основной текст, светлые рамки             ┃
┃                                                            ┃
┃  ██████  SOFT LAVENDER (Декор)                            ┃
┃  #C4A7FF  rgb(196, 167, 255)                              ┃
┃  Использование: декоративные элементы, звёздочки          ┃
┃                                                            ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Фоновые цвета

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃                                                            ┃
┃  ██████  DARK BG (Основной фон — тёмная тема)             ┃
┃  #1A1A1F  rgb(26, 26, 31)                                 ┃
┃                                                            ┃
┃  ██████  PANEL BG (Панели, карточки)                      ┃
┃  #252530  rgb(37, 37, 48)                                 ┃
┃                                                            ┃
┃  ══════════════ ИЛИ СВЕТЛАЯ ТЕМА ══════════════          ┃
┃                                                            ┃
┃  ██████  LIGHT BG (Основной фон — светлая тема)           ┃
┃  #F5F0FF  rgb(245, 240, 255)                              ┃
┃                                                            ┃
┃  ██████  LIGHT PANEL (Панели светлые)                     ┃
┃  #FFFFFF  rgb(255, 255, 255)                              ┃
┃                                                            ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Дополнительные цвета

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃                                                            ┃
┃  ██████  BLOOD RED (Клиппинг, перегруз, предупреждения)   ┃
┃  #CC3333  rgb(204, 51, 51)                                ┃
┃                                                            ┃
┃  ██████  SOFT GREEN (OK, нормальный уровень)              ┃
┃  #7FCC7F  rgb(127, 204, 127)                              ┃
┃                                                            ┃
┃  ██████  WARM YELLOW (Предупреждение, средний уровень)    ┃
┃  #CCCC66  rgb(204, 204, 102)                              ┃
┃                                                            ┃
┃  ██████  MUTED GRAY (Неактивные элементы)                 ┃
┃  #666677  rgb(102, 102, 119)                              ┃
┃                                                            ┃
┃  ██████  BORDER GRAY (Рамки, разделители)                 ┃
┃  #444455  rgb(68, 68, 85)                                 ┃
┃                                                            ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Константы в коде

```cpp
// Constants.h
namespace Colours_Y2K {
    // ═══════════ Акценты ═══════════
    const juce::Colour sakuraPink   = juce::Colour(0xFFFF6B9D);
    const juce::Colour skyBlue      = juce::Colour(0xFF7EB5FF);
    const juce::Colour lavender     = juce::Colour(0xFFC4A7FF);
    const juce::Colour creamWhite   = juce::Colour(0xFFFFFEF0);
    
    // ═══════════ Фоны (тёмная тема) ═══════════
    const juce::Colour bgDark       = juce::Colour(0xFF1A1A1F);
    const juce::Colour bgPanel      = juce::Colour(0xFF252530);
    
    // ═══════════ Фоны (светлая тема) ═══════════
    const juce::Colour bgLight      = juce::Colour(0xFFF5F0FF);
    const juce::Colour bgLightPanel = juce::Colour(0xFFFFFFFF);
    
    // ═══════════ Статусы ═══════════
    const juce::Colour levelOk      = juce::Colour(0xFF7FCC7F);
    const juce::Colour levelWarn    = juce::Colour(0xFFCCCC66);
    const juce::Colour levelClip    = juce::Colour(0xFFCC3333);
    
    // ═══════════ UI элементы ═══════════
    const juce::Colour textMuted    = juce::Colour(0xFF666677);
    const juce::Colour border       = juce::Colour(0xFF444455);
}
```

---

## 📐 Макет интерфейса

### Общая структура (500 x 420 px)

```
┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓
┃ ·˚ ༘ ⋆｡˚ ★·.·´¯`·.·★ C L I P Z 2 K ★·.·´¯`·.·★ ˚｡⋆ ༘˚·       ┃
┃─────────────────────────────────────────────────────────────────┃
┃                                                                 ┃
┃  ┌─ INPUT ──────────────────────────────────────────────────┐  ┃
┃  │ ░░░░░░░░░▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓█████████████ │  ┃
┃  └──────────────────────────────────────────────── -3.2dB ─┘  ┃
┃  ┌─ OUTPUT ─────────────────────────────────────────────────┐  ┃
┃  │ ░░░░░░░░░░░░░▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓████████ │  ┃
┃  └──────────────────────────────────────────────── +0.0dB ─┘  ┃
┃                                                                 ┃
┃─═══════════════════════════════════════════════════════════════─┃
┃                                                                 ┃
┃     ╭───────╮    ╭───────╮    ╭───────╮    ╭───────╮           ┃
┃     │ ╱───╲ │    │ ╱───╲ │    │ ╱───╲ │    │ ╱───╲ │           ┃
┃     │││ ◈ ││|    │││ ◈ ││|    │││ ◈ ││|    │││ ◈ ││|           ┃
┃     │ ╲───╱ │    │ ╲───╱ │    │ ╲───╱ │    │ ╲───╱ │           ┃
┃     ╰───────╯    ╰───────╯    ╰───────╯    ╰───────╯           ┃
┃     ☆ DRIVE ☆   ☆ CEILING ☆    ☆ MIX ☆    ☆ OUTPUT ☆          ┃
┃      +12 dB       0.0 dB       100 %        0.0 dB             ┃
┃                                                                 ┃
┃─═══════════════════════════════════════════════════════════════─┃
┃                                                                 ┃
┃  ┌────────────────────────────────────────────────────────┐    ┃
┃  │ ♪ MODE: [HARD][SOFT][TUBE][TAPE][CRUSH][FOLD] (◕‿◕✿)  │    ┃
┃  └────────────────────────────────────────────────────────┘    ┃
┃                                                                 ┃
┃  ┌─ OVERSAMPLE ─┐  ┌─ WAVEFORM ─────────────────────────┐      ┃
┃  │[1x][2x]      │  │    /\    /\        /\              │      ┃
┃  │[4x][8x]      │  │   /  \  /  \      /  \    /\       │      ┃
┃  │  (≧◡≦) ♪    │  │──/────\/────\────/────\──/──\──────│      ┃
┃  └──────────────┘  │               \    \  \/           │      ┃
┃                    │                \                   │      ┃
┃                    └────────────────────────────────────┘      ┃
┃                                                                 ┃
┃─────────────────────────────────────────────────────────────────┃
┃  v1.0.0 ★ FREE ★ made with ♥                    ٩(◕‿◕｡)۶     ┃
┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛
```

### Декоративные ASCII-рамки

```
Варианты рамок:

Простая:
┌──────────────────┐
│                  │
└──────────────────┘

Двойная:
╔══════════════════╗
║                  ║
╚══════════════════╝

Жирная:
┏━━━━━━━━━━━━━━━━━━┓
┃                  ┃
┗━━━━━━━━━━━━━━━━━━┛

Декоративная:
☆═══════════════════════════════════════☆
│                                        │
☆═══════════════════════════════════════☆

Скруглённая:
╭──────────────────╮
│                  │
╰──────────────────╯
```

### Сетка

- **Отступы от краёв:** 12px
- **Расстояние между элементами:** 8px
- **Рамки:** 1px, с ASCII-символами

---

## 🎛️ Компоненты

### 1. Header (Заголовок)

```
·˚ ༘ ⋆｡˚ ★·.·´¯`·.·★ C L I P Z 2 K ★·.·´¯`·.·★ ˚｡⋆ ༘˚·
```

**Характеристики:**
- Высота: 50px
- Шрифт: пиксельный или bitmap-стиль, ~20px
- Текст: с разрядкой букв (letter-spacing: 4px)
- Декор: звёздочки ★ ☆, точки ·, декоративные символы ˚ ༘ ⋆

**Варианты заголовка:**
```
★·.·´¯`·.·★ CLIPZ2K ★·.·´¯`·.·★
☆.。.:*・°☆ CLIPZ2K ☆°・*:.。.☆
═══════★ CLIPZ2K ★═══════
♪♫•*¨*•.¸¸♫ CLIPZ2K ♫¸¸.•*¨*•♫♪
```

**Реализация:**
```cpp
void HeaderPanel::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds();
    
    // Фон с тайловым паттерном (опционально)
    // drawTiledBackground(g, bounds);
    
    // Основной текст
    g.setColour(Colours_Y2K::sakuraPink);
    g.setFont(getPixelFont().withHeight(20.0f));
    
    juce::String title = juce::CharPointer_UTF8(
        "★·.·´¯`·.·★ C L I P Z 2 K ★·.·´¯`·.·★"
    );
    
    g.drawText(title, bounds, juce::Justification::centred);
    
    // Декоративная линия снизу
    g.setColour(Colours_Y2K::border);
    g.drawLine(10, bounds.getBottom() - 5, 
               bounds.getWidth() - 10, bounds.getBottom() - 5);
}
```

---

### 2. Level Meters (Индикаторы уровня)

**Характеристики:**
- Два горизонтальных бара: INPUT и OUTPUT
- Стиль: ASCII-блоки ░▒▓█ (как в старых программах)
- Рамка: ASCII box-drawing символы
- Цвета: приглушённые, не неоновые

**ASCII-схема:**
```
┌─ INPUT ──────────────────────────────────────────────┐
│ ░░░░░▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓█████████████ │ -3.2dB
└──────────────────────────────────────────────────────┘

┌─ OUTPUT ─────────────────────────────────────────────┐
│ ░░░░░░░░░░▒▒▒▒▒▒▒▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓▓████████████ │ +0.0dB
└──────────────────────────────────────────────────────┘
```

**Символы для уровня:**
```
░ — низкий уровень (safe)
▒ — средний уровень 
▓ — высокий уровень
█ — пиковый уровень / клиппинг
```

**Реализация:**
```cpp
class LevelMeter : public juce::Component, public juce::Timer
{
public:
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().reduced(2);
        
        // ASCII-рамка
        g.setColour(Colours_Y2K::border);
        g.drawRect(bounds);
        
        // Лейбл
        g.setColour(Colours_Y2K::creamWhite);
        g.setFont(10.0f);
        g.drawText(label + " ─", bounds.getX() + 4, bounds.getY() - 10, 
                   60, 10, juce::Justification::left);
        
        // Отрисовка уровня ASCII-блоками
        auto meterBounds = bounds.reduced(4);
        int totalBlocks = 40;
        int filledBlocks = (int)(levelNormalized * totalBlocks);
        
        juce::String meterStr;
        for (int i = 0; i < totalBlocks; ++i)
        {
            if (i >= filledBlocks) 
                meterStr += " ";
            else if (i < totalBlocks * 0.5f)
                meterStr += juce::CharPointer_UTF8("░");
            else if (i < totalBlocks * 0.75f)
                meterStr += juce::CharPointer_UTF8("▒");
            else if (i < totalBlocks * 0.9f)
                meterStr += juce::CharPointer_UTF8("▓");
            else
                meterStr += juce::CharPointer_UTF8("█");
        }
        
        // Цвет в зависимости от уровня
        if (levelNormalized > 0.95f)
            g.setColour(Colours_Y2K::levelClip);
        else if (levelNormalized > 0.75f)
            g.setColour(Colours_Y2K::levelWarn);
        else
            g.setColour(Colours_Y2K::levelOk);
            
        g.setFont(getMonoFont().withHeight(14.0f));
        g.drawText(meterStr, meterBounds, juce::Justification::left);
        
        // Значение dB справа
        g.setColour(Colours_Y2K::creamWhite);
        g.drawText(juce::String(levelDb, 1) + "dB", 
                   meterBounds, juce::Justification::right);
    }
    
private:
    juce::String label = "INPUT";
    float levelNormalized = 0.0f;
    float levelDb = -60.0f;
};
```

---

### 3. Knobs (Крутилки) — ASCII-стиль

**Характеристики:**
- Размер: 70x90 px (включая label и значение)
- Стиль: простой, с ASCII-рамкой
- Диапазон вращения: 270° (от 7 часов до 5 часов)
- При hover: подсветка рамки

**Визуальная структура:**
```
    ╭───────╮
    │ ╱───╲ │
    │││ ◈ ││|     ← Указатель позиции
    │ ╲───╱ │
    ╰───────╯
    ☆ DRIVE ☆
     +12 dB
```

**Варианты отображения крутилки:**
```
Минималистичный:          ASCII-арт:              Квадратный:
    ╭─────╮               .---.                   ┌───────┐
    │  │  │              /  │  \                  │   │   │
    │  ◉  │             |   ◉   |                 │   ◈   │
    │     │              \     /                  │       │
    ╰─────╯               '---'                   └───────┘
```

**Индикаторы позиции:**
```
◈ — центр с указателем
◉ — простой центр
│ — линия-указатель
• — точка
```

**Реализация:**
```cpp
class AsciiKnob : public juce::Slider
{
public:
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds();
        auto knobArea = bounds.removeFromTop(60).reduced(5);
        auto labelArea = bounds.removeFromTop(16);
        auto valueArea = bounds;
        
        // ═══ Рамка крутилки ═══
        g.setColour(isMouseOver() ? Colours_Y2K::sakuraPink : Colours_Y2K::border);
        
        // Рисуем ASCII-подобную рамку
        g.drawRoundedRectangle(knobArea.toFloat(), 4.0f, 1.5f);
        
        // ═══ Круг внутри ═══
        auto innerCircle = knobArea.reduced(8).toFloat();
        g.setColour(Colours_Y2K::bgPanel);
        g.fillEllipse(innerCircle);
        g.setColour(Colours_Y2K::border);
        g.drawEllipse(innerCircle, 1.0f);
        
        // ═══ Указатель ═══
        auto centre = innerCircle.getCentre();
        float radius = innerCircle.getWidth() / 2 - 4;
        float angle = juce::jmap((float)getValue(), 
                                 (float)getMinimum(), (float)getMaximum(),
                                 -2.356f, 2.356f);  // -135° to +135°
        
        juce::Point<float> pointerEnd(
            centre.x + std::sin(angle) * radius,
            centre.y - std::cos(angle) * radius
        );
        
        g.setColour(Colours_Y2K::sakuraPink);
        g.drawLine(centre.x, centre.y, pointerEnd.x, pointerEnd.y, 2.0f);
        
        // Центральная точка
        g.fillEllipse(centre.x - 3, centre.y - 3, 6, 6);
        
        // ═══ Лейбл с декором ═══
        g.setColour(Colours_Y2K::lavender);
        g.setFont(11.0f);
        juce::String labelText = juce::CharPointer_UTF8("☆ ") 
                                + getName() 
                                + juce::CharPointer_UTF8(" ☆");
        g.drawText(labelText, labelArea, juce::Justification::centred);
        
        // ═══ Значение ═══
        g.setColour(Colours_Y2K::creamWhite);
        g.setFont(12.0f);
        g.drawText(getTextFromValue(getValue()), valueArea, 
                   juce::Justification::centred);
    }
};
```

---

### 4. Mode Buttons (Кнопки режимов)

**Характеристики:**
- 6 кнопок в ряд: HARD, SOFT, TUBE, TAPE, CRUSH, FOLD
- Размер каждой: ~60x26 px
- Только одна активна (radio buttons)
- Стиль: ASCII-рамки, квадратные скобки

**Состояния:**
```
НЕАКТИВНАЯ:          АКТИВНАЯ:            HOVER:
 [SOFT]              【SOFT】              「SOFT」
  ^                    ^                    ^
  Обычные             Японские             Японские
  скобки              скобки               кавычки
```

**Варианты оформления кнопок:**
```
Стиль 1 (скобки):     [HARD] [SOFT] [TUBE]
Стиль 2 (японский):   「HARD」「SOFT」「TUBE」  
Стиль 3 (активная):   【SOFT】
Стиль 4 (звёзды):     ★HARD★  ☆SOFT☆
```

**Секция режимов целиком:**
```
┌────────────────────────────────────────────────────────┐
│ ♪ MODE: [HARD]【SOFT】[TUBE][TAPE][CRUSH][FOLD] (◕‿◕✿) │
└────────────────────────────────────────────────────────┘
```

**Реализация:**
```cpp
class AsciiModeButton : public juce::TextButton
{
public:
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().reduced(2);
        
        bool isActive = getToggleState();
        bool isHover = isMouseOver();
        
        juce::String text = getButtonText();
        juce::String displayText;
        
        if (isActive)
        {
            // Активная — японские скобки【】
            displayText = juce::CharPointer_UTF8("【") + text + juce::CharPointer_UTF8("】");
            g.setColour(Colours_Y2K::sakuraPink);
        }
        else if (isHover)
        {
            // Hover — японские кавычки「」
            displayText = juce::CharPointer_UTF8("「") + text + juce::CharPointer_UTF8("」");
            g.setColour(Colours_Y2K::skyBlue);
        }
        else
        {
            // Обычная — квадратные скобки []
            displayText = "[" + text + "]";
            g.setColour(Colours_Y2K::textMuted);
        }
        
        g.setFont(11.0f);
        g.drawText(displayText, bounds, juce::Justification::centred);
    }
};
```

---

### 5. Oversample Selector

**Характеристики:**
- 4 кнопки: 1x, 2x, 4x, 8x
- Компактный размер в рамке
- Стиль: ASCII-рамка с каомодзи

**Визуальная структура:**
```
┌─ OVERSAMPLE ─┐
│[1x][2x]      │
│[4x][8x]      │
│  (≧◡≦) ♪    │
└──────────────┘
```

**Варианты кнопок:**
```
Неактивная: [2x]
Активная:   【4x】
Hover:      「8x」
```

---

### 6. Waveform Display (Осциллограф)

**Характеристики:**
- Размер: ~250x60 px
- Показывает текущую волну после клиппинга
- ASCII-стиль отображения
- Рамка с лейблом

**Визуальная структура:**
```
┌─ WAVEFORM ──────────────────────────────┐
│                                          │
│    /\    /\        /\                    │
│   /  \  /  \      /  \    /\             │
│──/────\/────\────/────\──/──\────────────│
│               \    \  \/                 │
│                \                         │
│                                          │
└──────────────────────────────────────────┘
```

**Реализация:**
```cpp
class WaveformDisplay : public juce::Component
{
public:
    void pushSamples(const float* samples, int numSamples)
    {
        for (int i = 0; i < numSamples; ++i)
            buffer[writePos++ % bufferSize] = samples[i];
        repaint();
    }
    
    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds();
        
        // ═══ ASCII-рамка ═══
        g.setColour(Colours_Y2K::border);
        g.drawRect(bounds);
        
        // Лейбл
        g.setColour(Colours_Y2K::creamWhite);
        g.setFont(9.0f);
        g.drawText(juce::CharPointer_UTF8("─ WAVEFORM ─"), 
                   bounds.getX() + 4, bounds.getY() - 1, 80, 10, 
                   juce::Justification::left);
        
        auto innerBounds = bounds.reduced(4).toFloat();
        
        // ═══ Фон ═══
        g.setColour(Colours_Y2K::bgDark);
        g.fillRect(innerBounds);
        
        // ═══ Центральная линия ═══
        g.setColour(Colours_Y2K::border);
        float centreY = innerBounds.getCentreY();
        
        // Пунктирная линия в ASCII-стиле
        for (float x = innerBounds.getX(); x < innerBounds.getRight(); x += 6)
        {
            g.drawLine(x, centreY, x + 3, centreY, 1.0f);
        }
        
        // ═══ Волна ═══
        juce::Path wavePath;
        float xStep = innerBounds.getWidth() / (float)displaySamples;
        
        wavePath.startNewSubPath(innerBounds.getX(), centreY);
        for (int i = 0; i < displaySamples; ++i)
        {
            float sample = buffer[(readPos + i) % bufferSize];
            float y = juce::jmap(sample, -1.0f, 1.0f, 
                                 innerBounds.getBottom() - 2, 
                                 innerBounds.getY() + 2);
            wavePath.lineTo(innerBounds.getX() + i * xStep, y);
        }
        
        g.setColour(Colours_Y2K::sakuraPink);
        g.strokePath(wavePath, juce::PathStrokeType(1.5f));
    }
    
private:
    std::array<float, 2048> buffer{};
    int writePos = 0, readPos = 0;
    static constexpr int bufferSize = 2048;
    static constexpr int displaySamples = 256;
};
```

---

### 7. Footer

**Характеристики:**
- Высота: 20px
- Содержимое: версия, статус, каомодзи
- Шрифт: мелкий

**Визуальная структура:**
```
v1.0.0 ★ FREE ★ made with ♥                    ٩(◕‿◕｡)۶
```

**Варианты footer'ов:**
```
v1.0.0 ☆ FREE ☆ ♪(´ε` )                        
★·.·´¯`·.·★ CLIPZ2K v1.0 ★·.·´¯`·.·★
(◕‿◕✿) thank you for using! ♫
```

---

## ✨ Декор и анимации

### Каомодзи для разных состояний

```cpp
namespace Kaomoji {
    // Нормальное состояние
    const char* happy     = "(◕‿◕✿)";
    const char* excited   = "(≧◡≦)";
    const char* content   = "٩(◕‿◕｡)۶";
    
    // При клиппинге / перегрузе
    const char* intense   = "(╯°□°)╯";
    const char* shocked   = "Σ(°△°|||)";
    const char* fire      = "(ノಠ益ಠ)ノ彡┻━┻";
    
    // Тихий сигнал
    const char* sleepy    = "(︶｡︶✽)";
    const char* waiting   = "(￣ω￣)";
    
    // Для кнопок / hover
    const char* sparkle   = "☆*:.｡.o(≧▽≦)o.｡.:*☆";
    const char* music     = "♪(´ε` )";
}
```

**Использование:** можно показывать разные каомодзи в зависимости от уровня сигнала или активности.

### Тайловые паттерны для фона

```cpp
void drawTiledBackground(juce::Graphics& g, juce::Rectangle<int> bounds)
{
    // Паттерн из мелких символов
    g.setColour(Colours_Y2K::border.withAlpha(0.15f));
    g.setFont(8.0f);
    
    juce::StringArray patterns = { "☆", "·", "✦", "˚", "°" };
    int patternIndex = 0;
    
    for (int y = 0; y < bounds.getHeight(); y += 16)
    {
        for (int x = 0; x < bounds.getWidth(); x += 16)
        {
            g.drawText(patterns[patternIndex % patterns.size()],
                       x, y, 16, 16, juce::Justification::centred);
            patternIndex++;
        }
    }
}
```

**Варианты паттернов:**
```
Звёзды:     ☆ · ☆ · ☆ · ☆ · ☆
Точки:      · · · · · · · · ·
Смешанный:  ☆ · ✦ · ★ · ✧ · ☆
Сердечки:   ♡ · ♥ · ♡ · ♥ · ♡
```

### Декоративные разделители

```cpp
namespace Decorators {
    const char* line1 = "─═══════════════════════════════════─";
    const char* line2 = "★·.·´¯`·.·★·.·´¯`·.·★·.·´¯`·.·★";
    const char* line3 = "☆.。.:*・°☆.。.:*・°☆.。.:*・°☆";
    const char* line4 = "───────────────────────────────────";
    const char* line5 = "═══════════════════════════════════";
}
```

### Динамический каомодзи по уровню

```cpp
juce::String getKaomojiForLevel(float level)
{
    if (level > 0.95f)
        return juce::CharPointer_UTF8("(╯°□°)╯ CLIP!");  // Клиппинг!
    else if (level > 0.8f)
        return juce::CharPointer_UTF8("(≧◡≦) ♪");        // Громко
    else if (level > 0.5f)
        return juce::CharPointer_UTF8("(◕‿◕✿)");          // Норм
    else if (level > 0.1f)
        return juce::CharPointer_UTF8("(￣ω￣)");          // Тихо
    else
        return juce::CharPointer_UTF8("(︶｡︶✽) zzz");    // Очень тихо
}
```

### Анимация мигания (для предупреждений)

```cpp
class BlinkingText : public juce::Component, public juce::Timer
{
public:
    void startBlinking() { startTimer(500); } // 500ms интервал
    void stopBlinking() { stopTimer(); visible = true; repaint(); }
    
    void timerCallback() override
    {
        visible = !visible;
        repaint();
    }
    
    void paint(juce::Graphics& g) override
    {
        if (visible)
        {
            g.setColour(Colours_Y2K::levelClip);
            g.setFont(12.0f);
            g.drawText(text, getLocalBounds(), juce::Justification::centred);
        }
    }
    
private:
    juce::String text = "!! CLIPPING !!";
    bool visible = true;
};
```

---

## 🔤 Типографика

### Рекомендуемые шрифты

**Для заголовка и декора:**
- **Пиксельный:** "MS Gothic", "PixelMplus", "M+ 1p"
- **Альтернатива:** "Courier New", "Consolas" (моноширинные)
- **Fallback:** любой моноширинный системный

**Для значений и лейблов:**
- **Основной:** "MS Gothic", "Meiryo", или системный sans-serif
- **Цифры:** обязательно моноширинный для выравнивания

**Для каомодзи и символов:**
- Шрифт с хорошей поддержкой Unicode
- "Noto Sans", "Arial Unicode MS"

### Размеры

| Элемент | Размер | Вес |
|---------|--------|-----|
| Заголовок | 18-20px | Regular |
| Название параметра | 11px | Regular |
| Значение параметра | 12px | Regular |
| Кнопка режима | 11px | Regular |
| Каомодзи | 12-14px | Regular |
| Footer | 9px | Regular |
| ASCII-декор | 10px | Regular |

### Важно: поддержка Unicode

Для корректного отображения каомодзи и японских скобок нужна хорошая Unicode-поддержка:

```cpp
// Загрузка шрифта с Unicode
juce::Font getUnicodeFont(float height)
{
    // Пробуем японский шрифт
    juce::Font font("MS Gothic", height, juce::Font::plain);
    
    // Fallback на системный
    if (!font.getTypefaceName().containsIgnoreCase("gothic"))
        font = juce::Font(juce::Font::getDefaultMonospacedFontName(), height, juce::Font::plain);
    
    return font;
}
```

---

## 📱 Адаптивность

### Масштабирование

Плагин поддерживает ресайз с сохранением пропорций (5:4):

```cpp
// В PluginEditor конструкторе
setResizable(true, true);
setResizeLimits(400, 320, 800, 640);
getConstrainer()->setFixedAspectRatio(5.0 / 4.0);

// В resized()
void PluginEditor::resized()
{
    float scale = getWidth() / 500.0f;  // базовая ширина 500
    
    // Масштабируем все компоненты
    header.setBounds(getScaledBounds(0, 0, 500, 60, scale));
    // ...
}
```

### HiDPI поддержка

JUCE автоматически обрабатывает HiDPI, но нужно:
- Использовать векторную графику где возможно
- Иметь ресурсы в @2x разрешении для растра
- Избегать хардкода пиксельных размеров

---

## 🖼️ Ресурсы

### Необходимые файлы

```
Resources/
├── Fonts/
│   ├── PixelMplus12-Regular.ttf    # Пиксельный японский шрифт (бесплатный)
│   └── mplus-1p-regular.ttf        # M+ 1p — хорошая Unicode поддержка
│
└── Images/
    └── (возможно не нужны — всё рисуем кодом/текстом)
```

### Бесплатные шрифты с хорошей Unicode-поддержкой

| Шрифт | Описание | Лицензия |
|-------|----------|----------|
| **PixelMplus** | Пиксельный, японские символы | Free |
| **M+ FONTS** | Качественный, полная поддержка | Free |
| **Noto Sans JP** | Google, отличная поддержка | OFL |
| **Source Han Sans** | Adobe, CJK поддержка | OFL |

### ASCII-арт символы (встроенные)

Все декоративные элементы — это Unicode-символы, не требуют картинок:

```cpp
namespace AsciiArt {
    // Рамки
    const char* cornerTL = "┌"; const char* cornerTR = "┐";
    const char* cornerBL = "└"; const char* cornerBR = "┘";
    const char* lineH = "─";    const char* lineV = "│";
    
    // Жирные рамки  
    const char* cornerTL_bold = "┏"; const char* cornerTR_bold = "┓";
    const char* cornerBL_bold = "┗"; const char* cornerBR_bold = "┛";
    const char* lineH_bold = "━";    const char* lineV_bold = "┃";
    
    // Скруглённые
    const char* cornerTL_round = "╭"; const char* cornerTR_round = "╮";
    const char* cornerBL_round = "╰"; const char* cornerBR_round = "╯";
    
    // Декор
    const char* star1 = "★"; const char* star2 = "☆";
    const char* heart1 = "♥"; const char* heart2 = "♡";
    const char* note1 = "♪"; const char* note2 = "♫";
    const char* diamond = "◇"; const char* diamondFill = "◆";
    
    // Японские скобки
    const char* bracketL = "【"; const char* bracketR = "】";
    const char* quoteL = "「";   const char* quoteR = "」";
}
```

### Встраивание шрифта в бинарник

```cpp
// В PluginEditor.cpp
void PluginEditor::initialise()
{
    // Загружаем встроенный шрифт
    auto typeface = juce::Typeface::createSystemTypefaceFor(
        BinaryData::PixelMplus12Regular_ttf,
        BinaryData::PixelMplus12Regular_ttfSize
    );
    
    pixelFont = juce::Font(typeface);
}
```

---

## 🎮 Интерактивность

### Keyboard Navigation

- **Tab** — переход между параметрами
- **Arrow Up/Down** — изменение выбранного параметра
- **Enter** — ввод точного значения (открывает текстовое поле)

### Mouse Interactions

- **Click + Drag** — изменение значения крутилки
- **Double Click** — сброс к значению по умолчанию
- **Ctrl/Cmd + Click** — fine-tune режим (медленное изменение)
- **Right Click** — контекстное меню (MIDI Learn, etc.)
- **Scroll Wheel** — изменение значения под курсором

### Touch Support (опционально)

- Увеличенные touch targets
- Поддержка multi-touch для одновременного изменения параметров

---

*Документ создан: 2026-01-13*
