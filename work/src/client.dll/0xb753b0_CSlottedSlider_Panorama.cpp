// src: RTTI (.?AVCSlottedSlider@panorama@@ in client.dll, vtable 0xcd2ca0;
//      .?AVCSlider@panorama@@, vtable 0xcd29f0; .?AVCPanel2D@panorama@@, vtable 0xcbd900)
// Layout verified from CSlider::CSlider (0xb73380, sizeof 0x70) and CSlottedSlider dtor (0xb73600, sizeof 0x90).
// Reconstructed Source 2 panorama::CSlottedSlider straight-line methods (6 RVAs):
//   ~CSlottedSlider (0xb73600, 199 B), OnMoveDown (0xb753b0, 102 B),
//   OnMoveLeft (0xb75420, 102 B), OnMoveRight (0xb75490, 102 B),
//   OnMoveUp (0xb75500, 102 B), SetValue (0xb75800, 119 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <emmintrin.h>
#include <stddef.h>
#include <stdint.h>
#include <new>

#include "../../include/source2/panorama_panel2d.h"

namespace panorama {

class CSlider : public CPanel2D {
public:
    virtual ~CSlider() override {}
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
    uint8_t m_nAlign59;               // +0x59
    uint16_t m_nAlign5A;              // +0x5a
    int32_t m_nReserved5C;            // +0x5c
    int32_t m_eDirection;             // +0x60 (0 = vertical, 1 = horizontal)
    int32_t m_nDragging;              // +0x64
    void* m_pDragData;                // +0x68
};
static_assert(offsetof(CSlider, m_flMin) == 0x40, "CSlider::m_flMin offset");
static_assert(offsetof(CSlider, m_flValue) == 0x4c, "CSlider::m_flValue offset");
static_assert(offsetof(CSlider, m_flIncrement) == 0x54, "CSlider::m_flIncrement offset");
static_assert(offsetof(CSlider, m_bRequireSelection) == 0x58, "CSlider::m_bRequireSelection offset");
static_assert(offsetof(CSlider, m_eDirection) == 0x60, "CSlider::m_eDirection offset");
static_assert(sizeof(CSlider) == 0x70, "CSlider size");

struct SlottedSliderNotchChangedTag {};

struct CSlottedSliderEvents {
    static void DispatchNotchChanged(SlottedSliderNotchChangedTag tag, CPanel2D* pPanel, int32_t nNotch); // src: client.dll:0xb73260
};

struct CUtlNotchPanelMemory {
    CPanel2D** m_pMemory;
    int32_t m_nAllocationCount;
    int32_t m_nGrowSize;

    void Purge() {
        if ((m_nGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CUtlNotchPanelMemory() {
        Purge();
    }
};
static_assert(sizeof(CUtlNotchPanelMemory) == 0x10, "CUtlNotchPanelMemory size");

struct CUtlNotchPanelVector {
    int32_t m_Size;
    CUtlNotchPanelMemory m_Memory;

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CUtlNotchPanelVector() {
        Purge();
    }
};
static_assert(sizeof(CUtlNotchPanelVector) == 0x18, "CUtlNotchPanelVector size");

class CSlottedSlider : public CSlider {
public:
    virtual ~CSlottedSlider() override;
    virtual bool OnMoveUp(int nRepeats) override;
    virtual bool OnMoveDown(int nRepeats) override;
    virtual bool OnMoveLeft(int nRepeats) override;
    virtual bool OnMoveRight(int nRepeats) override;
    virtual void SetValue(float flValue) override;

    int32_t m_nNumNotches;                 // +0x70
    int32_t m_nCurrentNotch;               // +0x74
    CUtlNotchPanelVector m_vecNotchPanels; // +0x78..+0x90
};
static_assert(offsetof(CSlottedSlider, m_nNumNotches) == 0x70, "CSlottedSlider::m_nNumNotches offset");
static_assert(offsetof(CSlottedSlider, m_nCurrentNotch) == 0x74, "CSlottedSlider::m_nCurrentNotch offset");
static_assert(offsetof(CSlottedSlider, m_vecNotchPanels) == 0x78, "CSlottedSlider::m_vecNotchPanels offset");
static_assert(sizeof(CSlottedSlider) == 0x90, "CSlottedSlider size");

// client.dll:0xb73600 (199 B, scalar deleting destructor)
CSlottedSlider::~CSlottedSlider() {}

// client.dll:0xb753b0 (102 B)
bool CSlottedSlider::OnMoveDown(int nRepeats) {
    if ((!m_bRequireSelection || (m_pPanel->GetStyleFlags() & 0x40u) != 0) && m_eDirection == 0) {
        SetValue(m_flValue - m_flIncrement);
        return true;
    }
    CPanel2D::OnMoveDown(nRepeats);
    return true;
}

// client.dll:0xb75420 (102 B)
bool CSlottedSlider::OnMoveLeft(int nRepeats) {
    if ((!m_bRequireSelection || (m_pPanel->GetStyleFlags() & 0x40u) != 0) && m_eDirection == 1) {
        SetValue(m_flValue - m_flIncrement);
        return true;
    }
    CPanel2D::OnMoveLeft(nRepeats);
    return true;
}

// client.dll:0xb75490 (102 B)
bool CSlottedSlider::OnMoveRight(int nRepeats) {
    if ((!m_bRequireSelection || (m_pPanel->GetStyleFlags() & 0x40u) != 0) && m_eDirection == 1) {
        SetValue(m_flIncrement + m_flValue);
        return true;
    }
    CPanel2D::OnMoveRight(nRepeats);
    return true;
}

// client.dll:0xb75500 (102 B)
bool CSlottedSlider::OnMoveUp(int nRepeats) {
    if ((!m_bRequireSelection || (m_pPanel->GetStyleFlags() & 0x40u) != 0) && m_eDirection == 0) {
        SetValue(m_flIncrement + m_flValue);
        return true;
    }
    CPanel2D::OnMoveUp(nRepeats);
    return true;
}

static inline int32_t RoundFloatToInt(float flVal) {
    return _mm_cvtss_si32(_mm_load_ss(&flVal));
}

// client.dll:0xb75800 (119 B)
void CSlottedSlider::SetValue(float flValue) {
    int32_t nMax = m_nNumNotches - 1;
    float flMax = static_cast<float>(nMax);
    int32_t nNotch = RoundFloatToInt(flMax * flValue);
    if (nNotch < 0) {
        nNotch = 0;
    } else if (nNotch > nMax) {
        nNotch = nMax;
    }
    if (nNotch != m_nCurrentNotch) {
        m_nCurrentNotch = nNotch;
        SlottedSliderNotchChangedTag tag;
        CSlottedSliderEvents::DispatchNotchChanged(tag, this, nNotch);
        CSlider::SetValue(static_cast<float>(nNotch) / flMax);
    }
}

} // namespace panorama
