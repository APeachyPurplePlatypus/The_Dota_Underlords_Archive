// src: str "pos" (client.dll:0x2002f0, 170 B)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include

#include <cstdint>

class IPosPanel {
public:
    int GetAttributeInt(const char* pName, int nDefault) {
        using Fn = int (*)(IPosPanel*, const char*, int);
        return (*reinterpret_cast<Fn* const*>(this))[0x920 / 8](this, pName, nDefault);
    }
};

struct PosPanelEntry {
    void* m_pReserved00;
    IPosPanel* m_pPanel; // +0x08
};

class CPosComparator {
public:
    // src: guess - sorts panel entries descending by integer "pos" attribute (client.dll:0x2002f0, 170 B)
    int Compare(PosPanelEntry* const* ppA, PosPanelEntry* const* ppB);
};

int CPosComparator::Compare(PosPanelEntry* const* ppA, PosPanelEntry* const* ppB) {
    PosPanelEntry* pA = *ppA;
    PosPanelEntry* pB = *ppB;
    if (pA->m_pPanel->GetAttributeInt("pos", 0) > pB->m_pPanel->GetAttributeInt("pos", 0)) {
        return 1;
    }
    if (pA->m_pPanel->GetAttributeInt("pos", 0) < pB->m_pPanel->GetAttributeInt("pos", 0)) {
        return -1;
    }
    return 0;
}
