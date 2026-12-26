// src: RTTI (.?AVCInfoIntermission@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_info_intermission.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CInfoIntermission engine methods (1 RVA / 325 B):
//   Spawn (0x86eaf0, 325 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_info_intermission.h"

static int32_t s_nIntermissionTransmitDepth; // src: server.dll:0x1298bdc

namespace {
inline float Intermission_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}
} // namespace

// server.dll:0x86eaf0 (325 B)
void CInfoIntermission::Spawn(CEntityKeyValues* pKV) {
    if (Server_IntermissionKVHasKey(pKV, 0xB20E433Du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_IntermissionKVRemoveKey(pKV, 0xB20E433Du);
    }
    if (Server_IntermissionKVHasKey(pKV, 0x158DE25Fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_IntermissionKVRemoveKey(pKV, 0x158DE25Fu);
    }
    CBaseEntity::Spawn(pKV);
    SetEffects(static_cast<int>(m_fEffects | 0x20u));
    if (m_pEntity && !m_NetworkTransmitComponent.m_bTransmitStateCached) {
        ++s_nIntermissionTransmitDepth;
        UpdateTransmitState();
        --s_nIntermissionTransmitDepth;
    }
    Server_IntermissionSetAbsAngles(m_pGameSceneNode, vec3_angle);
    SetNextThink(Intermission_GetCurTime() + 2.0f, nullptr);
}
