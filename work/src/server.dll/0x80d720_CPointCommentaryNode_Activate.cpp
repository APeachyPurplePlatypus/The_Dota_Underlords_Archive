// src: RTTI (.?AVCPointCommentaryNode@@ slot 9 in server.dll);
//      public Source SDK game/server/commentarysystem.cpp (CPointCommentaryNode::Activate);
//      str ("%s: %s could not find viewtarget %s.\n", "%s: %s could not find viewposition %s.\n").
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/entity_handle_parts.h"
#include "source2/entity_instance_iter.h"
#include "source2/server_commentary_system.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_point_commentary.h"

static inline CBaseEntity* FindEntityByName(CBaseEntity* pStart, CUtlSymbolLarge iszName, CBaseEntity* pSearchingEntity) {
    EntityInstanceByNameIter_t iter(pStart, iszName, pSearchingEntity, nullptr, nullptr, nullptr, ENTITY_ITER_OVER_ACTIVE);
    return static_cast<CBaseEntity*>(iter.Next());
}

// server.dll:0x80d720 (845 B)
void CPointCommentaryNode::Activate(int nActivateType) {
    int32_t nNodeCount = g_pCommentarySystem->m_iCommentaryNodeCount;
    if (m_iNodeNumberMax != nNodeCount) {
        NetworkStateChanged(offsetof(CPointCommentaryNode, m_iNodeNumberMax), -1, ChangeAccessorFieldPathIndex_t());
        m_iNodeNumberMax = nNodeCount;
    }

    if (m_iszViewTarget.m_pString != nullptr) {
        CBaseEntity* pTarget = FindEntityByName(nullptr, m_iszViewTarget, this);
        SetHandlePartsFromEntity(m_hViewTarget, pTarget);
        if (!EntityInstanceFromHandle(g_pEntityList, m_hViewTarget)) {
            const char* pszViewTarget = m_iszViewTarget.m_pString ? m_iszViewTarget.m_pString : "";
            const char* pszDebugName = Server_CommentaryGetDebugName(m_pEntity);
            const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
            Warning("%s: %s could not find viewtarget %s.\n", pszClassname, pszDebugName, pszViewTarget);
        }
    }

    if (m_iszViewPosition.m_pString != nullptr) {
        CBaseEntity* pViewPos = FindEntityByName(nullptr, m_iszViewPosition, this);
        if (EntityInstanceFromHandle(g_pEntityList, m_hViewPosition) != pViewPos) {
            NetworkStateChanged(offsetof(CPointCommentaryNode, m_hViewPosition), -1, ChangeAccessorFieldPathIndex_t());
            SetHandlePartsFromEntity(m_hViewPosition, pViewPos);
        }
        if (!EntitySystemInstance(EntitySystemHandle(m_hViewPosition))) {
            const char* pszViewPosition = m_iszViewPosition.m_pString ? m_iszViewPosition.m_pString : "";
            const char* pszDebugName = Server_CommentaryGetDebugName(m_pEntity);
            const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
            Warning("%s: %s could not find viewposition %s.\n", pszClassname, pszDebugName, pszViewPosition);
        }
    }

    CBaseAnimating::Activate(nActivateType);
}
