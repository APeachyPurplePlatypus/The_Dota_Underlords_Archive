// src: RTTI (.?AVC_EconWearable@@ in client.dll)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_EconWearable Wave 14 method (1 RVA in client.dll, +85 B):
//   C_EconWearable::ReleaseWearableComponent (0x936280, 85 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

class IWearableSubComponent {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08();
    virtual void ReleaseComponent(); // slot 9 (+0x48)
};

struct WearableComponentHolder_t {
    uint64_t m_nReserved00;               // +0x00
    IWearableSubComponent* m_pSubComp;    // +0x08
};
static_assert(offsetof(WearableComponentHolder_t, m_pSubComp) == 0x08, "m_pSubComp offset");

struct WearableClassDesc_t {
    uint8_t m_OpaqueHead[0x58];    // +0x00..+0x58 // RULE-EXCEPTION: filler-member, opaque CEntityClass prefix before m_pComponentOffsets (+0x58)
    uint16_t* m_pComponentOffsets; // +0x58
};
static_assert(offsetof(WearableClassDesc_t, m_pComponentOffsets) == 0x58, "m_pComponentOffsets offset");

extern int32_t g_nWearableComponentIndex; // src: client.dll:0x10a9940

static inline WearableComponentHolder_t* GetWearableComponent(CEntityIdentity* pIdent) {
    uint8_t* pInst = reinterpret_cast<uint8_t*>(pIdent->m_pInstance);
    if (pInst) {
        WearableClassDesc_t* pClass = static_cast<WearableClassDesc_t*>(pIdent->m_pClass);
        uint16_t nOffset = pClass->m_pComponentOffsets[g_nWearableComponentIndex];
        if (nOffset != 0xFFFFu) {
            return *reinterpret_cast<WearableComponentHolder_t**>(pInst + nOffset);
        }
    }
    return nullptr;
}

// client.dll:0x936280 (85 B)
int32_t C_EconWearable::ReleaseWearableComponent() {
    WearableComponentHolder_t* pComp = GetWearableComponent(m_pEntity);
    pComp->m_pSubComp->ReleaseComponent();
    return 0;
}
