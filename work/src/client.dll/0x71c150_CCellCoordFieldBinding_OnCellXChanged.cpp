// src: disasm client.dll:0x71c150 (193 B), server.dll:0x769520 (193 B, twin).
// src: guess - OnCellCoordXChanged (updates quantized cell X, recalculates world X, notifies network state changes).
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

class INetworkStateEntity {
public:
    virtual void NetworkStateChanged(void* pObj, uint32_t nOffset, int32_t nArrayIndex, int16_t nPathIndex) = 0; // +0x00
};

struct CNetworkCellCoordX {
    uint32_t m_nHeader;            // +0x00
    float m_flWorldX;              // +0x04
    uint8_t m_aPad08[0x08];        // RULE-EXCEPTION: filler-member, opaque fields between +0x08..+0x10
    INetworkStateEntity* m_pOwner; // +0x10
    uint8_t m_aPad18[0x02];        // RULE-EXCEPTION: filler-member, opaque fields between +0x18..+0x1a
    uint16_t m_nCellX;             // +0x1a
    uint8_t m_aPad1c[0x1c];        // RULE-EXCEPTION: filler-member, opaque fields between +0x1c..+0x38
    float m_flLocalX;              // +0x38

    void OnWorldCoordDirty(int nFlag); // src: client.dll:0x7353f0
};
static_assert(offsetof(CNetworkCellCoordX, m_flWorldX) == 0x04, "m_flWorldX offset");
static_assert(offsetof(CNetworkCellCoordX, m_pOwner) == 0x10, "m_pOwner offset");
static_assert(offsetof(CNetworkCellCoordX, m_nCellX) == 0x1a, "m_nCellX offset");
static_assert(offsetof(CNetworkCellCoordX, m_flLocalX) == 0x38, "m_flLocalX offset");

struct CCellCoordFieldBinding {
    void* m_pVtable;
    CNetworkCellCoordX* m_pTarget; // +0x08

    int OnCellXChanged(void* pUnused, const uint16_t* pNewVal); // src: guess - client.dll:0x71c150
};

// client.dll:0x71c150 (193 B), server.dll:0x769520 (193 B)
int CCellCoordFieldBinding::OnCellXChanged(void* pUnused, const uint16_t* pNewVal) {
    (void)pUnused;
    CNetworkCellCoordX* pTarget = m_pTarget;
    uint16_t nCell = *pNewVal;
    if (pTarget->m_nCellX != nCell) {
        pTarget->m_nCellX = nCell;
        if (pTarget->m_pOwner) {
            pTarget->m_pOwner->NetworkStateChanged(pTarget, offsetof(CNetworkCellCoordX, m_nCellX), -1, -1);
        }
    }
    float flWorldX = static_cast<float>((static_cast<int>(nCell) - 16) << 10) + pTarget->m_flLocalX;
    if (flWorldX != pTarget->m_flWorldX) {
        pTarget->m_flWorldX = flWorldX;
        pTarget->OnWorldCoordDirty(1);
        if (pTarget->m_pOwner) {
            pTarget->m_pOwner->NetworkStateChanged(pTarget, offsetof(CNetworkCellCoordX, m_flLocalX), -1, -1);
        }
        if (pTarget->m_pOwner) {
            pTarget->m_pOwner->NetworkStateChanged(pTarget, offsetof(CNetworkCellCoordX, m_nCellX), -1, -1);
        }
    }
    return 1;
}
