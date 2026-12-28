// src: RTTI (.?AVC_BaseEntity@@ in client.dll, vtable 0xe628d8)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseEntity straight-line virtual methods (3 RVAs):
//   CheckNoInterpolationTick (0x7c6d00, 91 B), OnPostDataChanged (0x7c6c90, 105 B),
//   EstimateAbsVelocity (0x7cc940, 114 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

class IEngineClientEntity {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual float GetLastTimeStamp(); // slot 23 (+0xb8)
};
extern IEngineClientEntity* g_pEngineClientEntity; // src: client.dll:0x118e828

struct CEntityHelpers {
    static bool IsParentNoInterp(void* pParentEnt);                                           // src: client.dll:0x619c60
    static bool DispatchDataChangeEvent(C_BaseEntity* pEnt, int nUpdateType, uint64_t* pRef); // src: client.dll:0x81c820
};

// client.dll:0x7c6d00 (91 B)
bool C_BaseEntity::CheckNoInterpolationTick() {
    if (m_nNoInterpolationTick == g_pClientGlobalVars->m_nTickCount ||
        (m_pGameSceneNode->m_pParent && m_pGameSceneNode->m_pParent->m_pOwner &&
         CEntityHelpers::IsParentNoInterp(m_pGameSceneNode->m_pParent->m_pOwner))) {
        if (IsEntityInterpolating()) {
            ResetInterpolation(0);
        }
    }
    return false;
}

// client.dll:0x7c6c90 (105 B)
void C_BaseEntity::OnPostDataChanged(int nUpdateType) {
    if (CEntityHelpers::DispatchDataChangeEvent(this, nUpdateType, &m_DataChangeEventRef)) {
        OnDataChangedNotify(nUpdateType);
    }
    if (nUpdateType == 0) {
        m_flFirstReceivedTime = g_pEngineClientEntity->GetLastTimeStamp();
        OnFirstReceived();
    }
    m_bAnimTimeChanged = false;
    m_bSimulationTimeChanged = false;
}

// client.dll:0x7cc940 (114 B)
void C_BaseEntity::EstimateAbsVelocity(Vector* pOut) {
    if (this && IsPlayer() && static_cast<C_BasePlayer*>(this)->m_bIsLocalPlayer) {
        CalcAbsoluteVelocity();
        pOut->x = m_vecAbsVelocity.x;
        pOut->y = m_vecAbsVelocity.y;
        pOut->z = m_vecAbsVelocity.z;
        return;
    }
    m_CBodyComponent->m_pSceneNode->EstimateVelocity(pOut);
}
