# ★·.·´¯`·.·★ CLIPZ2K ★·.·´¯`·.·★

> **Современный клиппер/лимитер в стиле Y2K для DariaCore, Hyperflip и экстремальной электронной музыки**

![Status](https://img.shields.io/badge/status-in%20development-yellow)
![License](https://img.shields.io/badge/license-GPLv3-blue)
![Platform](https://img.shields.io/badge/platform-Windows%20%7C%20macOS%20%7C%20Linux-lightgrey)

---

## 🎯 О проекте

**CLIPZ2K** — это бесплатный VST3/AU плагин для агрессивного, но музыкального клиппинга. 

Создан для тех, кому нужен звук, который:
- 🔊 **Закладывает уши, но не режет**
- 💥 **Взрывает динамики**
- 🎛️ **Даёт контроль над характером искажений**

### Особенности

- **6 режимов клиппинга:** Hard, Soft, Tube, Tape, Crush, Fold
- **Oversampling до 8x:** Чистый звук без aliasing
- **Y2K интерфейс:** Хром, неон, ностальгия по 2000-м
- **Низкая латентность:** Подходит для live

---

## 🎨 Скриншоты

*Coming soon...*

---

## 📥 Установка

### Скачать

*Релизы будут доступны на странице [Releases]()*

### Сборка из исходников

**Требования:**
- JUCE 7.x
- CMake 3.22+ или Projucer
- Компилятор: MSVC 2022 / Xcode 14+ / GCC 11+

```bash
# Клонирование
git clone https://github.com/YOUR_USERNAME/CLIPZ2K.git
cd CLIPZ2K

# Сборка через CMake
mkdir build && cd build
cmake ..
cmake --build . --config Release
```

---

## 🎛️ Параметры

| Параметр | Описание | Диапазон |
|----------|----------|----------|
| **Drive** | Входное усиление | 0 — 48 dB |
| **Ceiling** | Максимальный выход | -12 — 0 dB |
| **Mix** | Dry/Wet баланс | 0 — 100% |
| **Output** | Выходное усиление | -24 — +12 dB |

### Режимы клиппинга

| Режим | Характер |
|-------|----------|
| **Hard** | Жёсткий digital clip, максимум громкости |
| **Soft** | Плавное насыщение (tanh), музыкальный |
| **Tube** | Ламповый характер, тёплый |
| **Tape** | Магнитная лента, винтаж |
| **Crush** | Bit crushing, lo-fi грязь |
| **Fold** | Wave folding, безумие |

---

## 📖 Документация

- [Концепция проекта](docs/CONCEPT.md)
- [План разработки](docs/ROADMAP.md)
- [Техническая спецификация](docs/TECHNICAL_SPEC.md)
- [Дизайн интерфейса](docs/UI_DESIGN.md)

---

## 🤝 Вклад в проект

Проект открыт для контрибуций! 

1. Fork репозитория
2. Создайте feature branch (`git checkout -b feature/amazing-feature`)
3. Commit изменений (`git commit -m 'Add amazing feature'`)
4. Push в branch (`git push origin feature/amazing-feature`)
5. Откройте Pull Request

---

## 📜 Лицензия

Распространяется под лицензией **GPLv3**. См. файл [LICENSE](LICENSE) для деталей.

Это означает:
- ✅ Бесплатное использование
- ✅ Модификация исходного кода
- ✅ Распространение
- ⚠️ Производные работы должны быть под той же лицензией

---

## 🙏 Благодарности

- [JUCE](https://juce.com/) — фреймворк для аудио-плагинов
- Сообщество DariaCore/Hyperflip за вдохновение
- Эстетика Y2K за визуальное безумие

---

## 📬 Контакты

*TODO: добавить контакты*

---

<p align="center">
  <b>★ Made with love for the loudness ★</b>
</p>
