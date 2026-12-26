// src: RTTI (.?AVCPointCommentaryNode@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_commentary.h);
//      str ("models/extras/info_speech.vmdl", "%s: %s has no commentary file.\n",
//           "Attempted to find unknown particle system \"%s\"\n");
//      imp (tier0.dll!V_GetFileExtension, tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointCommentaryNode methods (1 RVA / 248 B):
//   Precache (0x80da70, 248 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_commentary.h"

// server.dll:0x80da70 (248 B)
void CPointCommentaryNode::Precache(CCommentaryPrecacheContext* pCtx) {
    Server_CommentaryPrecacheModel(this, pCtx, "models/extras/info_speech.vmdl", 0u);
    if (!m_iszCommentaryFile.m_pString) {
        const char* pszDebugName = Server_CommentaryGetDebugName(m_pEntity);
        const char* pszClassname = m_pEntity->m_designerName;
        Warning("%s: %s has no commentary file.\n", pszClassname ? pszClassname : "", pszDebugName);
    }
    Server_CommentaryBasePrecache(this, pCtx);
    const char* pszParticle = GetParticleEffectName();
    if (pszParticle && pszParticle[0] != '\0') {
        ICommentaryPrecacher* pPrecacher = pCtx->m_pPrecacher;
        if (!pPrecacher) {
            pPrecacher = g_pCommentaryEntitySystem->m_pPrecacher;
        }
        if (!pPrecacher->IsComplete()) {
            if (V_GetFileExtension(pszParticle) || V_GetFileExtension(pszParticle)) {
                pPrecacher->AddParticleSystem(pszParticle);
            } else {
                Warning("Attempted to find unknown particle system \"%s\"\n", pszParticle);
            }
        }
    }
    AnimSlot220();
}
