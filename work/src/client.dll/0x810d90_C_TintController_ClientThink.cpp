// src: RTTI (.?AVC_TintController@@ vtable slot 126 ClientThink, client.dll:0x810d90, 325 B across 3 unwind chunks)
//      schema C_BaseModelEntity::m_ClientOverrideTint (+0x6e0), m_bUseClientOverrideTint (+0x6e4)

#include "source2/client_tint_controller.h"
#include "source2/entity_kv_ops_p27.h"

static constexpr float CLIENT_THINK_NEVER = -1.0f;

static inline void SetUseClientOverrideTint(C_BaseModelEntity* pModel, bool bUse) {
    if (pModel->m_bUseClientOverrideTint != bUse) {
        pModel->m_bUseClientOverrideTint = bUse;
        BaseModelEntity_UpdateClientOverrideTint(pModel);
    }
}

static inline void SetClientOverrideTint(C_BaseModelEntity* pModel, uint32_t clrTint) {
    if (clrTint != pModel->m_ClientOverrideTint) {
        pModel->m_ClientOverrideTint = clrTint;
        BaseModelEntity_UpdateClientOverrideTint(pModel);
    }
}

// client.dll:0x810d90 (325 B)
void C_TintController::ClientThink() {
    int nCount = m_vecTintedEntities.Count();
    for (int i = 0; i < nCount; ++i) {
        TintedEntity_t* pEntry = &m_vecTintedEntities[i];
        if (!pEntry) {
            continue;
        }
        CEntityTargetMatcher matcher(nullptr, pEntry->m_szEntityName, nullptr, nullptr, nullptr, nullptr, 0);
        C_BaseEntity* pEntity = static_cast<C_BaseEntity*>(matcher.Next());
        if (!pEntity) {
            continue;
        }
        C_BaseModelEntity* pModel = dynamic_cast<C_BaseModelEntity*>(pEntity);
        if (!pModel) {
            continue;
        }
        SetUseClientOverrideTint(pModel, true);
        SetClientOverrideTint(pModel, pEntry->m_clrTint);
    }

    g_TintControllerThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(0u), &TintController_ClientThinkThunk, CLIENT_THINK_NEVER);
}
