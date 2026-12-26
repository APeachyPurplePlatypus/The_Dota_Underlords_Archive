// src: RTTI (.?AVCOrnamentProp@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_ornament_prop.h);
//      str ("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n");
//      imp (tier0.dll!Warning);
//      reads server_devtest.h and server_entities.h read-only.
// Reconstructed Source 2 server COrnamentProp methods (2 RVAs / 371 B):
//   Spawn (0x922850, 48 B), Activate (0x9229a0, 323 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_ornament_prop.h"

static int32_t s_nOrnamentUpdateTransmitDepth; // src: server.dll:0x1298bdc

// server.dll:0x922850 (48 B)
void COrnamentProp::Spawn() {
    Server_OrnamentBaseUpdateOnRemove(this);
    if (m_bCreateNavObstacle) {
        UpdateNavObstacle();
    }
    DetachFromOwner();
}

// forceinline: Source 2 CEntityInstance::FindComponent<CBodyComponent>() inline lookup in server.dll:0x9229a0
static __forceinline CBodyComponentServer* FindOrnamentBodyComponent(CEntityIdentity* pId) {
    void* pInst = pId->m_pInstance;
    if (pInst) {
        CEntityClass* pClass = static_cast<CEntityClass*>(pId->m_pClass);
        uint16_t nOff = pClass->m_ComponentOffsets[g_nBodyComponentSlotIndex].m_nOffset;
        if (nOff != 0xffffu) {
            char* pBase = static_cast<char*>(pInst);
            CBodyComponentServer* pSlot = nullptr;
            memcpy(&pSlot, pBase + nOff, sizeof(pSlot));
            return pSlot;
        }
    }
    return nullptr;
}

// server.dll:0x9229a0 (323 B)
void COrnamentProp::Activate(int nActivateType) {
    Server_OrnamentBaseActivate(this, nActivateType);
    if (m_takedamage == 0 && m_iHealth != 0) {
        CBodyComponentServer* pBody = FindOrnamentBodyComponent(m_pEntity);
        CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
        const char* pszModel = (pSkel && pSkel->m_modelState.m_ModelName.m_pString) ? pSkel->m_modelState.m_ModelName.m_pString : "";
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("%s has a health specified in model '%s'. Use prop_physics or prop_dynamic instead.\n", pszName, pszModel);
    }
    if (m_initialOwner.m_pString) {
        COrnamentEntityByNameIter iter(nullptr, m_initialOwner.m_pString, this, nullptr, nullptr, nullptr, 0);
        CBaseEntity* pOwner = iter.Next();
        if (pOwner) {
            SetEffects(static_cast<int>(m_fEffects & ~0x20u));
            m_NetworkTransmitComponent.m_nTransmitFlags |= 0x60u;
            if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
                ++s_nOrnamentUpdateTransmitDepth;
                UpdateTransmitState();
                --s_nOrnamentUpdateTransmitDepth;
            }
            Server_OrnamentAttachToOwner(this, pOwner, true);
        }
    }
}
