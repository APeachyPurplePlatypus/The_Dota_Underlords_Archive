// src: RTTI (.?AVC_PointHintUi@@, .?AVC_PointClientUIWorldPanel@@, .?AVC_BaseModelEntity@@ in client.dll)
//      schema (work/schemas/client.dll.json C_PointClientUIWorldPanel sizeof 2344, C_PointHintUi sizeof 2496)
//      str "particles/gameui/particle_line_ui.vpcf" @ 0xd01f60,
//          "Attempted to find unknown particle system \"%s\"\n" @ 0xe8d3b8
//      imp tier0.dll!V_GetFileExtension, tier0.dll!Warning
// Reconstructed Source 2 C_PointHintUi method (client.dll, 1 RVA / +137 B):
//   Precache (0x0849c0, 137 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_point_hint_ui.h"

// client.dll:0x0849c0 (137 B)
void C_PointHintUi::Precache(CHintPrecacheContext* pCtx) {
    HintEntityInstance_Precache(this, pCtx);
    IHintResourcePrecacher* pRes = pCtx->m_pPrecacher;
    if (!pRes) {
        pRes = g_pHintEntitySystem->m_pDefaultPrecacher;
    }
    if (!pRes->IsComplete()) {
        if (V_GetFileExtension("particles/gameui/particle_line_ui.vpcf") ||
            V_GetFileExtension("particles/gameui/particle_line_ui.vpcf")) {
            pRes->Precache("particles/gameui/particle_line_ui.vpcf");
        } else {
            Warning("Attempted to find unknown particle system \"%s\"\n", "particles/gameui/particle_line_ui.vpcf");
        }
    }
}
