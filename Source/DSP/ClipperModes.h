#pragma once

#include <cmath>
#include <algorithm>
#include "../Utils/Constants.h"

namespace CLIPZ2K {
namespace DSP {

//==============================================================================
// ★·.·´¯`·.·★ CLIPPING ALGORITHMS ★·.·´¯`·.·★
//==============================================================================

/**
 * Hard Clip — жёсткое ограничение
 * Максимум гармоник, самый "громкий" режим
 */
inline float hardClip(float x, float threshold = 1.0f)
{
    return std::clamp(x, -threshold, threshold);
}

/**
 * Soft Clip (tanh) — плавное насыщение
 * Музыкальный характер, хороший баланс
 */
inline float softClip(float x, float drive = 1.0f)
{
    return std::tanh(x * drive);
}

/**
 * Tube Clip — ламповое насыщение (асимметричное)
 * Чётные + нечётные гармоники, тёплый характер
 */
inline float tubeClip(float x, float drive = 1.0f)
{
    float shaped = x / (1.0f + std::abs(x * drive));
    // Добавляем лёгкую асимметрию для чётных гармоник
    if (x > 0.0f)
        shaped *= 1.05f;
    return shaped;
}

/**
 * Tape Clip — эмуляция магнитной ленты
 * Мягкая компрессия + насыщение
 */
inline float tapeClip(float x, float drive = 1.0f)
{
    float driven = x * drive;
    if (std::abs(driven) < 1.0f)
    {
        // Синусоидальная характеристика для мягкого насыщения
        return std::sin(driven * 1.5707963f);  // π/2
    }
    return (driven > 0.0f) ? 1.0f : -1.0f;
}

/**
 * Crush Clip — bit crushing / квантование
 * Lo-fi эффект, грязный цифровой характер
 */
inline float crushClip(float x, float bits = 8.0f)
{
    float levels = std::pow(2.0f, bits);
    return std::round(x * levels) / levels;
}

/**
 * Fold Clip — wave folding
 * Сложные гармоники, самый агрессивный режим
 */
inline float foldClip(float x, float threshold = 1.0f)
{
    // Итеративное сворачивание волны
    const int maxIterations = 8;
    for (int i = 0; i < maxIterations && std::abs(x) > threshold; ++i)
    {
        if (x > threshold)
            x = 2.0f * threshold - x;
        else if (x < -threshold)
            x = -2.0f * threshold - x;
    }
    return x;
}

//==============================================================================
// ★·.·´¯`·.·★ UNIFIED CLIPPER ★·.·´¯`·.·★
//==============================================================================

/**
 * Применяет клиппинг в зависимости от выбранного режима
 */
inline float processClip(float x, ClipMode mode, float drive = 1.0f, float threshold = 1.0f)
{
    switch (mode)
    {
        case ClipMode::Hard:
            return hardClip(x, threshold);
            
        case ClipMode::Soft:
            return softClip(x, drive) * threshold;
            
        case ClipMode::Tube:
            return tubeClip(x, drive) * threshold;
            
        case ClipMode::Tape:
            return tapeClip(x, drive) * threshold;
            
        case ClipMode::Crush:
            // Для Crush используем bits от 2 до 16, маппим от drive
            {
                float bits = juce::jmap(drive, 1.0f, 4.0f, 16.0f, 4.0f);
                return crushClip(hardClip(x, threshold), bits);
            }
            
        case ClipMode::Fold:
            return foldClip(x * drive, threshold);
            
        default:
            return hardClip(x, threshold);
    }
}

} // namespace DSP
} // namespace CLIPZ2K
