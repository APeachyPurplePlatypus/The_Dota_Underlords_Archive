// src: FUN_8a2840; RTTI CConstraintAnchor vtable slot 7
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CObjAt1A0;
class CConstraintAnchor;
class CObjAt48;
class CObjAt1A0 {
public:
    unsigned char unk0[72];  // layout unknown
    CObjAt48* unk_48;  // +0x48; name unknown
};
static_assert(__builtin_offsetof(CObjAt1A0, unk_48) == 0x48, "layout");
class CConstraintAnchor {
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
    CObjAt1A0* m_pGameSceneNode;  // src: schema CBaseEntity.m_pGameSceneNode +0x1A0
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
    unsigned long long m_CRenderComponent;  // src: schema CBaseModelEntity.m_CRenderComponent +0x440
    char m_nRenderMode;  // src: schema CBaseModelEntity.m_nRenderMode +0x448
    char m_nRenderFX;  // src: schema CBaseModelEntity.m_nRenderFX +0x449
    bool m_bAllowFadeInView;  // src: schema CBaseModelEntity.m_bAllowFadeInView +0x44A
    unsigned char m_clrRender[5];  // src: schema CBaseModelEntity.m_clrRender +0x44B
    unsigned char m_RenderAttributeIDs[16];  // src: schema CBaseModelEntity.m_RenderAttributeIDs +0x450
    unsigned char m_RenderAttributeValues[64];  // src: schema CBaseModelEntity.m_RenderAttributeValues +0x460
    unsigned int m_LightGroup;  // src: schema CBaseModelEntity.m_LightGroup +0x4A0
    unsigned int m_bRenderToCubemaps;  // src: schema CBaseModelEntity.m_bRenderToCubemaps +0x4A4
    unsigned char m_Collision[168];  // src: schema CBaseModelEntity.m_Collision +0x4A8
    unsigned char m_Glow[72];  // src: schema CBaseModelEntity.m_Glow +0x550
    float m_flGlowBackfaceMult;  // src: schema CBaseModelEntity.m_flGlowBackfaceMult +0x598
    unsigned int m_fadeMinDist;  // src: schema CBaseModelEntity.m_fadeMinDist +0x59C
    unsigned int m_fadeMaxDist;  // src: schema CBaseModelEntity.m_fadeMaxDist +0x5A0
    float m_flFadeScale;  // src: schema CBaseModelEntity.m_flFadeScale +0x5A4
    float m_flShadowStrength;  // src: schema CBaseModelEntity.m_flShadowStrength +0x5A8
    int m_nAddDecal;  // src: schema CBaseModelEntity.m_nAddDecal +0x5AC
    unsigned char m_vDecalPosition[12];  // src: schema CBaseModelEntity.m_vDecalPosition +0x5B0
    unsigned char m_vDecalForwardAxis[12];  // src: schema CBaseModelEntity.m_vDecalForwardAxis +0x5BC
    float m_flDecalHealBloodRate;  // src: schema CBaseModelEntity.m_flDecalHealBloodRate +0x5C8
    float m_flDecalHealHeightRate;  // src: schema CBaseModelEntity.m_flDecalHealHeightRate +0x5CC
    unsigned char m_vecViewOffset[104];  // src: schema CBaseModelEntity.m_vecViewOffset +0x5D0
    unsigned char m_CHitboxComponent[24];  // src: schema CBaseAnimating.m_CHitboxComponent +0x638
    unsigned char m_vecForce[12];  // src: schema CBaseAnimating.m_vecForce +0x650
    int m_nForceBone;  // src: schema CBaseAnimating.m_nForceBone +0x65C
    unsigned char m_HandPoses[25];  // src: schema CBaseAnimating.m_HandPoses +0x660
    bool m_bShouldAnimateDuringGameplayPause;  // src: schema CBaseAnimating.m_bShouldAnimateDuringGameplayPause +0x679
    bool m_bAnimGraphUpdateEnabled;  // src: schema CBaseAnimating.m_bAnimGraphUpdateEnabled +0x67A
    char m_nMuzzleFlashParity;  // src: schema CBaseAnimating.m_nMuzzleFlashParity +0x67B
    float m_flDissolveStartTime;  // src: schema CBaseAnimating.m_flDissolveStartTime +0x67C
    unsigned char m_OnIgnite[232];  // src: schema CBaseAnimating.m_OnIgnite +0x680
    unsigned char m_Easings[56];  // src: schema CBaseAnimating.m_Easings +0x768
    float m_massScale;  // src: schema CConstraintAnchor.m_massScale +0x7A0
    CObjAt1A0* VFunc_7(void* arg1, void* arg2, void* arg3);
};
class CObjAt48 {
public:
    unsigned char unk0[64];  // layout unknown
    void* unk_40;  // +0x40; name unknown
};
static_assert(__builtin_offsetof(CObjAt48, unk_40) == 0x40, "layout");
extern void* g_unk_12538a0;
extern void FUN_6f2410(void*, void*, void*, void*);
extern void FUN_8a25f0(void*, void*, float);
extern CObjAt1A0* FUN_b2b7e0(void*, void*);
CObjAt1A0* CConstraintAnchor::VFunc_7(void* arg1, void* arg2, void* arg3) {
    FUN_6f2410(this, arg1, arg2, arg3);
    if (this->m_pGameSceneNode->unk_48 == 0) {
        return this->m_pGameSceneNode;
    }
    if (this->m_pGameSceneNode->unk_48->unk_40 == 0) {
        return this->m_pGameSceneNode;
    }
    FUN_8a25f0(this->m_pGameSceneNode->unk_48, this, this->m_massScale);
    return FUN_b2b7e0(g_unk_12538a0, this);
}
