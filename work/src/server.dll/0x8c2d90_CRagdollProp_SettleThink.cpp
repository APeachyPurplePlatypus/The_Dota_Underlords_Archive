// src: RTTI (.?AVCRagdollProp@@ in server.dll);
//      datadesc (server.dll:0x8bd640 lists "SettleThink" -> server.dll:0x8c2d90);
//      schema (work/schemas/server.dll.json: CRagdollProp::m_ragdoll +0x7a8, m_allAsleep +0x820);
//      public Source SDK physics_prop_ragdoll.cpp (CRagdollProp::SettleThink).
// Reconstructed CRagdollProp::SettleThink (server.dll:0x8c2d90, 242 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/server_entity_think.h"
#include "source2/ragdoll_shared.h"

namespace {
class IRagdollSleepNotifier {
public:
    virtual void OnRagdollAwake() = 0; // src: guess - slot 0 called when a ragdoll element is awake (server.dll:0x8c2e09)
};

// Typed layout of CRagdollProp +0x910..+0x950 (m_bValidatePoweredRagdollPose[64] in frozen server_entities.h;
// verified from CRagdollProp::CRagdollProp ctor at server.dll:0x8bfefc..0x8bffc5).
struct CRagdollPoseValidation {
    bool m_bValidatePoweredRagdollPose;      // +0x00 (+0x910)
    CUtlVectorRaw m_vecPoseHistoryA;         // +0x08 (+0x918)
    CUtlVectorRaw m_vecPoseHistoryB;         // +0x20 (+0x930)
    IRagdollSleepNotifier* m_pSleepNotifier; // +0x38 (+0x948)
};
static_assert(sizeof(CRagdollPoseValidation) == 64, "CRagdollPoseValidation size");
static_assert(offsetof(CRagdollPoseValidation, m_pSleepNotifier) == 0x38, "CRagdollPoseValidation::m_pSleepNotifier");

} // namespace

void CRagdollProp_UpdateNetworkData(CRagdollProp* pSelf); // src: guess - server.dll:0x8c2330
void Entity_SetThink(CBaseEntity* pSelf, void (*pfnThink)(CRagdollProp*), float flNextThink, ThinkContextToken context, void* pExtra); // src: server.dll:0x3a5850

// server.dll:0x8c2d90 (242 B)
// Free function because frozen server_entities.h does not declare CRagdollProp::SettleThink yet.
void CRagdollProp_SettleThink(CRagdollProp* pSelf) {
    for (int i = 0; i < pSelf->m_ragdoll.list.m_Size; ++i) {
        IPhysicsObjectBody* pObj = RagdollElementObject(pSelf->m_ragdoll, i);
        if (pObj && !pObj->IsAsleep()) {
            IRagdollSleepNotifier* pNotifier =
                reinterpret_cast<CRagdollPoseValidation*>(pSelf->m_bValidatePoweredRagdollPose)->m_pSleepNotifier;
            pSelf->m_allAsleep = false;
            if (pNotifier) {
                pNotifier->OnRagdollAwake();
            }
            CRagdollProp_UpdateNetworkData(pSelf);
            CGlobalVarsBase* pGlobals = gpGlobals;
            float flCurTime = !pGlobals ? 0.0f : pGlobals->GetCurTime();
            Entity_SetThink(pSelf, &CRagdollProp_SettleThink, static_cast<float>(flCurTime + 0.1), ThinkContextToken(0x14e913fcu), nullptr);
            return;
        }
    }
    pSelf->m_allAsleep = true;
}
