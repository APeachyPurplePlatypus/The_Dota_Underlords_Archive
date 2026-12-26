// src: FUN_0ce4d0; RTTI CDAC_Ability_Enno_PoisonSpin vtable slot 262
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
// toolset: 14.16
#include <stddef.h>

class CDAC_Ability_Enno_PoisonSpin;
class CObjAt478;
class CDAC_Ability_Enno_PoisonSpin {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    long long m_iszPrivateVScripts;
    unsigned char m_pEntity[16];
    unsigned char m_worldGroupId[16];
    unsigned long long m_CScriptComponent;
    unsigned long long m_CBodyComponent;
    unsigned char m_NetworkTransmitComponent[320];
    unsigned char m_aThinkFunctions[24];
    int m_iCurrentThinkContext;
    int m_nLastThinkTick;
    void* m_pGameSceneNode;
    long long m_isSteadyState;
    unsigned char m_lastNetworkChange[16];
    unsigned char m_ResponseContexts[24];
    unsigned char m_iszResponseContext[40];
    int m_iHealth;
    int m_iMaxHealth;
    unsigned char m_lifeState;
    unsigned char m_takedamage;
    bool m_bIsNPC;
    bool m_bIsDACNPC;
    unsigned char m_MoveCollide;
    unsigned char m_MoveType;
    signed char m_nWaterTouch;
    signed char m_nSlimeTouch;
    unsigned long long m_bRestoreInHierarchy;
    unsigned long long m_target;
    float m_flMoveDoneTime;
    unsigned char m_hDamageFilter[4];
    long long m_iszDamageFilterName;
    float m_flAnimTime;
    float m_flSimulationTime;
    float m_flCreateTime;
    bool m_bClientSideRagdoll;
    unsigned char m_ubInterpolationFrame;
    unsigned char m_PreStasisMoveType;
    signed char m_iTeamNum;
    long long m_iGlobalname;
    int m_iSentToClients;
    float m_flSpeed;
    int m_iHammerID;
    unsigned int m_spawnflags;
    int m_nNextThinkTick;
    int m_nSimulationTick;
    unsigned char m_OnKilled[40];
    unsigned int m_fFlags;
    unsigned char m_vecAbsVelocity[12];
    unsigned char m_vecVelocity[104];
    unsigned char m_vecBaseVelocity[12];
    int m_nPushEnumCount;
    void* m_pCollision;
    unsigned char m_hEffectEntity[4];
    unsigned char m_hOwnerEntity[4];
    unsigned int m_fEffects;
    unsigned char m_hGroundEntity[4];
    float m_flFriction;
    float m_flElasticity;
    unsigned char m_Gender;
    signed char m_nWaterLevel;
    bool m_bSimulatedEveryTick;
    bool m_bAnimatedEveryTick;
    signed char m_nMinCPULevel;
    signed char m_nMaxCPULevel;
    signed char m_nMinGPULevel;
    signed char m_nMaxGPULevel;
    signed char m_iTextureFrameIndex;
    bool m_bSessionPersister;
    bool m_bDisableLowViolence;
    signed char m_nWaterType;
    int m_iEFlags;
    unsigned char m_DamageModifiers[48];
    unsigned char m_OnUser1[40];
    unsigned char m_OnUser2[40];
    unsigned char m_OnUser3[40];
    unsigned char m_OnUser4[40];
    int m_iInitialTeamNum;
    float m_flNavIgnoreUntilTime;
    unsigned char m_vecAngVelocity[12];
    float m_flGroundChangeTime;
    float m_flGravity;
    bool m_bNetworkQuantizeOriginAndAngles;
    unsigned char m_bLagCompensate[3];
    float m_flOverriddenFriction;
    unsigned int m_pBlocker;
    float m_flLocalTime;
    float m_flVPhysicsUpdateLocalTime;
    int m_iAbilityIndex;
    bool m_bHidden;
    bool m_bActivated;
    bool m_bToggleState;
    bool m_bRefCountsModifiers;
    int m_iModifierRefCount;
    unsigned int m_bIsEnabled;
    unsigned int m_fCooldown;
    int m_iCastRange;
    float m_flCooldownLength;
    int m_iManaCost;
    float m_flOverrideCastPoint;
    unsigned int m_bAutoCastState;
    float m_flCastStartTime;
    bool m_bInIndefiniteCooldown;
    unsigned char m_bFrozenCooldown[3];
    int m_nCastTimes;
    unsigned int unk474;  // layout gap; not in schema
    CObjAt478* unk_478;  // +0x478; name unknown
    bool m_bInAbilityPhase;
    unsigned char m_bChanneling[3];
    float m_flChannelStartTime;
    int m_iLevel;
    unsigned char m_nOverrideManaCost[124];
    unsigned char m_hCastTarget[4];
    unsigned char m_vCastPosition[12];
    unsigned char m_pIntrinsicBuff[32];
    void* VFunc_262(void* arg1, void* arg2, void* arg3);
};
static_assert(offsetof(CDAC_Ability_Enno_PoisonSpin, unk_478) == 0x478, "CDAC_Ability_Enno_PoisonSpin::unk_478 offset");
static_assert(offsetof(CDAC_Ability_Enno_PoisonSpin, unk_478) == 0x478, "CDAC_Ability_Enno_PoisonSpin::unk_478 offset");
class CObjAt478 {
public:
    unsigned long long unk0;  // vtable pointer slot; not in schema
    unsigned long long unk8;
    void* unk_10;  // +0x10; name unknown
};
static_assert(offsetof(CObjAt478, unk_10) == 0x10, "CObjAt478::unk_10 offset");
static_assert(offsetof(CObjAt478, unk_10) == 0x10, "CObjAt478::unk_10 offset");
extern void FUN_c98c0(void*, int, void*, void*);
void* CDAC_Ability_Enno_PoisonSpin::VFunc_262(void* arg1, void* arg2, void* arg3) {
    if (this->unk_478 == 0) {
        FUN_c98c0(this, 0, arg2, arg3);
        if (this->unk_478 == 0) {
            return this->unk_478;
        }
        return this->unk_478->unk_10;
    }
    return this->unk_478->unk_10;
}
