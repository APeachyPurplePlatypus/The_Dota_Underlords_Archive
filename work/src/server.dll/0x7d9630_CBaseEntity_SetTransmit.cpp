// src: RTTI - CBaseEntity slot 69 (SetTransmit / MarkForTransmit), server.dll 0x7d9630 (408 B).
// src: public Source SDK baseentity.cpp CBaseEntity::SetTransmit + Source 2 CNetworkTransmitComponent PVS refresh.
#include "source2/server_entities.h"
#include "source2/entity_spawner.h"
#include "source2/mathlib/vector_inlines.h"

struct CTransmitBitVec {
    bool Get(uint32_t nBit) const {
        const uint32_t* pInt = m_Ints + (nBit >> 5);
        return (*pInt & (1 << (nBit & 31))) != 0;
    }
    void Set(int nBit) {
        uint32_t* pInt = m_Ints + (nBit >> 5);
        *pInt |= (1 << (nBit & 31));
    }
    uint32_t m_Ints[1];
};

struct CTransmitInfo {
    void* m_pClientEnt;                 // +0x00
    CTransmitBitVec* m_pTransmitEdict;  // +0x08
    CTransmitBitVec* m_pTransmitAlways; // +0x10
};

class IPVSManagerBox {
public:
    virtual void* GetPVS(uint32_t nWorldId) = 0;
    virtual int32_t FindAreasForBox(uint32_t nWorldId, uint32_t* pAreas, int32_t nMaxAreas, const Vector* pMins, const Vector* pMaxs) = 0;
};

extern CEntitySystem* g_pEntitySystem; // src: server.dll:0x12538a0
extern IPVSManagerBox* g_pPVSManager;  // src: server.dll:0x12ba2e0
extern void CollisionProp_WorldSpaceSurroundingBounds(CCollisionProperty* pProp, Vector* pVecMins, Vector* pVecMaxs); // src: server.dll:0x806340

inline int EntityIndexInt(const CBaseEntity* pEntity) {
    CEntityIndex entIndex = pEntity->GetEntityIndex();
    return entIndex.Get();
}

void CBaseEntity::MarkForTransmit(void* pInfo, bool bForce) {
    CTransmitInfo* pTransmit = static_cast<CTransmitInfo*>(pInfo);
    int nEntIndex = EntityIndexInt(this);
    if (pTransmit->m_pTransmitEdict->Get(nEntIndex))
        return;

    pTransmit->m_pTransmitEdict->Set(nEntIndex);

    CBaseEntity* pParent = SceneNodeOwner(m_pGameSceneNode->m_pParent);
    if (pTransmit->m_pTransmitAlways) {
        if (bForce || pParent) {
            pTransmit->m_pTransmitAlways->Set(nEntIndex);
        } else {
            EntityIndexInt(this);
            uint32_t nFlags = m_NetworkTransmitComponent.m_nTransmitFlags;
            if (nFlags & 0x20) {
                m_NetworkTransmitComponent.m_nTransmitFlags = nFlags & ~0x20u;
                CCollisionProperty* pCollision = m_NetworkTransmitComponent.m_pOuter->GetCollisionProp();
                if (pCollision) {
                    Vector vecWorldMins;
                    Vector vecWorldMaxs;
                    CollisionProp_WorldSpaceSurroundingBounds(pCollision, &vecWorldMins, &vecWorldMaxs);
                    uint32_t nWorldId = GetActiveSpawnGroup(g_pEntitySystem);
                    m_NetworkTransmitComponent.m_nTransmitAreaCount =
                        g_pPVSManager->FindAreasForBox(nWorldId, m_NetworkTransmitComponent.m_aTransmitAreas, 64, &vecWorldMins, &vecWorldMaxs);
                    m_NetworkTransmitComponent.m_vecTransmitCenter = (vecWorldMins + vecWorldMaxs) * 0.5f;
                }
            }
            return;
        }
    }

    if (pParent) {
        pParent->MarkForTransmit(pInfo, bForce);
    }
}
