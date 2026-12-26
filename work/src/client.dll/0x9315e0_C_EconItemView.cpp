// src: RTTI (.?AVC_EconItemView@@ in client.dll, vtable 0xeba138);
//      schema (work/schemas/client.dll.json: C_EconItemView 0xd8);
//      server counterpart (work/src/server.dll/0x9c71c0_CEconItemView.cpp).
// Reconstructed Source 2 client C_EconItemView SOC-query methods (11 functions / 16 .pdata rows / 4,629 B):
//   GetEntityQuality (0x9315e0, 468 B), GetStyle (0x9317c0, 300 B, 3ch),
//   GetFlagsCombined (0x9318f0, 446 B), GetOriginWithOverride (0x931ab0, 456 B, 4ch),
//   GetQuantity16 (0x931c80, 253 B), GetItemOriginA0 (0x931d80, 440 B),
//   GetItemCustomDescFlags (0x931f40, 440 B), IsItemInUse (0x933510, 454 B),
//   IsItemEquippedForClass (0x9336e0, 472 B), CheckItemPredicate (0x9338c0, 460 B),
//   GetItemFlags (0x8dbaa0, 440 B).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /d2OptimizeMagicStatics- /Iwork/include

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/gcsdk_shared_object_cache.h"
#include "source2/server_econ_item_view.h"

class IClientEngineDemoCheck {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25();
    virtual bool IsPlayingDemo(); // slot 26 (+0xd0)
};
extern IClientEngineDemoCheck* g_pClientEngineDemo; // src: client.dll:0x118e828

struct CClientPlayerInventory {
    void* m_pVtbl;           // +0x00
    GCSDK::SOID_t m_OwnerID; // +0x08

    GCSDK::SOID_t GetOwner() const { return m_OwnerID; }
    class CClientEconSOCData* GetSOCDataForItem(uint64_t ulItemID); // src: client.dll:0x8f5f70
};
static_assert(offsetof(CClientPlayerInventory, m_OwnerID) == 0x08, "m_OwnerID");

class IClientEconInventoryMgr {
public:
    virtual void Im00(); virtual void Im01(); virtual void Im02(); virtual void Im03();
    virtual void Im04(); virtual void Im05(); virtual void Im06(); virtual void Im07();
    virtual void Im08(); virtual void Im09(); virtual void Im10(); virtual void Im11();
    virtual void Im12(); virtual void Im13(); virtual void Im14(); virtual void Im15();
    virtual void Im16(); virtual void Im17(); virtual void Im18(); virtual void Im19();
    virtual void Im20(); virtual void Im21(); virtual void Im22(); virtual void Im23();
    virtual void Im24(); virtual void Im25(); virtual void Im26(); virtual void Im27();
    virtual void Im28(); virtual void Im29(); virtual void Im30(); virtual void Im31();
    virtual void Im32(); virtual void Im33(); virtual void Im34(); virtual void Im35();
    virtual void Im36(); virtual void Im37(); virtual void Im38(); virtual void Im39();
    virtual CClientPlayerInventory* GetInventoryForAccount(uint32_t unAccountID, bool bCreate); // slot 40 (+0x140)
    virtual void Im41(); virtual void Im42();
    virtual CClientPlayerInventory* GetLocalInventory(); // slot 43 (+0x158)
};
extern IClientEconInventoryMgr g_ClientEconInventoryMgr; // src: client.dll:0x10aef80

class IEconClientItemInterface {
public:
    virtual void Ei00(); virtual void Ei01(); virtual void Ei02(); virtual void Ei03();
    virtual void Ei04(); virtual void Ei05(); virtual void Ei06(); virtual void Ei07();
    virtual void Ei08(); virtual void Ei09(); virtual void Ei10(); virtual void Ei11();
    virtual void Ei12(); virtual void Ei13();
    virtual int32_t GetQuality();                      // slot 14 (+0x70)
    virtual style_index_t GetStyle();                  // slot 15 (+0x78)
    virtual uint8_t GetFlags8();                       // slot 16 (+0x80)
    virtual int32_t GetOrigin88();                     // slot 17 (+0x88)
    virtual uint16_t GetQuantity16();                  // slot 18 (+0x90)
    virtual void Ei19();
    virtual uint32_t GetSlotA0();                      // slot 20 (+0xa0)
    virtual uint32_t GetSlotA8();                      // slot 21 (+0xa8)
    virtual void Ei22();
    virtual bool IsInUse();                            // slot 23 (+0xb8)
    virtual bool IsEquippedForClass(int32_t nClass);   // slot 24 (+0xc0)
    virtual bool MatchesPredicate(const void* pPred);  // slot 25 (+0xc8)
    virtual void Ei26();
    virtual uint32_t GetFlagsD8();                     // slot 27 (+0xd8)
};

class CClientEconSOCData : public IEconAttrSOCPrimary, public IEconClientItemInterface {};

class C_EconItemView : public CEconItemView {
public:
    // forceinline: C_EconItemView::GetSOCData inlined across client C_EconItemView SOC query methods
    __forceinline CClientEconSOCData* GetClientSOCData() const {
        if (m_pSOCData) {
            return reinterpret_cast<CClientEconSOCData*>(m_pSOCData);
        }
        IClientEconInventoryMgr* pMgr = &g_ClientEconInventoryMgr;
        if (!g_pClientEngineDemo->IsPlayingDemo()) {
            if (pMgr->GetLocalInventory()->GetOwner().GetAccountID() == static_cast<uint32_t>(m_iAccountID)) {
                return pMgr->GetLocalInventory()->GetSOCDataForItem(GetItemID().m_ulID);
            }
        }
        CClientPlayerInventory* pInv = pMgr->GetInventoryForAccount(static_cast<uint32_t>(m_iAccountID), true);
        if (pInv) {
            return pInv->GetSOCDataForItem(GetItemID().m_ulID);
        }
        return nullptr;
    }

    int32_t GetEntityQuality() const;                  // client.dll:0x9315e0 (468 B)
    style_index_t GetStyle() const override;           // client.dll:0x9317c0 (300 B, 3ch)
    uint8_t GetFlagsCombined() const;                  // client.dll:0x9318f0 (446 B)
    int32_t GetOriginWithOverride() const;             // client.dll:0x931ab0 (456 B, 4ch)
    uint32_t GetQuantity16() const;                    // client.dll:0x931c80 (253 B)
    uint32_t GetItemOriginA0() const;                  // client.dll:0x931d80 (440 B)
    uint32_t GetItemCustomDescFlags() const;           // client.dll:0x931f40 (440 B)
    bool IsItemInUse() const;                          // client.dll:0x933510 (454 B)
    bool IsItemEquippedForClass(int32_t nClass) const; // client.dll:0x9336e0 (472 B)
    bool CheckItemPredicate(const void* pPred) const;  // client.dll:0x9338c0 (460 B)
    uint32_t GetItemFlags() const;                     // client.dll:0x8dbaa0 (440 B)
};

// client.dll:0x9315e0 (468 B)
int32_t C_EconItemView::GetEntityQuality() const {
    if (GetClientSOCData()) {
        return GetClientSOCData()->GetQuality();
    }
    if (GetItemDefIndex() != -1) {
        return m_iEntityQuality;
    }
    return 0;
}

// client.dll:0x9317c0 (300 B, 3 chunks)
style_index_t C_EconItemView::GetStyle() const {
    if (INVALID_STYLE_INDEX != static_cast<uint8_t>(m_nOverrideStyle)) {
        return style_index_t(static_cast<uint8_t>(m_nOverrideStyle));
    }
    if (CClientEconSOCData* pSOC = GetClientSOCData()) {
        return pSOC->GetStyle();
    }
    return style_index_t(0);
}

// client.dll:0x9318f0 (446 B)
uint8_t C_EconItemView::GetFlagsCombined() const {
    return (GetClientSOCData() ? GetClientSOCData()->GetFlags8() : false) | static_cast<uint8_t>(m_unClientFlags);
}

// client.dll:0x931ab0 (456 B, 4 chunks)
int32_t C_EconItemView::GetOriginWithOverride() const {
    if (m_unOverrideOrigin != 0x2cu) {
        return static_cast<int32_t>(m_unOverrideOrigin);
    }
    if (GetClientSOCData()) {
        return GetClientSOCData()->GetOrigin88();
    }
    return -1;
}

// client.dll:0x931c80 (253 B)
uint32_t C_EconItemView::GetQuantity16() const {
    if (CClientEconSOCData* pSOC = GetClientSOCData()) {
        return pSOC->GetQuantity16();
    }
    return static_cast<uint16_t>(m_iEntityQuantity);
}

// client.dll:0x931d80 (440 B)
uint32_t C_EconItemView::GetItemOriginA0() const {
    if (GetClientSOCData()) {
        return GetClientSOCData()->GetSlotA0();
    }
    return 0;
}

// client.dll:0x931f40 (440 B)
uint32_t C_EconItemView::GetItemCustomDescFlags() const {
    if (GetClientSOCData()) {
        return GetClientSOCData()->GetSlotA8();
    }
    return 0;
}

// client.dll:0x933510 (454 B)
bool C_EconItemView::IsItemInUse() const {
    return GetClientSOCData() && GetClientSOCData()->IsInUse();
}

// client.dll:0x9336e0 (472 B)
bool C_EconItemView::IsItemEquippedForClass(int32_t nClass) const {
    return GetClientSOCData() && GetClientSOCData()->IsEquippedForClass(nClass);
}

// client.dll:0x9338c0 (460 B)
bool C_EconItemView::CheckItemPredicate(const void* pPred) const {
    if (GetClientSOCData()) {
        return GetClientSOCData()->MatchesPredicate(pPred);
    }
    return false;
}

// client.dll:0x8dbaa0 (440 B)
uint32_t C_EconItemView::GetItemFlags() const {
    if (GetClientSOCData()) {
        return GetClientSOCData()->GetFlagsD8();
    }
    return 0;
}
