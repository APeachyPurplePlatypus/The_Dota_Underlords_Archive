// src: FUN_6f32c0; RTTI CBaseAnimating vtable slot 216
// (small wrapper/forwarder; callee names are FUN_<rva> / DAT_<rva> addresses)
#include <stddef.h>

class CBaseAnimating;
class CBaseAnimating {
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
    unsigned char m_fEffects;  // src: schema CBaseEntity.m_fEffects +0x320
    int VFunc_216(void* arg1, void* arg2, void* arg3);
};
extern void* FUN_6f31a0(void*, void*, void*, void*);
int CBaseAnimating::VFunc_216(void* arg1, void* arg2, void* arg3) {
    void* rv0 = FUN_6f31a0(this, arg1, arg2, arg3);
    if (rv0 == 0) {
        return 0;
    }
    if ((this->m_fEffects & 0x30) != 0) {
        return 0;
    }
    return 1;
}
