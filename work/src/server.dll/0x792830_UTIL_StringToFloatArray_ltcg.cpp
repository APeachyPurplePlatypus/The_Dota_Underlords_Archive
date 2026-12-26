// src: RTTI (`CDAC_Modifier_*::OnCreated`, `CParticleControlPointModifier`) + Source SDK `UTIL_StringToFloatArray` (server.dll:0x792830) + schema (work/schemas/server.dll.json)
// LTCG interprocedural constant-argument propagation (`count = 3` -> dead `edx` in callers):
//   - Toolset 14.29.30037 (/GL /Ob1): 0x792830 (196 B), 0x0db0d0 (99 B), 0x150020 (161 B),
//     0x0d7c50 (290 B), 0x0fddb0 (221 B), 0x0f4f60 (233 B), 0x344a40 (282 B), 0x99a380 (83 B)
//   - Toolset 14.0 (/GL): 0x0f4110 (234 B) [plus 7 of the 8 callers above]

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/entity_common.h"
#include "source2/dac_modifier.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars);
__declspec(dllimport) float V_atofloat32(const char* pString);
}

class Vector {
public:
    float x, y, z;
};

class KeyValues {
public:
    int32_t GetInt(const char* pFieldName, int32_t nDefault = 0);
    float GetFloat(const char* pFieldName, float flDefault = 0.0f);
    void* GetPtr(const char* pFieldName, void* pDefault = nullptr);
    const char* GetString(const char* pFieldName, const char* pDefault = "", char* pBuf = nullptr, int64_t nBuf = 0);
};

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

static inline void UTIL_StringToVector(float* pVector, const char* pString) {
    UTIL_StringToFloatArray(pVector, 3, pString);
}

class CDAC_Unit;

// src: schema (work/schemas/server.dll.json CBaseEntity, offsets +0x038..+0x20c)
class CBaseEntity : public CEntityInstance {
public:
    void* m_CBodyComponent;                  // +0x038
    uint8_t m_NetworkTransmitComponent[320]; // +0x040
    CUtlVectorRaw m_aThinkFunctions;         // +0x180
    int32_t m_iCurrentThinkContext;          // +0x198
    int32_t m_nLastThinkTick;                // +0x19c
    void* m_pGameSceneNode;                  // +0x1a0
    int64_t m_isSteadyState;                 // +0x1a8
    uint8_t m_lastNetworkChange[16];         // +0x1b0
    CUtlVectorRaw m_ResponseContexts;        // +0x1c0
    char m_iszResponseContext[40];           // +0x1d8
    int32_t m_iHealth;                       // +0x200
    int32_t m_iMaxHealth;                    // +0x204
    uint8_t m_lifeState;                     // +0x208
    uint8_t m_takedamage;                    // +0x209
    bool m_bIsNPC;                           // +0x20a
    bool m_bIsDACNPC;                        // +0x20b

    CDAC_Unit* AsUnit() { return m_bIsDACNPC ? reinterpret_cast<CDAC_Unit*>(this) : nullptr; }
    static CDAC_Unit* ToUnit(CBaseEntity* p) { return p ? p->AsUnit() : nullptr; }
};
static_assert(offsetof(CBaseEntity, m_pEntity) == 0x10, "CBaseEntity::m_pEntity offset mismatch");
static_assert(offsetof(CBaseEntity, m_bIsDACNPC) == 0x20b, "CBaseEntity::m_bIsDACNPC offset mismatch");

class CDAC_Unit : public CBaseEntity {};

// src: Source SDK public/globalvars_base.h (m_flTickInterval at +0x54)
struct CGlobalVarsBase {
    float m_flRealTime;
    int32_t m_nFrameCount;
    float m_flAbsFrameTime;
    float m_flAbsFrameStartTimeStdDev;
    int32_t m_nMaxClients;
    int32_t m_nMaxEntities;
    void* m_pSaveData;
    void* m_pServerData;
    void* m_pNetworkData;
    void* m_pEntityData;
    void* m_pClientData;
    void* m_pSimulationData;
    int32_t m_nTickCount;
    float m_flCurTime;
    float m_flFrameTime;
    float m_flTickInterval; // +0x54
};
static_assert(offsetof(CGlobalVarsBase, m_flTickInterval) == 0x54, "CGlobalVarsBase::m_flTickInterval offset mismatch");
extern CGlobalVarsBase* gpGlobals;

class CSoundEmitter {
public:
    int EmitSound(CBaseEntity* pEnt, bool bFlag, const char* pszSound, const Vector* pOrigin, bool bUnk);
};
extern CSoundEmitter* g_pSoundEmitter;

// Virtual method interface for CDAC_Modifier (inherits 0x840 schema layout from source2/dac_modifier.h)
class CDAC_Modifier_Scripted : public CDAC_Modifier {
public:
    virtual void OnCreated(KeyValues* pKV);
    virtual void OnRefresh(KeyValues* pKV);
    virtual void OnDestroy();
    virtual void OnIntervalThink();
    virtual void VFunc5(); virtual void VFunc6(); virtual void VFunc7(); virtual void VFunc8();
    virtual void VFunc9(); virtual void VFunc10(); virtual void VFunc11(); virtual void VFunc12();
    virtual void VFunc13(); virtual void VFunc14(); virtual void VFunc15(); virtual void VFunc16();
    virtual void VFunc17(); virtual void VFunc18(); virtual void VFunc19(); virtual void VFunc20();
    virtual void VFunc21(); virtual void VFunc22(); virtual void VFunc23(); virtual void VFunc24();
    virtual void VFunc25(); virtual void VFunc26(); virtual void VFunc27(); virtual void VFunc28();
    virtual void VFunc29(); virtual void VFunc30(); virtual void VFunc31(); virtual void VFunc32();
    virtual void VFunc33(); virtual void VFunc34(); virtual void VFunc35(); virtual void VFunc36();
    virtual void VFunc37(); virtual void VFunc38(); virtual void VFunc39(); virtual void VFunc40();
    virtual void VFunc41(); virtual void VFunc42(); virtual void VFunc43(); virtual void VFunc44();
    virtual void VFunc45(); virtual void VFunc46(); virtual void VFunc47(); virtual void VFunc48();
    virtual void VFunc49(); virtual void VFunc50(); virtual void VFunc51(); virtual void VFunc52();
    virtual void VFunc53(); virtual void VFunc54(); virtual void VFunc55(); virtual void VFunc56();
    virtual void VFunc57(); virtual void VFunc58(); virtual void VFunc59(); virtual void VFunc60();
    virtual void VFunc61(); virtual void VFunc62(); virtual void VFunc63(); virtual void VFunc64();
    virtual void VFunc65(); virtual void VFunc66(); virtual void VFunc67(); virtual void VFunc68();
    virtual void VFunc69(); virtual void VFunc70(); virtual void VFunc71(); virtual void VFunc72();
    virtual void VFunc73();
    virtual void SetDuration(float flDuration, bool bInformClient); // +0x250 (slot 74)

    void StartIntervalThink(float flInterval) {
        m_flThinkInterval = flInterval;
        m_flThinkTimeAccumulator = 0.0f;
    }

    CDAC_Unit* GetCaster() const { return CBaseEntity::ToUnit(CBaseHandle(m_hCaster).Get()); }
};
static_assert(sizeof(CDAC_Modifier_Scripted) == 0x840, "CDAC_Modifier_Scripted size mismatch");

// 1. CDAC_Modifier_Viper_NetherToxinRoot::OnCreated (server.dll:0x0db0d0, 99 B)
class CDAC_Modifier_Viper_NetherToxinRoot : public CDAC_Modifier_Scripted {
public:
    int32_t m_nRadius;   // +0x840
    Vector m_vPosition;  // +0x844
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_Viper_NetherToxinRoot::OnCreated(KeyValues* pKV) {
    m_nRadius = pKV->GetInt("radius", 0);
    UTIL_StringToVector(&m_vPosition.x, pKV->GetString("position", "", nullptr, 0));
}

// 2. CDAC_Modifier_Hobgen_Firebomb::OnCreated (server.dll:0x150020, 161 B)
class CDAC_Modifier_Hobgen_Firebomb : public CDAC_Modifier_Scripted {
public:
    int32_t m_nDamage;       // +0x840
    int32_t m_nRadius;       // +0x844
    float m_flFireDuration;  // +0x848
    Vector m_vPosition;      // +0x84c
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_Hobgen_Firebomb::OnCreated(KeyValues* pKV) {
    m_nDamage = pKV->GetInt("damage", 0);
    m_nRadius = pKV->GetInt("radius", 0);
    m_flFireDuration = pKV->GetFloat("fire_duration", 0.0f);
    UTIL_StringToVector(&m_vPosition.x, pKV->GetString("position", "", nullptr, 0));
    StartIntervalThink(2.0f);
}

// 3. CDAC_Modifier_Gyrocopter_Call_Down::OnCreated (server.dll:0x0d7c50, 290 B)
class CDAC_Modifier_Gyrocopter_Call_Down : public CDAC_Modifier_Scripted {
public:
    int32_t m_nSlowDurationFirst;    // +0x840
    int32_t m_nSlowDurationSecond;   // +0x844
    int32_t m_nDamageFirst;          // +0x848
    int32_t m_nDamageSecond;         // +0x84c
    int32_t m_nDamageSecondScepter;  // +0x850
    int32_t m_nRadius;               // +0x854
    float m_flSlowFirst;             // +0x858
    float m_flSlowSecond;            // +0x85c
    bool m_bFirstStrike;             // +0x860
    Vector m_vPosition;              // +0x864
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_Gyrocopter_Call_Down::OnCreated(KeyValues* pKV) {
    m_nSlowDurationFirst = pKV->GetInt("slow_duration_first", 0);
    m_nSlowDurationSecond = pKV->GetInt("slow_duration_second", 0);
    m_nDamageFirst = pKV->GetInt("damage_first", 0);
    m_nDamageSecond = pKV->GetInt("damage_second", 0);
    m_nDamageSecondScepter = pKV->GetInt("damage_second_scepter", 0);
    m_nRadius = pKV->GetInt("radius", 0);
    m_flSlowFirst = pKV->GetFloat("slow_first", 0.0f);
    m_flSlowSecond = pKV->GetFloat("slow_second", 0.0f);
    UTIL_StringToVector(&m_vPosition.x, pKV->GetString("position", "", nullptr, 0));
    m_bFirstStrike = true;
    StartIntervalThink(2.0f);
}

// 4. CDAC_Modifier_NaturesProphet_WrathOfNature::OnCreated (server.dll:0x0fddb0, 221 B)
class CDAC_Modifier_NaturesProphet_WrathOfNature : public CDAC_Modifier_Scripted {
public:
    int32_t m_nJumps;        // +0x840
    int32_t m_nDamage;       // +0x844
    int32_t m_nIncreasePct;  // +0x848
    float m_flDelay;         // +0x84c
    void* m_pTarget;         // +0x850
    void* m_pLastTarget;     // +0x858
    Vector m_vPosition;      // +0x860
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_NaturesProphet_WrathOfNature::OnCreated(KeyValues* pKV) {
    m_pTarget = pKV->GetPtr("target", nullptr);
    m_nJumps = pKV->GetInt("jumps", 0);
    m_nDamage = pKV->GetInt("damage", 0);
    m_nIncreasePct = pKV->GetInt("increase_pct", 0);
    m_flDelay = pKV->GetFloat("delay", 0.0f);
    UTIL_StringToVector(&m_vPosition.x, pKV->GetString("position", "", nullptr, 0));
    StartIntervalThink(m_flDelay);
}

// 5. CDAC_Modifier_Tidehunter_RavageThinker::OnCreated (server.dll:0x0f4f60, 233 B)
class CDAC_Modifier_Tidehunter_RavageThinker : public CDAC_Modifier_Scripted {
public:
    int32_t m_nSpeed;        // +0x840
    int32_t m_nSize;         // +0x844
    int32_t m_nDamage;       // +0x848
    float m_flStunDuration;  // +0x84c
    int32_t m_nCurrentRing;  // +0x850
    Vector m_vPosition;      // +0x854
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_Tidehunter_RavageThinker::OnCreated(KeyValues* pKV) {
    m_nSpeed = pKV->GetInt("speed", 0);
    m_nSize = pKV->GetInt("size", 0);
    m_nDamage = pKV->GetInt("damage", 0);
    m_flStunDuration = pKV->GetFloat("stun_duration", 0.0f);
    m_nCurrentRing = 0;
    UTIL_StringToVector(&m_vPosition.x, pKV->GetString("position", "", nullptr, 0));
    StartIntervalThink(static_cast<float>(m_nSize * 128) / static_cast<float>(m_nSpeed));
}

// 6. CDAC_Modifier_SpiritBrother_JumpForTriangleAttack::OnCreated (server.dll:0x344a40, 282 B)
// Base fields reconstructed from CDAC_Modifier_Assassin_SimpleVanish::OnCreated (server.dll:0x18d460..0x18d922)
class CDAC_Modifier_Assassin_SimpleVanish : public CDAC_Modifier_Scripted {
public:
    void OnCreated(KeyValues* pKV) override;
    Vector m_vVanishOrigin;      // +0x840
    int32_t m_nVanishParticle;   // +0x84c
};
static_assert(sizeof(CDAC_Modifier_Assassin_SimpleVanish) == 0x850, "SimpleVanish size mismatch");

class CDAC_Modifier_SpiritBrother_JumpForTriangleAttack : public CDAC_Modifier_Assassin_SimpleVanish {
public:
    Vector m_vPos1;          // +0x850
    Vector m_vPos2;          // +0x85c
    Vector m_vPos3;          // +0x868
    float m_flExplosionDelay;// +0x874
    int32_t m_nDamage;       // +0x878
    float m_flDisableDur;    // +0x87c
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_SpiritBrother_JumpForTriangleAttack::OnCreated(KeyValues* pKV) {
    CDAC_Modifier_Assassin_SimpleVanish::OnCreated(pKV);
    SetDuration(gpGlobals->m_flTickInterval, true);
    m_flExplosionDelay = pKV->GetFloat("explosion_delay", 0.0f);
    m_nDamage = pKV->GetInt("damage", 0);
    m_flDisableDur = pKV->GetFloat("disable_duration", 0.0f);
    UTIL_StringToVector(&m_vPos1.x, pKV->GetString("position1", "", nullptr, 0));
    UTIL_StringToVector(&m_vPos2.x, pKV->GetString("position2", "", nullptr, 0));
    UTIL_StringToVector(&m_vPos3.x, pKV->GetString("position3", "", nullptr, 0));
}

// 7. CDAC_Modifier_Mirana_Arrow_Hop::OnCreated (server.dll:0x0f4110, 234 B)
// Base fields reconstructed from CDAC_Modifier_Assassin_WolfLeap::OnCreated (server.dll:0x0d0750..0x0d0a2a)
class CDAC_Modifier_Assassin_WolfLeap : public CDAC_Modifier_Scripted {
public:
    void OnCreated(KeyValues* pKV) override;
    float m_flArcHeight;        // +0x840
    float m_flStartZ;           // +0x844
    float m_flElapsedTime;      // +0x848
    float m_flVelocityZ;        // +0x84c
    bool m_bLeaping;            // +0x850
    Vector m_vStartPos;         // +0x854
    Vector m_vDelta;            // +0x860
    Vector m_vTargetPos;        // +0x86c
    bool m_bHitTarget;          // +0x878
    bool m_bFaceMotion;         // +0x879
    bool m_bInterrupted;        // +0x87a
    float m_flLeapDuration;     // +0x87c
};
static_assert(sizeof(CDAC_Modifier_Assassin_WolfLeap) == 0x880, "WolfLeap size mismatch");

class CDAC_Modifier_Mirana_Arrow_Hop : public CDAC_Modifier_Assassin_WolfLeap {
public:
    int32_t m_nTargetIndex; // +0x880
    Vector m_vDestination;  // +0x884
    void OnCreated(KeyValues* pKV) override;
};

void CDAC_Modifier_Mirana_Arrow_Hop::OnCreated(KeyValues* pKV) {
    m_nTargetIndex = pKV->GetInt("targetindex", 0);
    UTIL_StringToVector(&m_vDestination.x, pKV->GetString("destination", "", nullptr, 0));
    g_pSoundEmitter->EmitSound(GetCaster(), true, "Ability.Leap", nullptr, false);
    CDAC_Modifier_Assassin_WolfLeap::OnCreated(pKV);
}

// 8. CParticleControlPointModifier::InitFromKV (server.dll:0x99a380, 83 B)
// Base fields reconstructed from CPetModifier::~CPetModifier (server.dll:0x9d9330..0x9d93d5)
class CEconItemVisualsModifier {
public:
    virtual ~CEconItemVisualsModifier();
    virtual void InitFromKV();
    CUtlString m_sName;          // +0x08
    CUtlString m_sAssetName;     // +0x10
    void* m_pModifierData;       // +0x18
    KeyValues* m_pKV;            // +0x20
    int32_t m_nStyle;            // +0x28
    int32_t m_nModifierFlags;    // +0x2c
};
static_assert(offsetof(CEconItemVisualsModifier, m_pKV) == 0x20, "CEconItemVisualsModifier::m_pKV offset mismatch");
static_assert(sizeof(CEconItemVisualsModifier) == 0x30, "CEconItemVisualsModifier size mismatch");

class CParticleControlPointModifier : public CEconItemVisualsModifier {
public:
    int32_t m_nControlPoint; // +0x30
    Vector m_vPosition;      // +0x34
    void InitFromKV() override;
};
static_assert(offsetof(CParticleControlPointModifier, m_nControlPoint) == 0x30, "CParticleControlPointModifier::m_nControlPoint offset mismatch");

void CParticleControlPointModifier::InitFromKV() {
    m_nControlPoint = m_pKV->GetInt("control_point_number", 0);
    UTIL_StringToVector(&m_vPosition.x, m_pKV->GetString("cp_position", "0 0 0", nullptr, 0));
}
