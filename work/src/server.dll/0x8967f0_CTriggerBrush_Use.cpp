// src: RTTI .?AVCTriggerBrush@@ slot 114; public Source SDK game/server/triggers.cpp CTriggerBrush::Use.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_trigger_brush.h"

static inline bool TriggerBrush_FClassnameIs(CBaseEntity* pEntity, const char* pszClassname) {
    const char* pszDesigner = pEntity->m_pEntity->m_designerName;
    if (!pszDesigner) {
        pszDesigner = "";
    }
    return (pszDesigner == pszClassname) || (strcmp(pszDesigner, pszClassname) == 0);
}

static inline ITriggerBrushTouchReceiver* TriggerBrush_GetMoveParent(CBaseEntity* pSelf) {
    CGameSceneNode* pParentNode = pSelf->m_pGameSceneNode->m_pParent;
    return pParentNode ? static_cast<ITriggerBrushTouchReceiver*>(pParentNode->m_pOwner) : nullptr;
}



// src: public Source SDK CBaseEntity::Use
static inline void BaseUse(CBaseEntity* pSelf, CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    if (pSelf->m_pfnUse != nullptr) {
        (pSelf->*pSelf->m_pfnUse)(pActivator, pCaller, useType, value);
    } else {
        CGameSceneNode* pParentNode = pSelf->m_pGameSceneNode->m_pParent;
        CBaseEntity* pParent = pParentNode ? static_cast<CBaseEntity*>(pParentNode->m_pOwner) : nullptr;
        if (pParent)
            pParent->Use(pActivator, pCaller, useType, value);
    }
}

// server.dll:0x8967f0 (368 B)
void CTriggerBrush::Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value) {
    int32_t iFilter = m_iInputFilter;
    if (iFilter) {
        if ((iFilter & 1) && pActivator->IsPlayer())
            return;
        if ((iFilter & 2) && (pActivator->m_fFlags & 0x2000u))
            return;
        if ((iFilter & 4) && TriggerBrush_FClassnameIs(pActivator, "func_pushable"))
            return;
    }
    if ((m_iInputFilter & 16) != 0)
        return;
    {
        m_OnUse.FireOutput(pActivator, this);
    }
    if (!m_iDontMessageParent)
        BaseUse(this, pActivator, pCaller, useType, value);
}
