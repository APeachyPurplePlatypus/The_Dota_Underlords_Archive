#pragma once
// panorama sliders. src: RTTI .?AVCSlider@panorama@@ (vtable client.dll:0xcd29f0, 0x70 bytes, constructor 0xb73380) and
// .?AVCSlottedSlider@panorama@@ (vtable 0xcd2ca0, 0x90 bytes, destructor 0xb73600).
#include <stddef.h>
#include <stdint.h>
#include "panel2d.h"
#include "../tier1/utlvector.h"

namespace panorama {

class CSlider : public CPanel2D {
public:
    virtual ~CSlider() override;
    virtual void SetValue(float flValue);                                    // slot 79 (+0x278): client.dll:0xb755f0
    virtual void SetValueWithoutNotification(float flValue);                 // slot 80 (+0x280): client.dll:0xb75880
    virtual bool EventActivated(EPanelEventSource_t eSource);                // slot 81 (+0x288): client.dll:0xb74810 guess: name
    virtual bool CancelSelection();                                          // slot 82 (+0x290): client.dll:0xb74970

    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // slot 7: client.dll:0xb74aa0
    bool OnMouseButtonDown(const MouseData_t& code) override;                // slot 14: client.dll:0xb750a0
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // slot 26: client.dll:0xb73780
    float GetValueFromPosition(float flX, float flY) const;                  // src: client.dll:0xb73c40

    void SetDirection(int32_t eDirection) {
        if (m_eDirection != eDirection) {
            m_eDirection = eDirection;
            m_pPanel->SetHasClass("Horizontal", eDirection == 1);
        }
    }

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
    bool m_bDragging;                 // +0x59
    bool m_bDirectionFlag;            // +0x5a guess: name
    bool m_bMouseDown;                // +0x5b guess: name
    float m_flMouseDownTime;          // +0x5c guess: name
    int32_t m_eDirection;             // +0x60 (0 = vertical, 1 = horizontal)
    float m_flLastMouseX;             // +0x64 guess: name
    float m_flLastMouseY;             // +0x68 guess: name
    float m_flDragOffset;             // +0x6c guess: name
};
static_assert(offsetof(CSlider, m_flMin) == 0x40, "CSlider::m_flMin");
static_assert(offsetof(CSlider, m_flValue) == 0x4c, "CSlider::m_flValue");
static_assert(offsetof(CSlider, m_bDragging) == 0x59, "CSlider::m_bDragging");
static_assert(offsetof(CSlider, m_flMouseDownTime) == 0x5c, "CSlider::m_flMouseDownTime");
static_assert(offsetof(CSlider, m_eDirection) == 0x60, "CSlider::m_eDirection");
static_assert(offsetof(CSlider, m_flDragOffset) == 0x6c, "CSlider::m_flDragOffset");
static_assert(sizeof(CSlider) == 0x70, "CSlider size");

// A slider that stops at notches only.
class CSlottedSlider : public CSlider {
public:
    virtual ~CSlottedSlider() override;                                      // src: client.dll:0xb73600
    virtual bool OnMoveUp(int nRepeats) override;
    virtual bool OnMoveDown(int nRepeats) override;
    virtual bool OnMoveLeft(int nRepeats) override;
    virtual bool OnMoveRight(int nRepeats) override;
    void SetValue(float flValue) override;                                   // slot 79 (+0x278): client.dll:0xb75800
    void OnLayoutTraverse(float flFinalWidth, float flFinalHeight) override; // slot 7: client.dll:0xb74ec0
    bool BSetProperty(CPanoramaSymbol symName, const char* pchValue) override; // slot 26: client.dll:0xb738a0

    int32_t m_nNumNotches;                   // +0x70
    int32_t m_nCurrentNotch;                 // +0x74
    CUtlVector<CPanel2D*> m_vecNotchPanels;  // +0x78..+0x90
};
static_assert(offsetof(CSlottedSlider, m_nNumNotches) == 0x70, "CSlottedSlider::m_nNumNotches");
static_assert(offsetof(CSlottedSlider, m_vecNotchPanels) == 0x78, "CSlottedSlider::m_vecNotchPanels");
static_assert(offsetof(CSlottedSlider, m_nCurrentNotch) == 0x74, "CSlottedSlider::m_nCurrentNotch");
static_assert(sizeof(CSlottedSlider) == 0x90, "CSlottedSlider size");

} // namespace panorama
