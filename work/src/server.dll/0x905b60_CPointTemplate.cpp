// src: RTTI (.?AVCPointTemplate@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_point_template.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n", "defaultSession");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CPointTemplate methods (2 RVAs / 419 B):
//   Spawn (0x905b60, 243 B), Precache (0x905cd0, 176 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_point_template.h"

// server.dll:0x905b60 (243 B)
void CPointTemplate::Spawn(CEntityKeyValues* pKV) {
    if (Server_PointTemplateKVHasKey(pKV, 0xB20E433Du)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_PointTemplateKVRemoveKey(pKV, 0xB20E433Du);
    }
    if (Server_PointTemplateKVHasKey(pKV, 0x158DE25Fu)) {
        const char* pszName = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName);
        Server_PointTemplateKVRemoveKey(pKV, 0x158DE25Fu);
    }
    Server_PointTemplateBaseSpawn(this, pKV);
    Server_PointTemplateRegister(this);
    if (m_flTimeoutInterval <= 0.0f) {
        m_flTimeoutInterval = 60.0f;
    }
    if (m_clientOnlyEntityBehavior == 1) {
        if (static_cast<IPointTemplateVTable*>(static_cast<void*>(this))->GetClientOnlySpawnMode() != 2) {
            m_clientOnlyEntityBehavior = 0;
        }
    }
}

// server.dll:0x905cd0 (176 B)
void CPointTemplate::Precache(CPointTemplatePrecacheCtx* pCtx) {
    Server_PointTemplateBasePrecache(this, pCtx);
    if (!m_bAsynchronouslySpawnEntities || static_cast<IPointTemplateVTable*>(static_cast<void*>(this))->ShouldPrecacheAsync()) {
        char szSpec[512];
        const char* pszFilter = m_iszEntityFilterName ? m_iszEntityFilterName : "";
        const char* pszLump = m_iszSource2EntityLumpName ? m_iszSource2EntityLumpName : "";
        const char* pszWorld = m_iszWorldName ? m_iszWorldName : "";
        pCtx->m_pLumpMgr->FormatEntityLumpSpec("defaultSession", pszWorld, pszLump, pszFilter, szSpec, sizeof(szSpec));
        pCtx->m_pLumpMgr->AddEntityLump(szSpec);
    }
}
