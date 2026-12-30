#pragma once
#include "panel2d.h"

namespace panorama {

// CPanoramaSymbol's default constructor leaves its ID uninitialized. The debugger sets both IDs to invalid.
struct CDefaultInvalidSymbol : CPanoramaSymbol {
    static constexpr uint16_t kInvalid = 0xffff;
    CDefaultInvalidSymbol() { m_nId = kInvalid; }
};

// src: RTTI .?AVCDebugStyleAnimation@panorama@@, client.dll:0xcd7790.
// src: guess - field names from the layout at 0xb91600 and the keyframes writer at 0xb99020.
class CDebugStyleAnimation : public CPanel2D {
public:
    CDebugStyleAnimation(CPanel2D* pParent, const char* pchPanelID);
    ~CDebugStyleAnimation() override;

    bool OnUnhandledEvent(void* pEvent); // src: guess - client.dll:0xb95f50
    bool OnPanelEvent(void* pEvent);     // src: guess - client.dll:0xb967b0
    bool OnAnimationEvent(void* pEvent); // src: guess - client.dll:0xb95f70

    static constexpr uint16_t kInvalidFile = CDefaultInvalidSymbol::kInvalid;
    CDefaultInvalidSymbol m_symStyleFile;
    CDefaultInvalidSymbol m_symAnimationFile;
    int32_t m_nStyleLine;
    int32_t m_nAnimationLine;
    CPanel2D* m_pStyleLink;
    CPanel2D* m_pAnimationName;
    CPanel2D* m_pFrameSection;
};
static_assert(sizeof(CDebugStyleAnimation) == 0x48, "CDebugStyleAnimation size");
static_assert(offsetof(CDebugStyleAnimation, m_symAnimationFile) == 0x22, "Animation file symbol");
static_assert(offsetof(CDebugStyleAnimation, m_nAnimationLine) == 0x28, "Animation line");

} // namespace panorama
