#pragma once

#include <JuceHeader.h>

namespace CLIPZ2K {

//==============================================================================
// ★·.·´¯`·.·★ COLOURS ★·.·´¯`·.·★
//==============================================================================

namespace Colours {
    // ═══════════ Акценты ═══════════
    const juce::Colour sakuraPink   { 0xFFFF6B9D };
    const juce::Colour skyBlue      { 0xFF7EB5FF };
    const juce::Colour lavender     { 0xFFC4A7FF };
    const juce::Colour creamWhite   { 0xFFFFFEF0 };
    
    // ═══════════ Фоны (тёмная тема) ═══════════
    const juce::Colour bgDark       { 0xFF1A1A1F };
    const juce::Colour bgPanel      { 0xFF252530 };
    
    // ═══════════ Статусы ═══════════
    const juce::Colour levelOk      { 0xFF7FCC7F };
    const juce::Colour levelWarn    { 0xFFCCCC66 };
    const juce::Colour levelClip    { 0xFFCC3333 };
    
    // ═══════════ UI элементы ═══════════
    const juce::Colour textMuted    { 0xFF666677 };
    const juce::Colour border       { 0xFF444455 };
}

//==============================================================================
// ★·.·´¯`·.·★ PARAMETERS ★·.·´¯`·.·★
//==============================================================================

namespace ParamIDs {
    inline constexpr auto drive      = "drive";
    inline constexpr auto ceiling    = "ceiling";
    inline constexpr auto mix        = "mix";
    inline constexpr auto output     = "output";
    inline constexpr auto clipMode   = "clipMode";
    inline constexpr auto oversample = "oversample";
}

namespace ParamDefaults {
    inline constexpr float drive     = 12.0f;   // dB
    inline constexpr float ceiling   = 0.0f;    // dB
    inline constexpr float mix       = 100.0f;  // %
    inline constexpr float output    = 0.0f;    // dB
    inline constexpr int   clipMode  = 1;       // Soft
    inline constexpr int   oversample = 2;      // 4x
}

namespace ParamRanges {
    inline constexpr float driveMin     = 0.0f;
    inline constexpr float driveMax     = 48.0f;
    inline constexpr float ceilingMin   = -12.0f;
    inline constexpr float ceilingMax   = 0.0f;
    inline constexpr float mixMin       = 0.0f;
    inline constexpr float mixMax       = 100.0f;
    inline constexpr float outputMin    = -24.0f;
    inline constexpr float outputMax    = 12.0f;
}

//==============================================================================
// ★·.·´¯`·.·★ CLIP MODES ★·.·´¯`·.·★
//==============================================================================

enum class ClipMode {
    Hard = 0,
    Soft,
    Tube,
    Tape,
    Crush,
    Fold,
    NumModes
};

inline juce::StringArray getClipModeNames() {
    return { "HARD", "SOFT", "TUBE", "TAPE", "CRUSH", "FOLD" };
}

inline juce::StringArray getOversampleNames() {
    return { "1x", "2x", "4x", "8x" };
}

//==============================================================================
// ★·.·´¯`·.·★ ASCII ART & KAOMOJI ★·.·´¯`·.·★
//==============================================================================

namespace Ascii {
    // Рамки
    inline constexpr auto cornerTL = "\xe2\x94\x8c";  // ┌
    inline constexpr auto cornerTR = "\xe2\x94\x90";  // ┐
    inline constexpr auto cornerBL = "\xe2\x94\x94";  // └
    inline constexpr auto cornerBR = "\xe2\x94\x98";  // ┘
    inline constexpr auto lineH    = "\xe2\x94\x80";  // ─
    inline constexpr auto lineV    = "\xe2\x94\x82";  // │
    
    // Жирные рамки
    inline constexpr auto cornerTL_bold = "\xe2\x94\x8f";  // ┏
    inline constexpr auto cornerTR_bold = "\xe2\x94\x93";  // ┓
    inline constexpr auto cornerBL_bold = "\xe2\x94\x97";  // ┗
    inline constexpr auto cornerBR_bold = "\xe2\x94\x9b";  // ┛
    inline constexpr auto lineH_bold    = "\xe2\x94\x81";  // ━
    inline constexpr auto lineV_bold    = "\xe2\x94\x83";  // ┃
    
    // Блоки для метров
    inline constexpr auto block1 = "\xe2\x96\x91";  // ░
    inline constexpr auto block2 = "\xe2\x96\x92";  // ▒
    inline constexpr auto block3 = "\xe2\x96\x93";  // ▓
    inline constexpr auto block4 = "\xe2\x96\x88";  // █
    
    // Декор
    inline constexpr auto star1 = "\xe2\x98\x85";   // ★
    inline constexpr auto star2 = "\xe2\x98\x86";   // ☆
    inline constexpr auto heart = "\xe2\x99\xa5";   // ♥
    inline constexpr auto note1 = "\xe2\x99\xaa";   // ♪
    inline constexpr auto note2 = "\xe2\x99\xab";   // ♫
    
    // Японские скобки
    inline constexpr auto bracketL = "\xe3\x80\x90";  // 【
    inline constexpr auto bracketR = "\xe3\x80\x91";  // 】
    inline constexpr auto quoteL   = "\xe3\x80\x8c";  // 「
    inline constexpr auto quoteR   = "\xe3\x80\x8d";  // 」
}

namespace Kaomoji {
    inline constexpr auto happy    = "(◕‿◕✿)";
    inline constexpr auto excited  = "(≧◡≦)";
    inline constexpr auto content  = "٩(◕‿◕｡)۶";
    inline constexpr auto intense  = "(╯°□°)╯";
    inline constexpr auto sleepy   = "(︶｡︶✽)";
    inline constexpr auto music    = "♪(´ε` )";
}

//==============================================================================
// ★·.·´¯`·.·★ UI SIZES ★·.·´¯`·.·★
//==============================================================================

namespace UI {
    inline constexpr int windowWidth  = 500;
    inline constexpr int windowHeight = 420;
    inline constexpr int padding      = 12;
    inline constexpr int knobSize     = 70;
}

} // namespace CLIPZ2K
