// game/client/c_playerresource.cpp (client build)
// src: RTTI (.?AVC_PlayerResource@@ vtable client.dll:0xe7b260 slot 1 = 0x7fe930,
//            +0x38 IPredictionCopyable 0xe7b8f8, +0x40 IParticlePropertyOuter 0xe7b8d8,
//            +0x4d8 IGameResources 0xe7b970 / base 0xe7ca50,
//            +0x4e0 CGameEventListener 0xe7b958 / base 0xd12d68 / IGameEventListener2 0xd12d50);
//      work/schemas/client.dll.json C_BaseEntity (0x4d8) & C_PlayerResource (0x998);
//      client.dll:0x7c4ba0 (C_BaseEntity::~C_BaseEntity); globals client.dll:0x11420c8 (g_pPlayerResource),
//      client.dll:0x118d6a0 (g_pGameEventManager2); public Source SDK 2013 game/client/c_playerresource.cpp.
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules `mov qword ptr [g_pPlayerResource], 0` ahead of the vptr store and `mov esi, edx` (0x7fe946..0x7fe954).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/entity_common.h"
#include "source2/color.h"
#include "source2/gameeventlistener.h"
#include "source2/mathlib_types.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

class C_GameEntity : public CEntityInstance {};
static_assert(sizeof(C_GameEntity) == 0x38, "C_GameEntity size");

class IPredictionCopyable {
public:
    virtual void OnPredictionCopy();
};
static_assert(sizeof(IPredictionCopyable) == 0x08, "IPredictionCopyable size");

class IParticlePropertyOuter {
public:
    virtual void OnParticlePropertyEvent();
};
static_assert(sizeof(IParticlePropertyOuter) == 0x08, "IParticlePropertyOuter size");

class CGameSceneNode;
class CRenderComponent;

// src: schema (work/schemas/client.dll.json C_BaseEntity, sizeof 0x4d8, zero filler)
class C_BaseEntity : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    ~C_BaseEntity() override; // src: client.dll:0x7c4ba0

    struct CBodyComponentPtr {
        void* m_pVtable;
        CGameSceneNode* m_pSceneNode;
    };

    CBodyComponentPtr* m_CBodyComponent;                // +0x0048
    uint8_t m_NetworkTransmitComponent[536];            // +0x0050
    CUtlVectorRaw m_sPredictionCopyComment;             // +0x0268
    int64_t m_nLastThinkTick;                           // +0x0280
    CGameSceneNode* m_pGameSceneNode;                   // +0x0288
    CRenderComponent* m_pRenderComponent;               // +0x0290
    void* m_pCollision;                                 // +0x0298
    int32_t m_iMaxHealth;                               // +0x02a0
    int32_t m_iHealth;                                  // +0x02a4
    uint8_t m_lifeState;                                // +0x02a8
    uint8_t m_takedamage;                               // +0x02a9
    uint16_t m_ubInterpolationFrame;                    // +0x02aa
    CBaseHandle m_hSceneObjectController;               // +0x02ac
    int32_t m_nNoInterpolationTick;                     // +0x02b0
    float m_flProxyRandomValue;                         // +0x02b4
    int32_t m_iEFlags;                                  // +0x02b8
    int8_t m_nWaterType;                                // +0x02bc
    bool m_bInterpolateEvenWithNoModel;                 // +0x02bd
    uint16_t m_bPredictionEligible;                     // +0x02be
    int32_t m_nSimulationTick;                          // +0x02c0
    int32_t m_iCurrentThinkContext;                     // +0x02c4
    CUtlVectorRaw m_aThinkFunctions;                    // +0x02c8
    float m_flAnimTime;                                 // +0x02e0
    float m_flSimulationTime;                           // +0x02e4
    int8_t m_nSceneObjectOverrideFlags;                 // +0x02e8
    bool m_bHasSuccessfullyInterpolated;                // +0x02e9
    bool m_bHasAddedVarsToInterpolation;                // +0x02ea
    bool m_bRenderEvenWhenNotSuccessfullyInterpolated;  // +0x02eb
    uint8_t m_nInterpolationLatchDirtyFlags[8];         // +0x02ec
    uint8_t m_ListEntry[20];                            // +0x02f4
    float m_flCreateTime;                               // +0x0308
    float m_flSpeed;                                    // +0x030c
    uint16_t m_EntClientFlags;                          // +0x0310
    bool m_bClientSideRagdoll;                          // +0x0312
    int8_t m_iTeamNum;                                  // +0x0313
    uint32_t m_spawnflags;                              // +0x0314
    int32_t m_nNextThinkTick;                           // +0x0318
    uint32_t m_fFlags;                                  // +0x031c
    Vector m_vecAbsVelocity;                            // +0x0320
    float m_flAbsVelocityW;                             // +0x032c
    uint8_t m_vecVelocity[104];                         // +0x0330
    Vector m_vecBaseVelocity;                           // +0x0398
    CBaseHandle m_hEffectEntity;                        // +0x03a4
    CBaseHandle m_hOwnerEntity;                         // +0x03a8
    uint8_t m_MoveCollide;                              // +0x03ac
    uint8_t m_MoveType;                                 // +0x03ad
    uint8_t m_Gender;                                   // +0x03ae
    uint8_t m_nWaterLevel;                              // +0x03af
    uint32_t m_fEffects;                                // +0x03b0
    CBaseHandle m_hGroundEntity;                        // +0x03b4
    float m_flFriction;                                 // +0x03b8
    float m_flElasticity;                               // +0x03bc
    bool m_bSimulatedEveryTick;                         // +0x03c0
    bool m_bAnimatedEveryTick;                          // +0x03c1
    int8_t m_nMinCPULevel;                              // +0x03c2
    int8_t m_nMaxCPULevel;                              // +0x03c3
    int8_t m_nMinGPULevel;                              // +0x03c4
    uint8_t m_nMaxGPULevel[3];                          // +0x03c5
    float m_flNavIgnoreUntilTime;                       // +0x03c8
    int32_t m_iTextureFrameIndex;                       // +0x03cc
    uint32_t m_ShadowBits;                              // +0x03d0
    float m_flFirstReceivedTime;                        // +0x03d4
    float m_flLastMessageTime;                          // +0x03d8
    uint8_t m_hThink[12];                               // +0x03dc
    uint8_t m_fBBoxVisFlags;                            // +0x03e8
    bool m_bIsValidIKAttachment;                        // +0x03e9
    bool m_bPredictable;                                // +0x03ea
    bool m_bRenderWithViewModels;                       // +0x03eb
    int32_t m_nSplitUserPlayerPredictionSlot;           // +0x03ec
    uint64_t m_hOldMoveParent;                          // +0x03f0
    uint8_t m_Particles[40];                            // +0x03f8
    CUtlVectorRaw m_vecPredictedScriptFloats;           // +0x0420
    uint8_t m_vecPredictedScriptFloatIDs[48];           // +0x0438
    uint8_t m_nNextScriptVarRecordID[16];               // +0x0468
    int32_t m_nAnimGraphNetVarCreationCommandNumber;    // +0x0478
    Vector m_vecAngVelocity;                            // +0x047c
    float m_flGroundChangeTime;                         // +0x0488
    float m_flGravity;                                  // +0x048c
    uint64_t m_DataChangeEventRef;                      // +0x0490
    CUtlVectorRaw m_dependencies;                       // +0x0498
    uint8_t m_nCreationTick[24];                        // +0x04b0
    bool m_bIsDACNPC;                                   // +0x04c8
    bool m_bIsNPC;                                      // +0x04c9
    bool m_bAnimTimeChanged;                            // +0x04ca
    bool m_bSimulationTimeChanged;                      // +0x04cb
    uint8_t m_bIsBlurred[12];                           // +0x04cc
};
static_assert(offsetof(C_BaseEntity, m_CBodyComponent) == 0x48, "C_BaseEntity::m_CBodyComponent offset");
static_assert(sizeof(C_BaseEntity) == 0x4d8, "C_BaseEntity size");

// src: RTTI (.?AVIGameResources@@ vtable client.dll:0xe7ca50 slot 0 = 0x7fe110); public Source 2 igameresources.h
class IGameResources {
public:
    virtual ~IGameResources() {}                              // slot 0 (+0x00)
    virtual const char* GetTeamName(int index);               // slot 1 (+0x08)
    virtual int GetTeamScore(int index);                      // slot 2 (+0x10)
    virtual const Color& GetPlayerColor(CEntityIndex iIndex); // slot 3 (+0x18)
    virtual bool IsConnected(CEntityIndex iIndex);            // slot 4 (+0x20)
    virtual bool IsAlive(CEntityIndex iIndex);                // slot 5 (+0x28)
    virtual bool IsFakePlayer(CEntityIndex iIndex);           // slot 6 (+0x30)
    virtual bool IsLocalPlayer(CEntityIndex iIndex);          // slot 7 (+0x38)
    virtual const char* GetPlayerName(CEntityIndex iIndex);   // slot 8 (+0x40)
    virtual int GetPlayerScore(CEntityIndex iIndex);          // slot 9 (+0x48)
    virtual int GetPing(CEntityIndex iIndex);                 // slot 10 (+0x50)
    virtual int GetDeaths(CEntityIndex iIndex);               // slot 11 (+0x58)
    virtual int GetFrags(CEntityIndex iIndex);                // slot 12 (+0x60)
    virtual int GetTeam(CEntityIndex iIndex);                 // slot 13 (+0x68)
    virtual int GetHealth(CEntityIndex iIndex);               // slot 14 (+0x70)
};
static_assert(sizeof(IGameResources) == 0x08, "IGameResources size");

class C_PlayerResource;
extern C_PlayerResource* g_pPlayerResource; // src: client.dll:0x11420c8

// src: schema (work/schemas/client.dll.json C_PlayerResource, sizeof 0x998, zero filler)
class C_PlayerResource : public C_BaseEntity, public IGameResources, public CGameEventListener {
public:
    ~C_PlayerResource() override; // src: client.dll:0x7fe930 (206 B, scalar deleting dtor)

    CUtlSymbolLarge m_szName[34]; // +0x4f0
    Color m_Colors[32];           // +0x600
    int32_t m_iPing[34];          // +0x680
    int32_t m_iScore[34];         // +0x708
    int32_t m_iDeaths[34];        // +0x790
    bool m_bConnected[36];        // +0x818
    int32_t m_iTeam[34];          // +0x83c
    bool m_bAlive[36];            // +0x8c4
    int32_t m_iHealth[34];        // +0x8e8
    bool m_bIsFakePlayer[36];     // +0x970
    int32_t m_nEventPlayerInfo;   // +0x994
};
static_assert(offsetof(C_PlayerResource, m_szName) == 0x4f0, "C_PlayerResource::m_szName offset");
static_assert(offsetof(C_PlayerResource, m_Colors) == 0x600, "C_PlayerResource::m_Colors offset");
static_assert(offsetof(C_PlayerResource, m_iPing) == 0x680, "C_PlayerResource::m_iPing offset");
static_assert(offsetof(C_PlayerResource, m_iScore) == 0x708, "C_PlayerResource::m_iScore offset");
static_assert(offsetof(C_PlayerResource, m_iDeaths) == 0x790, "C_PlayerResource::m_iDeaths offset");
static_assert(offsetof(C_PlayerResource, m_bConnected) == 0x818, "C_PlayerResource::m_bConnected offset");
static_assert(offsetof(C_PlayerResource, m_iTeam) == 0x83c, "C_PlayerResource::m_iTeam offset");
static_assert(offsetof(C_PlayerResource, m_bAlive) == 0x8c4, "C_PlayerResource::m_bAlive offset");
static_assert(offsetof(C_PlayerResource, m_iHealth) == 0x8e8, "C_PlayerResource::m_iHealth offset");
static_assert(offsetof(C_PlayerResource, m_bIsFakePlayer) == 0x970, "C_PlayerResource::m_bIsFakePlayer offset");
static_assert(offsetof(C_PlayerResource, m_nEventPlayerInfo) == 0x994, "C_PlayerResource::m_nEventPlayerInfo offset");
static_assert(sizeof(C_PlayerResource) == 0x998, "C_PlayerResource size");

// client.dll:0x7fe930 (206 B, scalar deleting dtor)
C_PlayerResource::~C_PlayerResource() {
    g_pPlayerResource = nullptr;
}
