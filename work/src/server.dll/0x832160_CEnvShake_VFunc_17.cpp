// src: FUN_832160; RTTI CEnvShake vtable slot 17
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CEnvShake;
class CObjAt470;
class CEnvShake {
public:
    const void* vfptr;  // vtable pointer (class has an RTTI vtable)
    long long m_iszPrivateVScripts;  // src: schema CEntityInstance.m_iszPrivateVScripts +0x8
    unsigned char m_pEntity[16];  // src: schema CEntityInstance.m_pEntity +0x10
    unsigned char m_worldGroupId[16];  // src: schema CEntityInstance.m_worldGroupId +0x20
    unsigned long long m_CScriptComponent;  // src: schema CEntityInstance.m_CScriptComponent +0x30
    unsigned long long m_CBodyComponent;  // src: schema CBaseEntity.m_CBodyComponent +0x38
    unsigned char m_NetworkTransmitComponent[320];  // src: schema CBaseEntity.m_NetworkTransmitComponent +0x40
    unsigned char m_aThinkFunctions[24];  // src: schema CBaseEntity.m_aThinkFunctions +0x180
    int m_iCurrentThinkContext;  // src: schema CBaseEntity.m_iCurrentThinkContext +0x198
    int m_nLastThinkTick;  // src: schema CBaseEntity.m_nLastThinkTick +0x19C
    unsigned char m_pGameSceneNode[8];  // src: schema CBaseEntity.m_pGameSceneNode +0x1A0
    long long m_isSteadyState;  // src: schema CBaseEntity.m_isSteadyState +0x1A8
    unsigned char m_lastNetworkChange[16];  // src: schema CBaseEntity.m_lastNetworkChange +0x1B0
    unsigned char m_ResponseContexts[24];  // src: schema CBaseEntity.m_ResponseContexts +0x1C0
    unsigned char m_iszResponseContext[40];  // src: schema CBaseEntity.m_iszResponseContext +0x1D8
    int m_iHealth;  // src: schema CBaseEntity.m_iHealth +0x200
    int m_iMaxHealth;  // src: schema CBaseEntity.m_iMaxHealth +0x204
    unsigned char m_lifeState;  // src: schema CBaseEntity.m_lifeState +0x208
    unsigned char m_takedamage;  // src: schema CBaseEntity.m_takedamage +0x209
    bool m_bIsNPC;  // src: schema CBaseEntity.m_bIsNPC +0x20A
    bool m_bIsDACNPC;  // src: schema CBaseEntity.m_bIsDACNPC +0x20B
    unsigned char m_MoveCollide;  // src: schema CBaseEntity.m_MoveCollide +0x20C
    unsigned char m_MoveType;  // src: schema CBaseEntity.m_MoveType +0x20D
    char m_nWaterTouch;  // src: schema CBaseEntity.m_nWaterTouch +0x20E
    char m_nSlimeTouch;  // src: schema CBaseEntity.m_nSlimeTouch +0x20F
    unsigned long long m_bRestoreInHierarchy;  // src: schema CBaseEntity.m_bRestoreInHierarchy +0x210
    unsigned long long m_target;  // src: schema CBaseEntity.m_target +0x218
    float m_flMoveDoneTime;  // src: schema CBaseEntity.m_flMoveDoneTime +0x220
    unsigned char m_hDamageFilter[4];  // src: schema CBaseEntity.m_hDamageFilter +0x224
    long long m_iszDamageFilterName;  // src: schema CBaseEntity.m_iszDamageFilterName +0x228
    float m_flAnimTime;  // src: schema CBaseEntity.m_flAnimTime +0x230
    float m_flSimulationTime;  // src: schema CBaseEntity.m_flSimulationTime +0x234
    float m_flCreateTime;  // src: schema CBaseEntity.m_flCreateTime +0x238
    bool m_bClientSideRagdoll;  // src: schema CBaseEntity.m_bClientSideRagdoll +0x23C
    unsigned char m_ubInterpolationFrame;  // src: schema CBaseEntity.m_ubInterpolationFrame +0x23D
    unsigned char m_PreStasisMoveType;  // src: schema CBaseEntity.m_PreStasisMoveType +0x23E
    char m_iTeamNum;  // src: schema CBaseEntity.m_iTeamNum +0x23F
    long long m_iGlobalname;  // src: schema CBaseEntity.m_iGlobalname +0x240
    int m_iSentToClients;  // src: schema CBaseEntity.m_iSentToClients +0x248
    float m_flSpeed;  // src: schema CBaseEntity.m_flSpeed +0x24C
    int m_iHammerID;  // src: schema CBaseEntity.m_iHammerID +0x250
    unsigned int m_spawnflags;  // src: schema CBaseEntity.m_spawnflags +0x254
    int m_nNextThinkTick;  // src: schema CBaseEntity.m_nNextThinkTick +0x258
    int m_nSimulationTick;  // src: schema CBaseEntity.m_nSimulationTick +0x25C
    unsigned char m_OnKilled[40];  // src: schema CBaseEntity.m_OnKilled +0x260
    unsigned int m_fFlags;  // src: schema CBaseEntity.m_fFlags +0x288
    unsigned char m_vecAbsVelocity[12];  // src: schema CBaseEntity.m_vecAbsVelocity +0x28C
    unsigned char m_vecVelocity[104];  // src: schema CBaseEntity.m_vecVelocity +0x298
    unsigned char m_vecBaseVelocity[12];  // src: schema CBaseEntity.m_vecBaseVelocity +0x300
    int m_nPushEnumCount;  // src: schema CBaseEntity.m_nPushEnumCount +0x30C
    unsigned char m_pCollision[8];  // src: schema CBaseEntity.m_pCollision +0x310
    unsigned char m_hEffectEntity[4];  // src: schema CBaseEntity.m_hEffectEntity +0x318
    unsigned char m_hOwnerEntity[4];  // src: schema CBaseEntity.m_hOwnerEntity +0x31C
    unsigned int m_fEffects;  // src: schema CBaseEntity.m_fEffects +0x320
    unsigned char m_hGroundEntity[4];  // src: schema CBaseEntity.m_hGroundEntity +0x324
    float m_flFriction;  // src: schema CBaseEntity.m_flFriction +0x328
    float m_flElasticity;  // src: schema CBaseEntity.m_flElasticity +0x32C
    unsigned char m_Gender;  // src: schema CBaseEntity.m_Gender +0x330
    char m_nWaterLevel;  // src: schema CBaseEntity.m_nWaterLevel +0x331
    bool m_bSimulatedEveryTick;  // src: schema CBaseEntity.m_bSimulatedEveryTick +0x332
    bool m_bAnimatedEveryTick;  // src: schema CBaseEntity.m_bAnimatedEveryTick +0x333
    char m_nMinCPULevel;  // src: schema CBaseEntity.m_nMinCPULevel +0x334
    char m_nMaxCPULevel;  // src: schema CBaseEntity.m_nMaxCPULevel +0x335
    char m_nMinGPULevel;  // src: schema CBaseEntity.m_nMinGPULevel +0x336
    char m_nMaxGPULevel;  // src: schema CBaseEntity.m_nMaxGPULevel +0x337
    char m_iTextureFrameIndex;  // src: schema CBaseEntity.m_iTextureFrameIndex +0x338
    bool m_bSessionPersister;  // src: schema CBaseEntity.m_bSessionPersister +0x339
    bool m_bDisableLowViolence;  // src: schema CBaseEntity.m_bDisableLowViolence +0x33A
    char m_nWaterType;  // src: schema CBaseEntity.m_nWaterType +0x33B
    int m_iEFlags;  // src: schema CBaseEntity.m_iEFlags +0x33C
    unsigned char m_DamageModifiers[48];  // src: schema CBaseEntity.m_DamageModifiers +0x340
    unsigned char m_OnUser1[40];  // src: schema CBaseEntity.m_OnUser1 +0x370
    unsigned char m_OnUser2[40];  // src: schema CBaseEntity.m_OnUser2 +0x398
    unsigned char m_OnUser3[40];  // src: schema CBaseEntity.m_OnUser3 +0x3C0
    unsigned char m_OnUser4[40];  // src: schema CBaseEntity.m_OnUser4 +0x3E8
    int m_iInitialTeamNum;  // src: schema CBaseEntity.m_iInitialTeamNum +0x410
    float m_flNavIgnoreUntilTime;  // src: schema CBaseEntity.m_flNavIgnoreUntilTime +0x414
    unsigned char m_vecAngVelocity[12];  // src: schema CBaseEntity.m_vecAngVelocity +0x418
    float m_flGroundChangeTime;  // src: schema CBaseEntity.m_flGroundChangeTime +0x424
    float m_flGravity;  // src: schema CBaseEntity.m_flGravity +0x428
    bool m_bNetworkQuantizeOriginAndAngles;  // src: schema CBaseEntity.m_bNetworkQuantizeOriginAndAngles +0x42C
    unsigned char m_bLagCompensate[3];  // src: schema CBaseEntity.m_bLagCompensate +0x42D
    float m_flOverriddenFriction;  // src: schema CBaseEntity.m_flOverriddenFriction +0x430
    unsigned int m_pBlocker;  // src: schema CBaseEntity.m_pBlocker +0x434
    float m_flLocalTime;  // src: schema CBaseEntity.m_flLocalTime +0x438
    float m_flVPhysicsUpdateLocalTime;  // src: schema CBaseEntity.m_flVPhysicsUpdateLocalTime +0x43C
    unsigned long long m_limitToEntity;  // src: schema CEnvShake.m_limitToEntity +0x440
    unsigned int m_Amplitude;  // src: schema CEnvShake.m_Amplitude +0x448
    unsigned int m_Frequency;  // src: schema CEnvShake.m_Frequency +0x44C
    unsigned int m_Duration;  // src: schema CEnvShake.m_Duration +0x450
    unsigned int m_Radius;  // src: schema CEnvShake.m_Radius +0x454
    unsigned int m_stopTime;  // src: schema CEnvShake.m_stopTime +0x458
    int m_nextShake;  // src: schema CEnvShake.m_nextShake +0x45C
    unsigned int m_currentAmp;  // src: schema CEnvShake.m_currentAmp +0x460
    unsigned char unk464[12];  // not in schema
    CObjAt470* unk_470;  // +0x470; name unknown
    char m_sub_478;
    void VFunc_17(void* arg1, void* arg2);
};
static_assert(__builtin_offsetof(CEnvShake, unk_470) == 0x470, "layout");
static_assert(__builtin_offsetof(CEnvShake, m_sub_478) == 0x478, "layout");
class CObjAt470 {
public:
    // vtable slot placeholders: VFunc_<n> only fixes slot n; real names unknown
    virtual void VFunc_0();
    virtual void VFunc_1(void*);
};
extern void FUN_7d8a60(void*, void*, void*);
void CEnvShake::VFunc_17(void* arg1, void* arg2) {
    FUN_7d8a60(this, arg1, arg2);
    if (this->unk_470 == 0) {
        return;
    }
    this->unk_470->VFunc_1(&this->m_sub_478);
}
