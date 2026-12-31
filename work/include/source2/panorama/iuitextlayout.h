#pragma once

#include "panorama_types.h"
#include "../mathlib_types.h"

namespace panorama {

// src: guess - range setters called by CLabel::CreateTextLayout, client.dll:0xb0acc0.
class IUITextLayout {
public:
    virtual void Slot0() = 0;
    virtual void SetFontFamily(int start, int end, const char* family) = 0;
    virtual void SetFontSize(int start, int end, float size) = 0;
    virtual void SetFontStyle(int start, int end, EFontStyle style) = 0;
    virtual void SetFontWeight(int start, int end, EFontWeight weight) = 0;
    virtual void SetFontStretch(int start, int end, EFontStretch stretch) = 0;
    virtual void SetUnderline(int start, int end, bool enabled) = 0;
    virtual void SetStrikethrough(int start, int end, bool enabled) = 0;
    virtual void SetDecorationStyle(int start, int end, uint8_t style) = 0;
    virtual void SetInlinePanelSize(int start, float width, float height, uint8_t verticalAlign) = 0;
    virtual void SetColor(int start, int end, uint32_t color) = 0;
    virtual void GetSize(float* pflWidth, float* pflHeight) = 0; // slot 11 (+0x58)
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0;
    // slot 15 (+0x78): the character at a point; pbTrailing when the point is on its far half
    virtual void HitTestPoint(const Vector2D& point, uint32_t* pnIndex, bool* pbTrailing, bool* pbInside) = 0;
};

} // namespace panorama
