#pragma once
// panorama sliders. src: RTTI .?AVCSlider@panorama@@ (vtable client.dll:0xcd29f0, 0x70 bytes, constructor 0xb73380) and
// .?AVCSlottedSlider@panorama@@ (vtable 0xcd2ca0, 0x90 bytes); members as in the sources 0xb73780 and 0xb753b0.
#include <stddef.h>
#include <stdint.h>
#include "panel2d.h"
#include "../tier1/utlvector.h"

namespace panorama {

class CSlider : public CPanel2D {
public:
    virtual ~CSlider() override;
    virtual void SetValue(float flValue); // slot 79 (+0x278), src: client.dll:0xb755f0

    CPanel2D* m_pSliderThumb;         // +0x20
    CPanel2D* m_pSliderTrack;         // +0x28
    CPanel2D* m_pSliderTrackProgress; // +0x30
    CPanel2D* m_pSliderDefault;       // +0x38
    float m_flMin;                    // +0x40
    float m_flMax;                    // +0x44
    float m_flDefaultValue;           // +0x48
    float m_flValue;                  // +0x4c
    float m_flDragStartValue;         // +0x50
    float m_flIncrement;              // +0x54
    bool m_bRequireSelection;         // +0x58
    int32_t m_nUnk5C;                 // +0x5c
    int32_t m_eDirection;             // +0x60 (0 = vertical, 1 = horizontal)
    int32_t m_nDragging;              // +0x64
    void* m_pDragData;                // +0x68
};
static_assert(offsetof(CSlider, m_flValue) == 0x4c, "CSlider::m_flValue");
static_assert(offsetof(CSlider, m_eDirection) == 0x60, "CSlider::m_eDirection");
static_assert(sizeof(CSlider) == 0x70, "CSlider size");

// A slider that stops at notches only.
class CSlottedSlider : public CSlider {
public:
    virtual ~CSlottedSlider() override; // src: client.dll:0xb73600
    virtual bool OnMoveUp(int nRepeats) override;
    virtual bool OnMoveDown(int nRepeats) override;
    virtual bool OnMoveLeft(int nRepeats) override;
    virtual bool OnMoveRight(int nRepeats) override;
    virtual void SetValue(float flValue) override; // src: client.dll:0xb75800

    int32_t m_nNumNotches;                   // +0x70
    int32_t m_nCurrentNotch;                 // +0x74
    CUtlVector<CPanel2D*> m_vecNotchPanels;  // +0x78
};
static_assert(offsetof(CSlottedSlider, m_nCurrentNotch) == 0x74, "CSlottedSlider::m_nCurrentNotch");
static_assert(sizeof(CSlottedSlider) == 0x90, "CSlottedSlider size");

} // namespace panorama
