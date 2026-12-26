// src: RTTI (.?AVCMessageEntity@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_message_entity.h);
//      str ("Warning! Can't specify mins/maxs for point entities! (%s)\n");
//      imp (tier0.dll!Warning);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CMessageEntity methods (2 RVAs / 603 B):
//   Spawn (0x890820, 272 B), MessageThink (0x890bf0, 331 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_message_entity.h"

namespace {
inline float MessageEntity_GetCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals) {
        return 0.0f;
    }
    return pGlobals->GetCurTime();
}

inline const char* MessageEntity_GetClassname(CBaseEntity* pEnt) {
    const char* pszClass = pEnt->m_pEntity->m_designerName;
    return pszClass ? pszClass : "";
}
} // namespace

// server.dll:0x890820 (272 B)
void CMessageEntity::Spawn(CMessageEntityKeyValues* pKV) {
    if (pKV->HasKey(0xB20E433Du)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", MessageEntity_GetClassname(this));
        pKV->RemoveKey(0xB20E433Du);
    }
    if (pKV->HasKey(0x158DE25Fu)) {
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", MessageEntity_GetClassname(this));
        pKV->RemoveKey(0x158DE25Fu);
    }
    Server_MessageBaseSpawn(this, pKV);
    Server_MessageSetNextThink(this, MessageEntity_GetCurTime() + 0.1f, nullptr);
    m_bEnabled = (m_spawnflags & 1u) == 0;
    m_drawText = false;
    m_bDeveloperOnly = false;
}

// server.dll:0x890bf0 (331 B)
void CMessageEntity::MessageThink() {
    Server_MessageSetNextThink(this, MessageEntity_GetCurTime() + 0.1f, nullptr);
    if (!gpGlobals || gpGlobals->m_nMaxClients < 1) {
        return;
    }
    CEntityIdentity* pChunk = g_pMessageEntitySystem->m_pChunks[0];
    if (!pChunk) {
        return;
    }
    CEntityIdentity* pId = &pChunk[1];
    if (!pId || (pId->m_EHandle & 0x7FFFu) != 1u) {
        return;
    }
    CBaseEntity* pPlayer = pId->m_pInstance;
    if (!pPlayer || !pPlayer->IsPlayer()) {
        return;
    }
    if ((pPlayer->m_fFlags & 0x8000u) != 0) {
        return;
    }
    Vector vEye = pPlayer->EyePosition();
    CGameSceneNode* pNode = m_pGameSceneNode;
    Server_MessageUpdateWorldSpace(pNode);
    float dx = vEye.x - pNode->m_vecAbsOrigin.x;
    float dy = vEye.y - pNode->m_vecAbsOrigin.y;
    float dz = vEye.z - pNode->m_vecAbsOrigin.z;
    float flDistSqr = (dx * dx + dy * dy) + dz * dz;
    float flRadius = static_cast<float>(m_radius);
    float flDist = _mm_cvtss_f32(_mm_sqrt_ss(_mm_load_ss(&flDistSqr)));
    if (flDist > flRadius) {
        m_drawText = false;
    } else {
        m_drawText = true;
    }
}
