<h3 align="center">
  <img src="https://img.shields.io/badge/Audio%20Plugin-blue?style=flat-square">
  <img src="https://img.shields.io/badge/status-active-success?style=flat-square">
</h3>

# CLIPZ2K

VST3/AU клиппер/лимитер для экстремальной электронной музыки.

## Features

- 6 режимов клиппинга: Hard, Soft, Tube, Tape, Crush, Fold
- Oversampling до 8x
- Низкая латентность

## Build

```bash
git clone https://github.com/hkr136/clipz2k.git
cd clipz2k
mkdir build && cd build
cmake .. -DJUCE_DIR=/path/to/JUCE
cmake --build . --config Release
```

## License

GPLv3 — см. [LICENSE](LICENSE)