// src: RTTI (.?AVCTriggerBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger_brush.h);
//      str (`"func_pushable"`, `""`);
//      imp (tier0.dll!g_pMemAlloc);
//      reads server_entities.h & tier0_memalloc.h read-only.
// Reconstructed Source 2 server CTriggerBrush methods (2 RVAs / 548 B):
//   StartTouch (0x8965b0, 274 B), EndTouch (0x8966d0, 274 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger_brush.h"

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

// server.dll:0x8965b0 (274 B, slot 117)
void CTriggerBrush::StartTouch(CBaseEntity* pOther) {
    int32_t iFilter = m_iInputFilter;
    if (iFilter) {
        if ((iFilter & 1) && pOther->IsPlayer()) {
            return;
        }
        if ((iFilter & 2) && (pOther->m_fFlags & 0x2000u)) {
            return;
        }
        if ((iFilter & 4) && TriggerBrush_FClassnameIs(pOther, "func_pushable")) {
            return;
        }
    }
    if ((m_iInputFilter & 8) != 0) {
        return;
    }
    {
        m_OnStartTouch.FireOutput(pOther, this);
    }
    if (!m_iDontMessageParent) {
        ITriggerBrushTouchReceiver* pParent = TriggerBrush_GetMoveParent(this);
        if (pParent) {
            pParent->StartTouch(pOther);
        }
    }
}

// server.dll:0x8966d0 (274 B, slot 119)
void CTriggerBrush::EndTouch(CBaseEntity* pOther) {
    int32_t iFilter = m_iInputFilter;
    if (iFilter) {
        if ((iFilter & 1) && pOther->IsPlayer()) {
            return;
        }
        if ((iFilter & 2) && (pOther->m_fFlags & 0x2000u)) {
            return;
        }
        if ((iFilter & 4) && TriggerBrush_FClassnameIs(pOther, "func_pushable")) {
            return;
        }
    }
    if ((m_iInputFilter & 8) != 0) {
        return;
    }
    {
        m_OnEndTouch.FireOutput(pOther, this);
    }
    if (!m_iDontMessageParent) {
        ITriggerBrushTouchReceiver* pParent = TriggerBrush_GetMoveParent(this);
        if (pParent) {
            pParent->EndTouch(pOther);
        }
    }
}
