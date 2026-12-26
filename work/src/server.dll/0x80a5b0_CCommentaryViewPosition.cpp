// src: RTTI (.?AVCCommentaryViewPosition@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_commentary_view_position.h);
//      str ("materials/sprites/redglow1.vmat", "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_sprite.h read-only.
// Reconstructed Source 2 server CCommentaryViewPosition method (1 RVA / 86 B):
//   Precache (0x80a5b0, 86 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_commentary_view_position.h"

// server.dll:0x80a5b0 (86 B)
void CCommentaryViewPosition::Precache(CommentaryViewPosDetail::CEntityPrecacheArg* pArg) {
    CommentaryViewPosDetail::IMaterialPrecacheContext* pCtx = pArg->m_pContext;
    if (!pCtx) {
        pCtx = CommentaryViewPosDetail::g_pPrecacheFallback->m_pDefaultCtx;
    }
    if (!CommentaryViewPosDetail::V_GetFileExtension("materials/sprites/redglow1.vmat")) {
        CommentaryViewPosDetail::Warning(
            "precache_shared.cpp PrecacheMaterial:: path '%s' missing extension!\n",
            "materials/sprites/redglow1.vmat");
    }
    pCtx->AddMaterial("materials/sprites/redglow1.vmat");
}
