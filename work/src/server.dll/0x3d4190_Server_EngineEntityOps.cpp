// src: RTTI (CBasePlayer, CScriptTriggerOnce, CScriptTriggerMultiple, CTriggerMultiple,
//            CInfoDynamicShadowHint, CPostProcessingVolume, CSkyboxReference,
//            CEntityClientsideModelModifier, CDecal, CTalentFactoryDictionary, CEconWearable,
//            CEnvDOFController in server.dll).
// Reconstructed Source 2 server engine & entity methods (13 functions, 1,446 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037 -- /Iwork/include /fp:fast`).

#include "source2/server_engine_entity_ops.h"

static inline Vector NegateExtent(const Vector& v) {
    Vector r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    return r;
}

// server.dll:0x973e20 (191 B)
void CScriptTriggerMultipleOps::Spawn(CEntityKeyValues* pKV) {
    Vector vMins = NegateExtent(m_vExtent);
    Server_CollisionSetSolidBounds(&m_Collision, pKV, 2, vMins, m_vExtent);
    CollisionProp_UpdateCollision(&m_Collision);
    Server_BaseTriggerInitTrigger(this, pKV);
    Server_BaseTriggerPostInit(this, pKV);
    m_pfnTouch = &Server_TriggerMultiTouch;
    if (m_flWait == 0.0f) {
        m_flWait = 0.2f;
    }
}

// server.dll:0x81cd10 (189 B)
void CPointEntitySpawnOps::SpawnPointNoBounds(CEntityKeyValues* pKV) {
    if (Server_EntityKVHasKey(pKV, 0xb20e433du)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        Server_EntityKVRemoveKey(pKV, 0xb20e433du);
    }
    if (Server_EntityKVHasKey(pKV, 0x158de25fu)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        Server_EntityKVRemoveKey(pKV, 0x158de25fu);
    }
    Server_BaseEntitySpawnKV(this, pKV);
    Server_BaseEntitySetThinkSimple(this, nullptr, nullptr);
}

// server.dll:0x9745f0 (179 B)
void CScriptTriggerOnceOps::Spawn(CEntityKeyValues* pKV) {
    Vector vMins = NegateExtent(m_vExtent);
    Server_CollisionSetSolidBounds(&m_Collision, pKV, 2, vMins, m_vExtent);
    CollisionProp_UpdateCollision(&m_Collision);
    Server_BaseTriggerInitTrigger(this, pKV);
    Server_BaseTriggerPostInit(this, pKV);
    m_pfnTouch = &Server_TriggerMultiTouch;
    m_flWait = -1.0f;
}

// server.dll:0x7ee070 (168 B)
float CBasePlayerOps::CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed) {
    Vector forward;
    Vector right;
    Vector up;
    Server_AngleVectors(angles, &forward, &right, &up);
    float side = velocity.x * right.x + velocity.y * right.y + velocity.z * right.z;
    float sign = static_cast<float>(side < 0.0f ? -1 : 1);
    side = fabsf(side);
    if (side < rollspeed) {
        side = side * rollangle / rollspeed;
    } else {
        side = rollangle;
    }
    return side * sign;
}

// server.dll:0x0aa880 (128 B)
bool CInfoDynamicShadowHintOps::IsInRange(const Vector& vPos) {
    CGameSceneNode* pNode = m_pGameSceneNode;
    Server_SceneNodeUpdateWorldSpace(pNode);
    float dx = vPos.x - pNode->m_vecAbsOrigin.x;
    float dy = vPos.y - pNode->m_vecAbsOrigin.y;
    float dz = vPos.z - pNode->m_vecAbsOrigin.z;
    float flRange = m_flRange;
    return (dy * dy + dx * dx + dz * dz) < (flRange * flRange);
}

// server.dll:0x3d4190 (112 B)
void CPostProcessingVolumeOps::FireGameEvent(IGameEvent* pEvent) {
    const char* pszName = pEvent->GetName();
    if (pszName == "player_activate" || Server_Strcmp(pszName, "player_activate") == 0) {
        if (m_bMaster) {
            CBasePlayer* pPlayer = Server_PlayerByUserId(pEvent->GetInt("userid", 0));
            if (pPlayer) {
                Server_PlayerAddPostProcessVolume(pPlayer, this);
            }
        }
    }
}

// server.dll:0x94b590 (98 B)
void CSkyboxReferenceOps::Spawn() {
    BaseSpawn();
    if (this && m_pEntity) {
        CEntityIdentity* pId = m_pEntity;
        uint32_t nHandle = pId->m_EHandle;
        int32_t nSerial = static_cast<int32_t>(nHandle >> CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) -
                          static_cast<int32_t>(pId->m_flags & 1u);
        uint32_t nEntry = (nHandle == CBaseHandle::INVALID_EHANDLE_INDEX)
            ? CBaseHandle::ENT_ENTRY_MASK
            : (nHandle & CBaseHandle::ENT_ENTRY_MASK);
        g_hSkyboxReference = CEntityHandle((static_cast<uint32_t>(nSerial) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS) | nEntry);
    } else {
        g_hSkyboxReference = CEntityHandle();
    }
}

// server.dll:0x973f70 (97 B)
void CTriggerMultipleOps::Spawn(CEntityKeyValues* pKV) {
    CollisionProp_UpdateCollision(&m_Collision);
    Server_BaseTriggerInitTrigger(this, pKV);
    Server_BaseTriggerPostInit(this, pKV);
    m_pfnTouch = &Server_TriggerMultiTouch;
    if (m_flWait == 0.0f) {
        m_flWait = 0.2f;
    }
}

// server.dll:0x9d8560 (88 B)
void CEntityClientsideModelModifierOps::InitFromKV() {
    m_bReplaceAnimations = (m_pKV->GetInt("replace_animations", 0) != 0);
    m_sActivity.Set(m_pKV->GetString("portrait_activity", "", 0, nullptr));
}

// server.dll:0x794bb0 (85 B)
void CDecalOps::Spawn() {
    BaseSpawn();
    if (!m_pEntity->m_name) {
        Server_DecalStaticInit(this);
        return;
    }
    SetThink(&Server_DecalThinkStub, 0.0f, nullptr, nullptr);
    m_pfnUse = static_cast<USEPTR>(&CDecalOps::TriggerDecal);
}

// server.dll:0x2a4e60 (71 B)
void* CTalentFactoryLookupOps::CreateTalent(const char* pszClassName) {
    uint16_t idx = static_cast<CFactorySymbolTableLookup*>(&m_Factories.m_SymbolTable)->Find(pszClassName).m_Id;
    if (idx != 0xFFFFu) {
        ITalentFactory* pFactory = m_Factories.m_Vector.m_Memory.m_pMemory[idx];
        if (pFactory) {
            return pFactory->Create();
        }
    }
    return nullptr;
}

// server.dll:0x974280 (19 B)
bool CTriggerMultipleOps::PassesTriggerFilters(CBaseEntity* pOther) {
    return Server_BaseTriggerPassesFilters(this, pOther) != 0;
}
