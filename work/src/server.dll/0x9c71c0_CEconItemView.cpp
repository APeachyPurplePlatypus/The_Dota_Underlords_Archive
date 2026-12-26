// src: RTTI (.?AVCEconItemView@@ in server.dll, COL off=0x0);
//      disasm (server.dll:0x9c71c0, 0x9c7350, 0x9c7410, 0x9c74e0, 0x9c7560, 0x9c7620,
//              0x9c8570, 0x9c8640, 0x9c8720, 0x9d7a30 via work/include/source2/server_econ_item_view.h).
// Reconstructed Source 2 server CEconItemView methods (10 RVAs / 1,944 B):
//   GetEntityQuality (0x9c71c0, 220 B), IsItemUntradable (0x9c7350, 192 B),
//   GetItemInventoryPos (0x9c7410, 195 B), GetItemQuantity (0x9c74e0, 127 B),
//   GetItemOrigin (0x9c7560, 192 B), GetItemCustomDescFlags (0x9c7620, 192 B),
//   IsItemInUse (0x9c8570, 202 B), IsItemEquippedForClass (0x9c8640, 220 B),
//   CheckItemPredicate (0x9c8720, 212 B), GetItemFlags (0x9d7a30, 192 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_econ_item_view.h"

namespace {
inline IEconAttrInventoryMgr* EconAttr_GetInventoryMgr() {
    return &g_EconAttrInventoryMgr;
}

// forceinline: CEconItemView::GetSOCData inlined across CEconItemView SOC query methods (server.dll:0x9c71c0..0x9d7a30)
__forceinline CEconAttrSOCData* EconItemView_GetSOCData(const CEconItemView* pSelf) {
    if (pSelf->m_pSOCData) {
        return pSelf->m_pSOCData;
    }
    CEconAttrInventoryCache* pCache = EconAttr_GetInventoryMgr()->FindCache(static_cast<uint32_t>(pSelf->m_iAccountID), true);
    if (pCache) {
        return Server_EconAttrFindItemByID(pCache, pSelf->GetItemID().m_ulID);
    }
    return nullptr;
}
} // namespace

// server.dll:0x9c71c0 (220 B)
int32_t CEconItemView::GetEntityQuality() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->GetQuality();
    }
    if (GetItemDefIndex() != -1) {
        return m_iEntityQuality;
    }
    return 0;
}

// server.dll:0x9c7350 (192 B)
bool CEconItemView::IsItemUntradable() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->IsUntradable();
    }
    return false;
}

// server.dll:0x9c7410 (195 B)
int32_t CEconItemView::GetItemInventoryPos() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->GetInventoryPos();
    }
    return -1;
}

// server.dll:0x9c74e0 (127 B)
int32_t CEconItemView::GetItemQuantity() const {
    if (CEconAttrSOCData* pSOC = EconItemView_GetSOCData(this)) {
        return pSOC->GetQuantity();
    }
    return 1;
}

// server.dll:0x9c7560 (192 B)
uint32_t CEconItemView::GetItemOrigin() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->GetOrigin();
    }
    return 0;
}

// server.dll:0x9c7620 (192 B)
uint32_t CEconItemView::GetItemCustomDescFlags() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->GetCustomDescFlags();
    }
    return 0;
}

// server.dll:0x9c8570 (202 B)
bool CEconItemView::IsItemInUse() const {
    return EconItemView_GetSOCData(this) && EconItemView_GetSOCData(this)->IsInUse();
}

// server.dll:0x9c8640 (220 B)
bool CEconItemView::IsItemEquippedForClass(int32_t nClass) const {
    return EconItemView_GetSOCData(this) && EconItemView_GetSOCData(this)->IsEquippedForClass(nClass);
}

// server.dll:0x9c8720 (212 B)
bool CEconItemView::CheckItemPredicate(const void* pPred) const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->MatchesPredicate(pPred);
    }
    return false;
}

// server.dll:0x9d7a30 (192 B)
uint32_t CEconItemView::GetItemFlags() const {
    if (EconItemView_GetSOCData(this)) {
        return EconItemView_GetSOCData(this)->GetFlags();
    }
    return 0;
}
