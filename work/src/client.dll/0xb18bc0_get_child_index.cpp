// src: guess - look up cached panel handle and return its child index (client.dll:0xb18bc0, 148 B)
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)

#include "source2/panorama/panel2d.h"

namespace panorama {

class CPanelWithCachedChild : public CPanel2D {
public:
    int GetCachedChildIndex(); // src: guess - client.dll:0xb18bc0

    uint64_t m_nField20;            // +0x20
    uint64_t m_nField28;            // +0x28
    uint64_t m_nField30;            // +0x30
    uint64_t m_nField38;            // +0x38
    CPanelPtr<CPanel2D> m_hChild;   // +0x40
};

int CPanelWithCachedChild::GetCachedChildIndex() {
    CPanel2D* pChild = m_hChild.Get();
    if (!pChild) {
        return -1;
    }
    return m_pPanel->GetChildIndex(pChild->UIPanel());
}

} // namespace panorama
