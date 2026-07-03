<h3 align="center">
  <img src="https://img.shields.io/badge/status-active-success?style=flat-square" alt="status">
  <img src="https://img.shields.io/badge/license-GPLv3-blue?style=flat-square" alt="license">
  <img src="https://img.shields.io/badge/platform-VST3%20%7C%20AU-lightgrey?style=flat-square" alt="platform">
</h3>

# CLIPZ2K

VST3/AU клиппер/лимитер для экстремальной электронной музыки.

## Features

- 6 режимов клиппинга: Hard, Soft, Tube, Tape, Crush, Fold
- Oversampling до 8x
- Интерфейс в стиле японского веба 2000-х
- Низкая латентность

## Parameters

| Параметр | Диапазон | Описание |
|----------|----------|----------|
| Drive | 0 — 48 dB | Входное усиление |
| Ceiling | -12 — 0 dB | Максимальный выход |
| Mix | 0 — 100% | Dry/Wet баланс |
| Output | -24 — +12 dB | Выходное усиление |

## Build

```bash
git clone https://github.com/hkr136/clipz2k.git
cd clipz2k
mkdir build && cd build
cmake .. -DJUCE_DIR=/path/to/JUCE
cmake --build . --config Release
```

## Architecture

```
CLIPZ2K/
├── Source/
│   ├── PluginProcessor.h/cpp  # Аудио-процессор
│   ├── PluginEditor.h/cpp     # GUI
│   ├── DSP/Clipper.h          # Основной процессор
│   └── Utils/Constants.h      # Цвета, параметры
└── Presets/                   # Пресеты
```

## Roadmap

- [ ] Waveform Display
- [ ] Factory Presets

## License

GPLv3 — см. [LICENSE](LICENSE)

## Author

[hkr136](https://github.com/hkr136)