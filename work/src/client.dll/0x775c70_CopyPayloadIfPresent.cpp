// src: client.dll:0x775c70 (62 B); callees 0x76c600, 0xc24250.
// Canonical recipe: game (MSVC 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include)

#include <stddef.h>
#include <stdint.h>

extern void CopyPayloadState(void* pDst, const void* pSrc); // client.dll:0xc24250

class CPayloadOwner {
public:
    void MarkDirty(uint32_t nFlags); // client.dll:0x76c600

    uint8_t m_aPrefix[0x3f0]; // +0x000..+0x3ef // RULE-EXCEPTION: filler-member, opaque class prefix
    void* m_pPayload;         // +0x3f0
};
static_assert(offsetof(CPayloadOwner, m_pPayload) == 0x3f0, "m_pPayload");

// src: guess - mark dirty with 0xfffff and copy payload state if present (client.dll:0x775c70)
void CopyPayloadIfPresent(CPayloadOwner* pSelf, void* pDst) {
    if (pSelf->m_pPayload != nullptr) {
        pSelf->MarkDirty(0xFFFFFu);
        CopyPayloadState(pDst, pSelf->m_pPayload);
    }
}
