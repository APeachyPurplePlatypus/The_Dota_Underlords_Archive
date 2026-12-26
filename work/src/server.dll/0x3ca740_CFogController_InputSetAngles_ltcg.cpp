// src: RTTI (`CFogController::InputSetAngles`) + Source SDK `UTIL_StringToFloatArray` (server.dll:0x792830) + schema (`work/schemas/server.dll.json`)
// LTCG interprocedural constant-argument propagation (`count = 3` -> dead `edx` in caller):
//   - Toolset 14.16 (/GL /Ob1): server.dll:0x3ca740 (376 B, 87/87 insns) + 0x792830 (196 B)

// 2026-11-29 (cl1): this unit is written against the plain-struct Vector (aggregate initialisation); it opts out of the
// SDK Vector constructors that the entity headers now enable (work/notes/legacy-header-users.md).
#define SOURCE2_MATHLIB_NO_SDK_VECTOR_CTORS
#include <stddef.h>
#include <stdint.h>

#include "source2/server_fog.h"

// Verbatim Source SDK 2013 UTIL_StringToFloatArray (game/shared/util_shared.cpp)
void UTIL_StringToFloatArray(float* pVector, int count, const char* pString) {
    char* pstr;
    char* pfront;
    char tempString[128];
    int j;

    _V_strncpy(tempString, pString, sizeof(tempString));
    pstr = pfront = tempString;

    for (j = 0; j < count; j++) {
        pVector[j] = V_atofloat32(pfront);
        while (*pstr && *pstr <= ' ') pstr++;
        if (!*pstr) break;
        while (*pstr && *pstr > ' ') pstr++;
        if (!*pstr) break;
        pstr++;
        pfront = pstr;
    }

    for (j++; j < count; j++) {
        pVector[j] = 0.0f;
    }
}

class CServerGameSceneNode : public CGameSceneNode {
public:
    void SetLocalAngles(const QAngle& ang);
    void CalcAbsPositionAndAngles();
};
static_assert(sizeof(CServerGameSceneNode) == 0x160, "CServerGameSceneNode size");

// src: work/schemas/server.dll.json (CBaseEntity, size 0x440)
class CBaseEntity : public CGameEntity {
public:
    void* m_CBodyComponent;                  // +0x0038
    uint8_t m_NetworkTransmitComponent[320]; // +0x0040
    CUtlVectorRaw m_aThinkFunctions;         // +0x0180
    int32_t m_iCurrentThinkContext;          // +0x0198
    int32_t m_nLastThinkTick;                // +0x019c
    CServerGameSceneNode* m_pGameSceneNode;  // +0x01a0
    int64_t m_isSteadyState;                 // +0x01a8
    uint8_t m_lastNetworkChange[16];         // +0x01b0
    CUtlVectorRaw m_ResponseContexts;        // +0x01c0
    char m_iszResponseContext[40];           // +0x01d8
    int32_t m_iHealth;                       // +0x0200
    int32_t m_iMaxHealth;                    // +0x0204
    uint8_t m_lifeState;                     // +0x0208
    uint8_t m_takedamage;                    // +0x0209
    bool m_bIsNPC;                           // +0x020a
    bool m_bIsDACNPC;                        // +0x020b
    uint8_t m_MoveCollide;                   // +0x020c
    uint8_t m_MoveType;                      // +0x020d
    uint8_t m_nWaterTouch;                   // +0x020e
    uint8_t m_nSlimeTouch;                   // +0x020f
    uint64_t m_bRestoreInHierarchy;          // +0x0210
    CUtlSymbolLarge m_target;                // +0x0218
    float m_flMoveDoneTime;                  // +0x0220
    CBaseHandle m_hDamageFilter;             // +0x0224
    CUtlSymbolLarge m_iszDamageFilterName;   // +0x0228
    float m_flAnimTime;                      // +0x0230
    float m_flSimulationTime;                // +0x0234
    float m_flCreateTime;                    // +0x0238
    bool m_bClientSideRagdoll;               // +0x023c
    uint8_t m_ubInterpolationFrame;          // +0x023d
    uint8_t m_PreStasisMoveType;             // +0x023e
    uint8_t m_iTeamNum;                      // +0x023f
    CUtlSymbolLarge m_iGlobalname;           // +0x0240
    int32_t m_iSentToClients;                // +0x0248
    float m_flSpeed;                         // +0x024c
    int32_t m_iHammerID;                     // +0x0250
    uint32_t m_spawnflags;                   // +0x0254
    int32_t m_nNextThinkTick;                // +0x0258
    int32_t m_nSimulationTick;               // +0x025c
    uint8_t m_OnKilled[40];                  // +0x0260
    uint32_t m_fFlags;                       // +0x0288
    Vector m_vecAbsVelocity;                 // +0x028c
    uint8_t m_vecVelocity[104];              // +0x0298
    Vector m_vecBaseVelocity;                // +0x0300
    int32_t m_nPushEnumCount;                // +0x030c
    void* m_pCollision;                      // +0x0310
    CBaseHandle m_hEffectEntity;             // +0x0318
    CBaseHandle m_hOwnerEntity;              // +0x031c
    uint32_t m_fEffects;                     // +0x0320
    CBaseHandle m_hGroundEntity;             // +0x0324
    float m_flFriction;                      // +0x0328
    float m_flElasticity;                    // +0x032c
    uint8_t m_Gender;                        // +0x0330
    uint8_t m_nWaterLevel;                   // +0x0331
    bool m_bSimulatedEveryTick;              // +0x0332
    bool m_bAnimatedEveryTick;               // +0x0333
    uint8_t m_nMinCPULevel;                  // +0x0334
    uint8_t m_nMaxCPULevel;                  // +0x0335
    uint8_t m_nMinGPULevel;                  // +0x0336
    uint8_t m_nMaxGPULevel;                  // +0x0337
    uint8_t m_iTextureFrameIndex;            // +0x0338
    bool m_bSessionPersister;                // +0x0339
    bool m_bDisableLowViolence;              // +0x033a
    uint8_t m_nWaterType;                    // +0x033b
    uint32_t m_iEFlags;                      // +0x033c
    uint8_t m_DamageModifiers[48];           // +0x0340
    uint8_t m_OnUser1[40];                   // +0x0370
    uint8_t m_OnUser2[40];                   // +0x0398
    uint8_t m_OnUser3[40];                   // +0x03c0
    uint8_t m_OnUser4[40];                   // +0x03e8
    int32_t m_iInitialTeamNum;               // +0x0410
    float m_flNavIgnoreUntilTime;            // +0x0414
    Vector m_vecAngVelocity;                 // +0x0418
    float m_flGroundChangeTime;              // +0x0424
    float m_flGravity;                       // +0x0428
    bool m_bNetworkQuantizeOriginAndAngles;  // +0x042c
    bool m_bLagCompensate;                   // +0x042d
    uint16_t m_nLagCompensateAlign;          // +0x042e
    float m_flOverriddenFriction;            // +0x0430
    CBaseHandle m_pBlocker;                  // +0x0434
    float m_flLocalTime;                     // +0x0438
    float m_flVPhysicsUpdateLocalTime;       // +0x043c
};
static_assert(offsetof(CBaseEntity, m_pGameSceneNode) == 0x1a0, "CBaseEntity::m_pGameSceneNode offset");
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

// src: work/schemas/server.dll.json (CFogController, size 0x4a8)
class CFogController : public CBaseEntity {
public:
    fogparams_t m_fog;             // +0x0440
    bool m_bUseAngles;             // +0x04a0
    int32_t m_iChangedVariables;   // +0x04a4

    void InputSetAngles(inputdata_t& inputdata);
};
static_assert(offsetof(CFogController, m_fog) == 0x440, "CFogController::m_fog offset");
static_assert(sizeof(CFogController) == 0x4a8, "CFogController size");

static char g_szVariantScratch[512];

static inline const char* VariantString(const CVariant& v) {
    if (v.m_type == 0x1e) return v.m_pszString;
    if (v.m_type == 2) {
        const char* p = v.m_pszString;
        return p ? p : "";
    }
    v.ToString(g_szVariantScratch, 512);
    return g_szVariantScratch;
}

class CFogNetworkNotifier {
public:
    virtual void NetworkStateChanged(uint32_t offset, int32_t arrayIdx, ChangeAccessorFieldPathIndex_t pathIdx);
};

static inline CFogNetworkNotifier* FogNotifierFromDirPrimary(Vector* pDir) {
    return reinterpret_cast<CFogNetworkNotifier*>(
        reinterpret_cast<uint8_t*>(pDir) - offsetof(fogparams_t, dirPrimary));
}

static inline void NotifyFogDirPrimary(Vector* pDir, ChangeAccessorFieldPathIndex_t pathIdx = { 0xffff }) {
    FogNotifierFromDirPrimary(pDir)->NetworkStateChanged(8, -1, pathIdx);
}

static inline Vector& GetFogDirPrimaryForModify(Vector* pDir) {
    NotifyFogDirPrimary(pDir);
    return *pDir;
}

static inline void SetFogDirPrimary(Vector* pDir, float nx, float ny, float nz) {
    Vector tmp = { nx, ny, nz };
    if (*pDir != tmp) {
        NotifyFogDirPrimary(pDir);
        pDir->x = nx;
        pDir->y = ny;
        pDir->z = nz;
    }
}

// server.dll:0x3ca740 (376 B)
void CFogController::InputSetAngles(inputdata_t& inputdata) {
    const char* psz = VariantString(inputdata.value);
    QAngle ang;
    UTIL_StringToFloatArray(&ang.x, 3, psz);

    Vector forward;
    AngleVectors(ang, &forward, nullptr, nullptr);

    m_pGameSceneNode->SetLocalAngles(ang);

    Vector& dir = GetFogDirPrimaryForModify(reinterpret_cast<Vector*>(m_fog.dirPrimary));
    CServerGameSceneNode* pNode = m_pGameSceneNode;
    pNode->CalcAbsPositionAndAngles();
    AngleVectors(pNode->m_angAbsRotation, &dir, nullptr, nullptr);

    Vector neg = { -dir.x, -dir.y, -dir.z };
    SetFogDirPrimary(reinterpret_cast<Vector*>(m_fog.dirPrimary), neg.x, neg.y, neg.z);
}
