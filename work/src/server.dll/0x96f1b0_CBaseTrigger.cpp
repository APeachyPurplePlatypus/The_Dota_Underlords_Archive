// src: RTTI (.?AVCBaseTrigger@@ in server.dll);
//      str (`"State: Enabled"`, `"State: Disabled"`);
//      imp:tier0.dll!g_pMemAlloc, imp:tier0.dll!_V_strncpy;
//      schema (work/schemas/server.dll.json via work/include/source2/server_trigger.h)
// Reconstructed Source 2 server CBaseTrigger methods (2 RVAs / 440 B):
//   FireToggleOutput (0x96f1b0, 106 B), DrawDebugTextOverlays (0x96f670, 334 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_trigger.h"

// server.dll:0x96f1b0 (106 B)
void CBaseTrigger::FireToggleOutput() {
    if (!m_bDisabled) {
        if (m_hTouchingEntities.m_Size != 0) {
            m_OnTouching.FireOutput(this, this);
        } else {
            m_OnNotTouching.FireOutput(this, this);
        }
    }
}

static inline ITriggerModelBounds* Trigger_GetModelBoundsInterface(const CBaseEntity* pEnt) {
    if (pEnt->m_CBodyComponent) {
        CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(
            pEnt->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
        if (pSkel) {
            return static_cast<ITriggerModelBounds*>(static_cast<void*>(pSkel->m_modelState.m_pVPhysicsAggregate));
        }
    }
    return nullptr;
}

// server.dll:0x96f670 (334 B)
int32_t CBaseTrigger::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nTextOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) != 0 && (nFlags & 0x4000u) != 0) {
        const char* pszState =
            ((m_Collision.m_collisionAttribute.m_nCollisionFunctionMask & 3) != 0 &&
             m_Collision.m_nSolidType != 0)
                ? "State: Enabled"
                : "State: Disabled";
        char szText[256];
        _V_strncpy(szText, pszState, 255);
        g_pTriggerEntityTextOverlay->AddEntityText(this, nTextOffset, szText, 0.0, 255, 255, 255, 255);

        Vector aBounds[2];
        Trigger_GetModelBoundsInterface(this)->GetModelBounds(aBounds);
        g_pTriggerDebugOverlay->AddBoxOverlayRGBA(
            g_TriggerVec3Origin,
            aBounds[0],
            aBounds[1],
            g_TriggerQAngleZero,
            255,
            0,
            0,
            10,
            static_cast<double>(0.01023f));
        ++nTextOffset;
    }
    return nTextOffset;
}
