// src: disasm (server.dll:0xa4c6e0, 76 B)
#include <cstdint>

struct CNavItem_a4c6e0 {
    bool MatchesPoint(const void* pTarget, float flRadius);
};

class CNavFinder_a4c6e0 {
public:
    virtual void v0();
    int32_t CheckItem(CNavItem_a4c6e0* pItem);

    const void* m_pTarget;
    CNavItem_a4c6e0** m_ppResult;
};

int32_t CNavFinder_a4c6e0::CheckItem(CNavItem_a4c6e0* pItem) {
    if (pItem->MatchesPoint(m_pTarget, 1.0f)) {
        *m_ppResult = pItem;
        return 0;
    }
    return 1;
}
