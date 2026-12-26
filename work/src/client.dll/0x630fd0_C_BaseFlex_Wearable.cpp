// src: RTTI (.?AVC_BaseFlex@@ in client.dll, vtable 0xe61dd8; .?AVC_EconWearable@@, vtable 0xeb9518)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseFlex & C_EconWearable straight-line virtual methods (2 RVAs):
//   C_BaseFlex::OnFlexPostDataChanged (0x630fd0, 148 B, slot 9),
//   C_EconWearable::OnWearableDataChanged (0x9362f0, 141 B, slot 86).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CClientThinkList {
    void SetNextClientThink(CBaseHandle hEnt, int nContext, void (*pfnThink)(), float flNextThink); // src: client.dll:0x823c30
};
extern CClientThinkList g_ClientThinkList; // src: client.dll:0x10bda30

struct CFlexHelpers {
    static uint32_t GetModelFlags(void* pModel);                                        // src: client.dll:0xaef220
    static void BaseModelOnDataChanged(C_BaseModelEntity* pEnt, uint32_t nUpdateType);  // src: client.dll:0x5ff350
    static void ClientThinkVirtualThunk();                                              // src: client.dll:0x08fbfc
};

// client.dll:0x630fd0 (148 B, slot 9)
void C_BaseFlex::OnFlexPostDataChanged(uint32_t nUpdateType) {
    CFlexHelpers::BaseModelOnDataChanged(this, nUpdateType);
    AddToEntityList(1, 0);
    if (nUpdateType > 1) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((CFlexHelpers::GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
    InitPhonemeStrings();
    if (nUpdateType == 2) {
        BaseFlexPostDataA();
        BaseFlexPostDataB();
    }
}

// client.dll:0x9362f0 (141 B, slot 86)
void C_EconWearable::OnWearableDataChanged(int nUpdateType) {
    if (nUpdateType == 0) {
        m_bParticleSystemsCreated = false;
        m_bAttachmentDirty = true;
    }
    BaseAnimatingOnDataChanged(nUpdateType);
    GetAttributeContainer()->OnDataChanged(nUpdateType);
    if (nUpdateType == 0) {
        g_ClientThinkList.SetNextClientThink(GetEntityHandle(), 0, &CFlexHelpers::ClientThinkVirtualThunk, -1293.0f);
    }
    OnShadowEffectChanged();
}
