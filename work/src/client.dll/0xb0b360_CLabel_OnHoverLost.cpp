// src: guess - CLabel hover-exit event handler registered by 0xb0957b (client.dll:0xb0b360, 95 B);
//      uses canonical source2/panorama/iuipanel.h and panel2d.h.
// Area recipe: panorama (14.29.30148 valve /Ob3 /fp:fast).

#include "source2/panorama/iuipanel.h"
#include "source2/panorama/panel2d.h"

namespace panorama {

struct LabelLink_t {
    uintptr_t m_aReserved[6]; // +0x00..+0x2f
    uint32_t m_nLinkId;       // +0x30
    uint32_t m_nReserved34;   // +0x34
    uint64_t m_nReserved38;   // +0x38
    uint32_t m_nFlags;        // +0x40
};
static_assert(offsetof(LabelLink_t, m_nLinkId) == 0x30, "LabelLink_t::m_nLinkId");
static_assert(offsetof(LabelLink_t, m_nFlags) == 0x40, "LabelLink_t::m_nFlags");

class CLabel : public CPanel2D {
public:
    bool OnHoverLost();                                   // src: guess - client.dll:0xb0b360
    void DispatchLinkLeave(void* pContext, uint32_t id);  // src: guess - client.dll:0xb0c8b0
    void UpdateLinkHoverState();                          // src: guess - client.dll:0xb13330

    uintptr_t m_aReserved[21]; // +0x20..+0xc7
    void* m_pLinkContext;      // +0xc8
    void* m_pReservedD0;       // +0xd0
    LabelLink_t* m_pHoverLink; // +0xd8
};
static_assert(offsetof(CLabel, m_pLinkContext) == 0xc8, "CLabel::m_pLinkContext");
static_assert(offsetof(CLabel, m_pHoverLink) == 0xd8, "CLabel::m_pHoverLink");

// client.dll:0xb0b360 (95 B)
bool CLabel::OnHoverLost() {
    if (!m_pPanel->BHasHoverStyle() && m_pHoverLink) {
        DispatchLinkLeave(m_pLinkContext, m_pHoverLink->m_nLinkId);
        m_pHoverLink->m_nFlags &= ~1u;
        m_pHoverLink = nullptr;
        UpdateLinkHoverState();
    }
    return false;
}

} // namespace panorama
