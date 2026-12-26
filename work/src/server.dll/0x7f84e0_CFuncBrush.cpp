// src: RTTI (.?AVCFuncBrush@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_func_brush_ent.h);
//      str ("angles: %g %g %g");
//      imp (tier0.dll!V_snprintf);
//      reads server_trigger.h read-only.
// Reconstructed Source 2 server CFuncBrush methods (2 RVAs / 303 B):
//   CreateVPhysics (0x7f84e0, 73 B), DrawDebugTextOverlays (0x893690, 230 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_func_brush_ent.h"

// server.dll:0x7f84e0 (73 B)
bool CFuncBrush::CreateVPhysics() {
    int32_t nCollisionGroup = (!GetCollisionProp())
        ? 4
        : static_cast<int32_t>(GetCollisionProp()->m_CollisionGroup);
    CollisionProp_SetSolidParams(&m_Collision, 3, nCollisionGroup, 0);
    return true;
}

// server.dll:0x893690 (230 B)
int32_t CFuncBrush::DrawDebugTextOverlays(uint64_t nOverlayBits, uint32_t nFlags) {
    int32_t nOffset = TriggerBase_DrawDebugTextOverlays(this, nOverlayBits, nFlags);
    if ((nOverlayBits & 1u) && (nFlags & 0x4000u)) {
        char szText[512];
        CGameSceneNode* pNode = m_pGameSceneNode;
        V_snprintf(szText, sizeof(szText), "angles: %g %g %g", pNode->m_angRotation.x, pNode->m_angRotation.y, pNode->m_angRotation.z);
        g_pTriggerEntityTextOverlay->AddEntityText(this, nOffset, szText, 0.0, 255, 255, 255, 255);
        ++nOffset;
    }
    return nOffset;
}
