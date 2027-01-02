#pragma once
// src: schema (work/schemas/server.dll.json — Source 2 server entity & gamerules layouts)
// Verified against RTTI vtables and schema sizes in server.dll (CBaseEntity 0x440,
// CPointEntity 0x440, CServerOnlyEntity 0x440, CLogicalEntity 0x440,
// CInfoDynamicShadowHint 0x458, CInfoSpawnGroupLoadUnload 0x540, CTeam 0x508,
// CTriggerCamera 0x4d0, CDAC_Ability 0x538, CDAC_NPC 0x8a0, CSceneEntity 0x8e0,
// CBaseModelEntity 0x638, CBaseAnimating 0x7a0, CBaseAnimatingOverlay 0x7a0,
// CBaseFlex 0x838, CBaseCombatCharacter 0xa38, CBasePlayer 0x1510,
// CBaseCombatWeapon 0x908, CGameRules 0x90, CMultiplayRules 0xc8).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

// The server module's switch for the shared networked-variable macros (networkvar.h: CNetworkVar members report their
// changes to the holder). The SDK passes GAME_DLL on the compiler command line; the area recipe has no /D, so the
// module's root header defines it. A unit that includes client_entities.h BEFORE this header gets the silent form.
#ifndef GAME_DLL
#define GAME_DLL
#endif
#include "client_entities.h"
#include "playernet_vars.h"
#include "gameentitysystem.h"
#include "entity_io_output.h"
#include "status_tag_proxy.h"
#include "footstep_landed_tag_listener.h"
#include "snd_op_event_guid.h"
#include "takedamageinfo.h"
#include "server_fog.h"
#include "ragdoll_types.h" // ragdoll_t
#include "flex_local_to_global.h"
#include "server_entity_aliases.h" // DECLARE_ENTITY_CLASS_ALIAS
#include "usercmd.h"
#include "tier1/utllinkedlist.h"
#include "tier1/utlhashdict.h"
#include "tier1/utlhashmap.h" // CDAC_NPC::m_mapPseudoRandom

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // src: imp:tier0.dll!?DevWarning@@YAXPEBDZZ
// src: server.dll:0xbd9e20; guess: name (checks if pChild schema class binding derives from pBase)
bool SchemaClassBinding_InheritsFrom(const CSchemaClassBinding* pChild, const CSchemaClassBinding* pBase);

// src: public Source SDK eiface.h
enum MapLoadType_t {
    MapLoad_NewGame = 0,
    MapLoad_LoadGame,
    MapLoad_Transition,
    MapLoad_Background,
};

// ---- Source 2 CGlobalVarsBase (server.dll gpGlobals @ 0x125e630) ----
struct CGlobalVarsBase {
    float m_flRealTime;       // +0x00
    int32_t m_nFrameCount;    // +0x04
    float m_flAbsFrameTime;   // +0x08
    float m_flFrameTime;      // +0x0c
    float m_flCurTime;        // +0x10
    int32_t m_nMaxClients;    // +0x14
    int32_t m_nTickCount;     // +0x18
    float m_flTickInterval;   // +0x1c
    float m_flTimerTime;      // +0x20 guess: name; the interval timers read it outside the simulation (server.dll:0x7ba8eb, 0x7bf06b)
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInSimulation;     // +0x30
    bool m_bTimeValid;        // +0x31
    const char* m_pszMapName; // +0x38
    void* m_pReserved40;      // +0x40
    void* m_pReserved48;      // +0x48
    MapLoadType_t m_eLoadType; // +0x50 CLogicAuto::Think 0x87dac0 has one output per value, CCommentarySystem 0x80abd0 leaves for 1 and 3; public Source SDK globalvars_base.h
    int32_t m_nReserved54;    // +0x54
    int32_t m_nMaxEdicts;     // +0x58

    float GetCurTime() const {
        if (!m_bTimeValid && !m_bInSimulation && m_pfnInit) {
            m_pfnInit(1);
        }
        return m_flCurTime;
    }
    // guess: name; expanded in CRagdoll::VPhysicsUpdate (server.dll:0x92d6b4, client.dll:0x88d7b4)
    float GetRenderTime() const {
        if (!m_bTimeValid && m_bInSimulation && m_pfnInit) {
            m_pfnInit(0);
        }
        return m_flTimerTime;
    }
};
static_assert(offsetof(CGlobalVarsBase, m_flFrameTime) == 0x0c, "CGlobalVarsBase::m_flFrameTime");
static_assert(offsetof(CGlobalVarsBase, m_flCurTime) == 0x10, "CGlobalVarsBase::m_flCurTime");
static_assert(offsetof(CGlobalVarsBase, m_pfnInit) == 0x28, "CGlobalVarsBase::m_pfnInit");
static_assert(offsetof(CGlobalVarsBase, m_pszMapName) == 0x38, "CGlobalVarsBase::m_pszMapName");
static_assert(offsetof(CGlobalVarsBase, m_nMaxEdicts) == 0x58, "CGlobalVarsBase::m_nMaxEdicts");
extern CGlobalVarsBase* gpGlobals;

// ---- Owned CUtlString with RAII Purge destructor (server.dll:0xbddc80 Set / 0xbdd1b0 Purge) ----
class CUtlStringOwned {
public:
    const char* m_pString;

    CUtlStringOwned() : m_pString(nullptr) {}
    explicit CUtlStringOwned(const char* pStr) : m_pString(nullptr) { Set(pStr); }
    CUtlStringOwned(CUtlStringOwned&& other) noexcept : m_pString(other.m_pString) {
        other.m_pString = nullptr;
    }
    CUtlStringOwned& operator=(CUtlStringOwned&& other) noexcept {
        const char* pMoved = other.m_pString;
        if (m_pString) {
            Purge();
        }
        m_pString = pMoved;
        other.m_pString = nullptr;
        return *this;
    }
    ~CUtlStringOwned() {
        if (m_pString) {
            Purge();
        }
    }
    void Set(const char* pStr);
    void Purge();
    int Length() const { return m_pString ? static_cast<int>(strlen(m_pString)) : 0; }
};
static_assert(sizeof(CUtlStringOwned) == 8, "CUtlStringOwned size");

// ---- Authentic tier1 CUtlVector<T>::AddToTail helper for entity TUs ----
template <class T>
inline int UtlVector_AddToTail(CUtlVector<T>& vec, const T& src) {
    int elem = vec.m_Size;
    if (elem == vec.m_Memory.NumAllocated()) {
        vec.m_Memory.Grow(1);
    }
    ++vec.m_Size;
    ::new (&vec.m_Memory[elem]) T(src);
    return elem;
}

// Older spelling of the output class in this header. src: RTTI .?AVCEntityIOOutput@@
typedef CEntityIOOutput CEntityOutput;

enum notify_system_event_t : int; // notify_manager.h
struct notify_system_event_params_t;
class CGameTrace;
class ISchemaSystemTypeScope; // schemasystem/schemasystem.h (argument of the per-class Schema_RegisterFieldTypes)

// ---- Source 2 CEntityByClassnameIterator (server.dll:0xb1c8f0 ctor / 0xb2a3f0 Next) ----
class CEntityByClassnameIterator {
public:
    CEntityByClassnameIterator(CBaseEntity* pStart, const char* pszClassname, int nArg3, int nArg4);
    explicit CEntityByClassnameIterator(const char* pszClassname, void* pFilter = nullptr, int nIterType = 0); // server.dll:0xb1c920; guess: the names of the last two (stored at +0x08 and +0x10)
    CBaseEntity* Next();

    uint64_t m_aIterFields[5];
};
static_assert(sizeof(CEntityByClassnameIterator) == 0x28, "CEntityByClassnameIterator size");

// ---- Source 2 CNetworkTransmitComponent (schema server.dll.json: sizeof 0x140) ----
struct CTransmitProxy {
    void* m_pVTable;        // +0x00
    uint64_t m_nField08;    // +0x08
    uint64_t m_nField10;    // +0x10
    bool m_bActive;         // +0x18
};

struct CNetworkTransmitComponent {
    void* m_pVTable;                       // +0x000
    uint64_t m_nField08;                   // +0x008
    CTransmitProxy* m_pTransmitProxy;      // +0x010 (CBaseEntity+0x50)
    Vector m_vecTransmitCenter;            // +0x018 (CBaseEntity+0x58)
    uint32_t m_aTransmitAreas[64];         // +0x024..+0x124 (CBaseEntity+0x64)
    int32_t m_nTransmitAreaCount;          // +0x124 (CBaseEntity+0x164)
    uint32_t m_nTransmitFlags;             // +0x128 (CBaseEntity+0x168)
    bool m_bTransmitStateCached;           // +0x12c (CBaseEntity+0x16c)
    bool m_bTransmitStateDirty;            // +0x12d (CBaseEntity+0x16d)
    uint16_t m_nTransmitStateAlign;        // +0x12e
    CBaseEntity* m_pOuter;                 // +0x130 (CBaseEntity+0x170)
    uint16_t m_nField138;                  // +0x138
    uint16_t m_nTransmitStateOwnedCounter; // +0x13a (CBaseEntity+0x17a)
    uint32_t m_nField13c;                  // +0x13c
};
static_assert(offsetof(CNetworkTransmitComponent, m_pTransmitProxy) == 0x10, "CNetworkTransmitComponent::m_pTransmitProxy");
static_assert(offsetof(CNetworkTransmitComponent, m_vecTransmitCenter) == 0x18, "CNetworkTransmitComponent::m_vecTransmitCenter");
static_assert(offsetof(CNetworkTransmitComponent, m_nTransmitFlags) == 0x128, "CNetworkTransmitComponent::m_nTransmitFlags");
static_assert(offsetof(CNetworkTransmitComponent, m_bTransmitStateCached) == 0x12c, "CNetworkTransmitComponent::m_bTransmitStateCached");
static_assert(offsetof(CNetworkTransmitComponent, m_pOuter) == 0x130, "CNetworkTransmitComponent::m_pOuter");
static_assert(offsetof(CNetworkTransmitComponent, m_nTransmitStateOwnedCounter) == 0x13a, "CNetworkTransmitComponent::m_nTransmitStateOwnedCounter");
static_assert(sizeof(CNetworkTransmitComponent) == 0x140, "CNetworkTransmitComponent size");

struct CBodyComponentServer {
    void* m_pVTable;               // +0x00
    CGameSceneNode* m_pSceneNode;  // +0x08
    CUtlVector<CGameSceneNode*> m_vecSceneNodes; // +0x10 guess: name; every model of the entity (server.dll:0x7d9267, 0x804749)
};

struct CViewVectors {
    Vector m_vView;        // +0x00
    Vector m_vHullMin;     // +0x0c
    Vector m_vHullMax;     // +0x18
    Vector m_vDuckHullMin; // +0x24
    Vector m_vDuckHullMax; // +0x30
    Vector m_vDuckView;    // +0x3c
    Vector m_vObsHullMin;  // +0x48
    Vector m_vObsHullMax;  // +0x54
    Vector m_vDeadViewHeight; // +0x60 (public SDK; g_DefaultViewVectors server.dll:0x11f7a70 holds 0 0 14)
};
static_assert(offsetof(CViewVectors, m_vHullMin) == 0x0c, "CViewVectors::m_vHullMin");
static_assert(offsetof(CViewVectors, m_vDuckHullMin) == 0x24, "CViewVectors::m_vDuckHullMin");
static_assert(offsetof(CViewVectors, m_vObsHullMin) == 0x48, "CViewVectors::m_vObsHullMin");
static_assert(sizeof(CViewVectors) == 0x6c, "CViewVectors size");
extern CViewVectors g_DefaultViewVectors; // server.dll:0x11f7a70

struct CServerFogParams {
    void* m_pVTable;               // +0x00
    Vector dirPrimary;             // +0x08
    uint32_t colorPrimary;         // +0x14
    uint32_t colorSecondary;       // +0x18
    uint32_t colorPrimaryLerpTo;   // +0x1c
    uint32_t colorSecondaryLerpTo; // +0x20
    float start;                   // +0x24
    float end;                     // +0x28
    float farz;                    // +0x2c
    float maxdensity;              // +0x30
    float exponent;                // +0x34
    float HDRColorScale;           // +0x38
    float skyboxFogFactor;         // +0x3c
    float skyboxFogFactorLerpTo;   // +0x40
    float startLerpTo;             // +0x44
    float endLerpTo;               // +0x48
    float maxdensityLerpTo;        // +0x4c
    float lerptime;                // +0x50
    float duration;                // +0x54
    bool enable;                   // +0x58
    bool blend;                    // +0x59
    bool m_bNoReflectionFog;       // +0x5a
    bool m_bPadding;               // +0x5b
    uint32_t m_nReserved5c;        // +0x5c

    CServerFogParams(); // server.dll:0x3d5670
};
static_assert(offsetof(CServerFogParams, start) == 0x24, "CServerFogParams::start");
static_assert(offsetof(CServerFogParams, maxdensity) == 0x30, "CServerFogParams::maxdensity");
static_assert(offsetof(CServerFogParams, enable) == 0x58, "CServerFogParams::enable");
static_assert(sizeof(CServerFogParams) == 0x60, "CServerFogParams size");

// ---- Server CCollisionProperty helper calls (CCollisionProperty defined in client_entities.h) ----
// src: guess - CBreakable::CreateVPhysics tests the returned pointer at server.dll:0x841c11.
void* CollisionProp_SetSolidParams(CCollisionProperty* pProp, int nSolid, int nCollisionGroup, bool bExtra); // server.dll:0x8044c0; the last argument is set as a byte (0x8d0754)
bool CollisionProp_UpdateCollision(CCollisionProperty* pProp); // server.dll:0x804db0; sets bit 5 of the function mask, true when it was clear; guess: name
void CollisionProp_SetSolid(CCollisionProperty* pProp, int8_t nSolid);                             // server.dll:0x8056a0
void CollisionProp_SetCollisionBounds(CCollisionProperty* pProp, const Vector& mins, const Vector& maxs); // server.dll:0x8057e0
void CollisionProp_MarkSurroundingBoundsDirty(CCollisionProperty* pProp);                          // server.dll:0x8064e0

// ---- Source 2 CPlayerState (schema server.dll.json: sizeof 0x38) ----
struct CPlayerState {
    void* m_pVTable;         // +0x00
    uint8_t deadflag;        // +0x08
    bool hltv;               // +0x09 (CBasePlayer+0xce9)
    QAngle v_angle;          // +0x0c (CBasePlayer+0xcec)
    uint64_t netname;        // +0x18
    uint32_t fixangle;       // +0x20
    QAngle anglechange;      // +0x24
    uint32_t frags;          // +0x30
    uint32_t deaths;         // +0x34 (CBasePlayer+0xd14)
};
static_assert(offsetof(CPlayerState, hltv) == 0x09, "CPlayerState::hltv");
static_assert(offsetof(CPlayerState, v_angle) == 0x0c, "CPlayerState::v_angle");
static_assert(offsetof(CPlayerState, deaths) == 0x34, "CPlayerState::deaths");
static_assert(sizeof(CPlayerState) == 0x38, "CPlayerState size");

// ---- Forward declarations for server entity interfaces ----

class CBasePlayer;
class IPlayerVehicle {
public:
    virtual void VSlot0(); virtual void VSlot1();
    virtual int GetPassengerRole(CBasePlayer* pPassenger);  // slot 2 (+0x10); with slot 4: public Source SDK iservervehicle.h, asked by 0x7c31f0
    virtual void GetVehicleViewPosition(int nRole, Vector* pOrigin, QAngle* pAngles, float* pFOV = nullptr); // slot 3 (+0x18): 0x7eb170; public Source SDK
    virtual bool IsPassengerUsingStandardWeapons(int nRole); // slot 4 (+0x20)
    virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
    virtual void VSlot8();
    virtual CBaseEntity* GetVehicleEnt(); // slot 9 (+0x48)
    virtual void VSlot10(); virtual void VSlot11(); virtual void VSlot12(); virtual void VSlot13();
    virtual void VSlot14(); virtual void VSlot15(); virtual void VSlot16();
    virtual void SetupMove(void* pPlayer, void* pMove); // slot 17 (+0x88)
};

class IAmmoDefSystem {
public:
    virtual void AmmoSlot0();
    virtual void AmmoSlot1();
    virtual int GetAmmoValue(int nAmmoType, int nExtra); // slot 2 (+0x10)
};
extern IAmmoDefSystem* g_pAmmoDefSystem;

class IScorer {
public:
    virtual CBaseEntity* GetScorer() = 0; // slot 0 (+0x00)
};

// src: public Source SDK game/shared/ichoreoeventcallback.h; the table at +0x440 of CSceneEntity (server.dll:0xf80e98) has these
//      four slots and no destructor: 0x93fbf0, 0x940770, 0x941150, 0x941420.
class CChoreoScene;
class CChoreoEvent;
class IChoreoEventCallback {
public:
    virtual void StartEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual void EndEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual void ProcessEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
    virtual bool CheckEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) = 0;
};
static_assert(sizeof(IChoreoEventCallback) == 0x08, "IChoreoEventCallback size");

typedef struct HSCRIPT__* HSCRIPT; // src: public SDK vscript/ivscript.h (script instance handle); same as vscript/hscript.h

static_assert(offsetof(CTakeDamageInfo, m_flDamage) == 0x44, "CTakeDamageInfo::m_flDamage");
static_assert(offsetof(CTakeDamageInfo, m_flOriginalDamage) == 0x68, "CTakeDamageInfo::m_flOriginalDamage");
static_assert(sizeof(CTakeDamageInfo) == 0x98, "CTakeDamageInfo size");

struct CPlayerAmmoSlot {
    uint64_t m_nHeaderA;
    uint64_t m_nHeaderB;
    int32_t m_nCount; // +0x10
};

struct acttable_t {
    int32_t baseAct;
    int32_t weaponAct;
    bool required;
};
static_assert(sizeof(acttable_t) == 0x0c, "acttable_t size");

struct autoaim_params_t {
    Vector m_vecAutoAimDir;   // +0x00
    Vector m_vecAutoAimPoint; // +0x0c
    CBaseHandle m_hAutoAimEntity; // +0x18
    float m_fScale;           // +0x1c
    float m_fMaxDist;         // +0x20
    float m_fMaxDeflection;   // +0x24
    bool m_bStopShooting;     // +0x28
    bool m_bAutoAimAssisting; // +0x29
    bool m_bAutoAimTarget;    // +0x2a
};
static_assert(offsetof(autoaim_params_t, m_hAutoAimEntity) == 0x18, "autoaim_params_t::m_hAutoAimEntity");
static_assert(offsetof(autoaim_params_t, m_bAutoAimTarget) == 0x2a, "autoaim_params_t::m_bAutoAimTarget");

struct CPlayerTransmitInfo {
    void* m_pClientInfo;         // +0x00
    CBaseEntity* m_pPlayer;      // +0x08
    void* m_pTeam;               // +0x10
    CBaseEntity* m_pObserverTarget; // +0x18
    int32_t m_iTeamNum;          // +0x20
    int32_t m_iTeamNumCopy;      // +0x24
    bool m_bFlag28;              // +0x28
    bool m_bIsHLTV;              // +0x29
    bool m_bIsLowViolence;       // +0x2a
    bool m_bIsObserver;          // +0x2b
};
static_assert(offsetof(CPlayerTransmitInfo, m_bIsObserver) == 0x2b, "CPlayerTransmitInfo::m_bIsObserver");

class CTeamSpawnPoint;
class CBaseCombatWeapon;
class CBaseAnimating;
// src: guess - the player info filled at 0x8df190 is the prefix consumed by ShouldTransmit.
struct CCheckTransmitInfo : CPlayerTransmitInfo {};
static_assert(offsetof(CCheckTransmitInfo, m_pTeam) == 0x10, "transmit team");
static_assert(offsetof(CCheckTransmitInfo, m_bIsLowViolence) == 0x2a, "low violence flag");
class CTriggerCamera;
class CChoreoScene;
class CChoreoEvent;
class CChoreoActor;
class CBaseFlex;
class CDAC_ModifierManager;
class CDAC_Modifier;
class CDAC_Ability;
class KeyValues;
struct SndOpEventGuid_t; // source2/server_lerpdata.h (8-byte sound event guid returned by CBaseEntity::EmitSound)

// ---- Source 2 ConVar (tier1/convar.h — verified in server.dll:0x85f270, 0x89af20, 0x89b6c3, 0x8ef110) ----
#ifndef SOURCE2_TIER1_CONVAR_DEFINED
#define SOURCE2_SERVER_CONVAR_DEFINED
class ConVar {
public:
    void* m_pVTable;               // +0x00
    ConVar* m_pNext;               // +0x08
    bool m_bRegistered;            // +0x10
    const char* m_pszName;         // +0x18
    const char* m_pszHelpString;   // +0x20
    uint64_t m_nFlags;             // +0x28
    void* m_pChangeCallback;       // +0x30
    ConVar* m_pParent;             // +0x38
    const char* m_pszDefaultValue; // +0x40
    const char* m_pszString;       // +0x48
    uint32_t m_StringLength;       // +0x50
    float m_fValue;                // +0x54
    int32_t m_nValue;              // +0x58

    // tier1 ConVar::GetFloat/GetInt read the parent (server.dll:0x89ab50 loads [&weaponstay + 0x38] then +0x58)
    float GetFloat() const { return m_pParent->m_fValue; }
    int GetInt() const { return m_pParent->m_nValue; }
    bool GetBool() const { return !!GetInt(); }
    // The same body as source2/tier1/convar.h (server.dll:0x89b690). 1 << 12 is FCVAR_NEVER_AS_STRING.
    const char* GetString() const {
        if (m_nFlags & (1 << 12))
            return "FCVAR_NEVER_AS_STRING";
        const char* str = m_pParent->m_pszString;
        return str ? str : "";
    }
};
static_assert(offsetof(ConVar, m_pParent) == 0x38, "ConVar::m_pParent");
static_assert(offsetof(ConVar, m_pszString) == 0x48, "ConVar::m_pszString");
static_assert(offsetof(ConVar, m_fValue) == 0x54, "ConVar::m_fValue");
static_assert(offsetof(ConVar, m_nValue) == 0x58, "ConVar::m_nValue");
#endif

extern ConVar buddha; // src: server.dll:0x12897a0 str "buddha" ("Player takes damage but won't die")

// ---- CBaseEntity (schema server.dll.json: sizeof 0x440, 81 fields) ----
// src: public Source SDK iservervehicle.h IServerVehicle; server.dll:0x7c4700 and 0x7c0e90 ask for passenger 0 through slot 1.
class IServerVehicle {
public:
    virtual void VehicleSlot0();
    virtual CBaseEntity* GetPassenger(int nRole = 0); // guess: the parameter's name
};

#include "entity_thinkfunc.h"

class CBaseEntity : public CGameEntity {
public:
    typedef CBaseEntity ThisClass;
    ~CBaseEntity() override; // src: server.dll:0x7d01c0 (called by CKeepUpright at 0x8a1357)
    CBaseEntity(); // server.dll:0x7cfa00 (called by every derived constructor and by the schema class ops, e.g. 0x3c9980)
    // public Source SDK baseentity.h, over the scene node links of this engine
    CBaseEntity* FirstMoveChild() const { return SceneNodeOwner(m_pGameSceneNode->m_pChild); }
    CBaseEntity* NextMovePeer() const { return SceneNodeOwner(m_pGameSceneNode->m_pNextSibling); }
    CBaseEntity* GetOwnerEntity() const; // public Source SDK baseentity.h; body in server_entity_handle_lookup.h
    static CBaseEntity* SceneNodeOwner(void* pNode) { return pNode ? static_cast<CBaseEntity*>(static_cast<CGameSceneNode*>(pNode)->m_pOwner) : nullptr; } // guess: name
    void PhysicsRelinkChildren(float dt); // server.dll:0x7d71c0; public Source SDK baseentity.h
    void VPhysicsUpdatePusher(class IPhysicsObjectBody* pPhysics); // server.dll:0x7d6b40; public Source SDK baseentity.h
    void RemoveDeferred(); // server.dll:0x7df890; public Source SDK baseentity.h
    void FollowEntity(CBaseEntity* pBaseEntity, bool bBoneMerge = true); // server.dll:0x3ac830; public Source SDK baseentity.h
    void StopFollowingEntity(); // server.dll:0x3ac6c0; public Source SDK baseentity.h
    void SUB_Remove(); // server.dll:0x969100; public Source SDK subs.cpp (think function)
    void SUB_CallUseToggle(); // server.dll:0x7e6830; public Source SDK subs.cpp (think function)
    // slots 0 (Schema_DynamicBinding) and 1 (destructor) come from IHandleEntity (entity_common.h)
    virtual CBaseHandle GetEntityHandle(); // slot 2 (+0x10): same name as in client_entities.h; server.dll:0x802093 (entity list walk) reads the returned handle
    virtual void EntSlot3();
    virtual void OnPostCreate(); // src: guess - slot 4 (+0x20): CEntityInstance 0xb182e0, CBaseEntity 0x3a4050 (initializes m_CBodyComponent->m_pSceneNode), CDACPlayer 0x2eee30
    virtual void Precache(class CEntityPrecacheContext* pContext); // slot 5 (+0x28): public Source 2 SDK
    virtual void EntSlot6(); virtual void Spawn(const CEntityKeyValues* pKeyValues); /* slot 7: CEntityInstance body 0xb1a440 runs the script hook "Spawn"; CBaseEntity 0x7d94a0 (h1) */
    virtual void PostDataUpdate(int updateType); // slot 8, src: guess - server.dll:0xb2a9af
    virtual void Activate(int nActivateType); // slot 9 (+0x48): 0x7d06f0; public Source SDK baseentity.h; guess: the parameter (every override hands it to its base)
    virtual void UpdateOnRemove();            // slot 10 (+0x50): 0x7d5ab0; public Source SDK baseentity.h
    virtual void OnDormantStateChanged(int nOldState, int nNewState); /* slot 11 (+0x58): 0x7d81d0, instance body 0xb19600; name of the recorded client counterpart */ virtual void EntSlot12(); virtual void DrawDebugGeometryOverlays(uint64_t nDebugBits); /* slot 13 (+0x68): 0x3a8aa0; public Source SDK baseentity.h; the bits are a parameter here */
    virtual int Save(class ISaveFull& save); // slot 14 (+0x70): 0x3ad240; public Source SDK baseentity.h; ISaveFull: csave_block_ops.h
    virtual int Restore(class IRestore& restore); // src: guess - slot 15, server.dll:0x7d8760 delegates to entity identity restore
    virtual void EntSlot16();
    virtual void OnRestore(); // slot 17 (+0x88): CSceneEntity 0x93bc20, CInstancedSceneEntity 0x945c40; public Source SDK baseentity.h
    virtual uint32_t GetHierarchyTransmitFlags(); // slot 18 (+0x90)
    virtual void EntSlot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 20 (+0xa0)
    virtual void EntSlot21(); virtual void LogEntityMessage(const char* pszFunction, const char* pszMessage); /* slot 22 (+0xb0): 0x3ae340 logs "%d:%s::%s %s"; guess: names */ virtual void EntSlot23(); virtual void EntSlot24();
    virtual datamap_t* GetDataDescMap(); /* slot 25, server.dll:0x95a22d */ virtual void EntSlot26();
    virtual CCollisionProperty* GetCollisionProp(); // slot 27 (+0xd8)
    virtual void EntSlot28(); virtual bool ShouldIgnoreDamage(const CTakeDamageInfo& info); /* src: guess - slot 29, CPushable 0x843310 */ virtual void ApplyDamageScales(CTakeDamageInfo& info); /* slot 30 (+0xf0): 0x7d1050 scales by slots 185 and 186; guess: name */ virtual void OnPostTakeDamage(const CTakeDamageInfo& info); /* src: guess - slot 31 (+0xf8): CBaseEntity 0x7d1100, CBreakable 0x8433b0, CPhysBox 0x8d19a0 */ virtual void EntSlot32();
    // Declaration order (mac552 / linux552 CBaseEntity vtables, 211 slots): MSVC slots 32..38 are Itanium 33..37 plus
    // two functions whose Itanium slots sit in 202..210 among never-overridden `return 0` stubs. So two of these seven
    // are overloads DECLARED about 170 virtuals later, which MSVC pulls up in front of their first-declared sibling:
    // slot 36 (overload of slot 37; certain) and slot 33 or 34 (overload of the other; guess: 33, by the rule that the
    // later-declared overload comes first). When these get names, 33 shares its name with 34 and 36 with 37, and the
    // two declarations belong after slot 201; the placeholders below keep slot order because they have no signatures.
    virtual void EntSlot33(); virtual void EntSlot34(); virtual void ApplySpawnKeyValues(const CEntityKeyValues* pKeyValues); /* slot 35 (+0x118): 0x3a4ef0, called by Spawn; guess: name */ virtual void EntSlot36(); virtual void EntSlot37(); virtual void EntSlot38(CWeakHandle<struct InfoForResourceTypeCModel> hOldModel, CWeakHandle<struct InfoForResourceTypeCModel> hNewModel); /* slot 38 (+0x130): called at 0x7872b5 with the model before and after; guess: parameter names */ virtual void SetOwnerEntity(CBaseEntity* pOwner); /* slot 39 (+0x138): 0x7d8d90 writes m_hOwnerEntity; public Source SDK baseentity.h */ virtual void EntSlot40();
    virtual void EntSlot41(); virtual void EntSlot42();
    virtual CBaseAnimating* GetBaseAnimating(); /* src: guess - slot 43 returns this in CBaseAnimating, null in CBaseEntity */
    virtual void EntSlot44(); virtual void EntSlot45(); virtual bool UsesAnimGraph(); /* slot 46 (+0x170): 0x95290 false, CBaseAnimating 0x951f0 true, CDynamicProp 0x437fc0 returns m_bUseAnimGraph; guess: name */
    virtual bool IsAnimatingModel(); // slot 47 (+0x178)
    virtual void EntSlot48();
    virtual void EntSlot49(); virtual void EntSlot50();
    virtual int Classify(); // slot 51 (+0x198)
    virtual void EntSlot52(); virtual bool CreateVPhysics(); /* slot 53 (+0x1a8): CBreakable 0x841bd0, CFuncBrush 0x7f84e0; public Source SDK baseentity.h */ virtual void EntSlot54();
    virtual void VPhysicsDestroyObject(); // slot 55 (+0x1b8): called before a ragdoll (0x6f8767), by weapon Equip and player removal; public Source SDK baseentity.h
    virtual void VPhysicsUpdate(class IPhysicsObjectBody* pPhysics); // slot 56 (+0x1c0): base 0x3a6270, CPhysBox 0x8d0f50; public Source SDK baseentity.h
    virtual void EntSlot57(); virtual void EntSlot58(); virtual int VPhysicsTakeDamage(const CTakeDamageInfo& info); /* slot 59 (+0x1d8): 0x7d16b0, called by CPhysBox 0x8d1922; public Source SDK baseentity.h */
    virtual void VPhysicsShadowCollision(int index, struct gamevcollisionevent_t* pEvent); // slot 60 (+0x1e0): CBaseCombatCharacter 0x7c0e90; public Source SDK baseentity.h
    virtual void VPhysicsCollision(int index, struct gamevcollisionevent_t* pEvent); /* slot 61 (+0x1e8): base 0x7d7250, CPhysBox 0x8d1330; public Source SDK baseentity.h */ virtual void UpdatePhysicsShadowToCurrentPosition(float deltaTime); /* slot 62 (+0x1f0): 0x7d7510, called for the children by 0x7d71c0; public Source SDK baseentity.h */ virtual void EntSlot63();
    virtual void GetVectors(Vector* pForward, Vector* pRight, Vector* pUp) const; // slot 64 (+0x200): server.dll:0x3a95b0; public Source SDK baseentity.h
    virtual Vector WorldSpaceCenter(); // slot 65 (+0x208)
    virtual void ComputeWorldSpaceSurroundingBox(Vector* pWorldMins, Vector* pWorldMaxs); // slot 66 (+0x210): 0x95180, called for USE_GAME_CODE at 0x8062f5; public Source SDK baseentity.h
    virtual uint32_t UpdateTransmitState(); // slot 67 (+0x218), flags in eax at 0x7d95fc
    virtual int ShouldTransmit(const CCheckTransmitInfo* pInfo); // src: guess - slot 68 between UpdateTransmitState and MarkForTransmit
    virtual void MarkForTransmit(void* pInfo, bool bForce); // slot 69 (+0x228)
    virtual void EntSlot70(); virtual CBaseEntity* GetRootMoveParent(); /* slot 71 (+0x238): UTIL_EntitiesInPVS 0x98bed6; public Source SDK baseentity.h */ virtual void EntSlot72();
    virtual void ChangeTeam(int iTeamNum); // slot 73 (+0x248): CBaseEntity::Activate 0x7d071d, CBaseCombatCharacter 0x7c2a50; public Source SDK baseentity.h
    virtual bool InSameTeam(CBaseEntity* pEntity) const; // slot 74 (+0x250): base server.dll:0x7da370 = Source SDK CBaseEntity::InSameTeam; CDAC_NPC override 0x2bd3a0 compares m_iTeamNum
    virtual void EntSlot75(); virtual void EntSlot76(); virtual void EntSlot77(); virtual void DispatchResponse(const char* conceptName, void* pUnk = nullptr); /* slot 78 (+0x270): public SDK baseentity.h name; guess: second parameter (server.dll:0x7de1d0 passes zero) */ virtual void EntSlot79(); virtual void EntSlot80(); virtual void DescribeTransform(class KeyValues* pKeyValues); /* slot 81 (+0x288): server.dll:0x7d8b70; guess: name */
    virtual void EntSlot82(uint64_t nSpawnKeyValue); /* slot 82 (+0x290): Spawn passes the key 0x5f935f85, base empty */ virtual void EntSlot83(); virtual void EntSlot84(); virtual void EntSlot85(); virtual void AddContext(const char* contextName); /* slot 86 (+0x2b0): 0x7ddcd0; public Source SDK baseentity.h */ virtual void RemoveContext(const char* nameandvalue); /* slot 87 (+0x2b8): server.dll:0x7de150 "InputRemoveContext" tail-jumps to it; Source SDK name */ virtual void EntSlot88(); virtual void DeathNotice(CBaseEntity* pVictim); /* slot 89 (+0x2c8): 0x7d9b29, 0x7d9d80 with the removed entity; public Source SDK baseentity.h */
    virtual void EntSlot90(); virtual void EntSlot91(); virtual void EntSlot92(); virtual bool PassesDamageFilter(const CTakeDamageInfo& info); /* slot 93, see server_filter_multiple.h */ virtual void EntSlot94(); virtual void EntSlot95();
    virtual int OnTakeDamage(const CTakeDamageInfo& info); // slot 96 (+0x300): 0x7d0ad0; public Source SDK baseentity.h
    virtual int TakeHealth(float flHealth, int bitsDamageType); // slot 97 (+0x308): 0x7d08e0, CBasePlayer 0x8dfae0; public Source SDK baseentity.h
    virtual void Event_Killed(const CTakeDamageInfo& info);                              // slot 98 (+0x310): 0x7d1c30; public Source SDK baseentity.cpp
    virtual void Event_KilledOther(CBaseEntity* pVictim, const CTakeDamageInfo& info);   // slot 99 (+0x318): called on the attacker by Event_Killed
    virtual bool IsTriggered(CBaseEntity* pActivator); // slot 100 (+0x320): public Source SDK baseentity.h; the base body 0x951f0 returns true, CMultiSource (0x882a00) and CBaseDMStart (0x969050) override it
    virtual float GetDelay(); /* slot 101 (+0x328): 0xa2310 returns 0, CBaseToggle 0x3c6790 its m_flWait; public Source SDK baseentity.h */ virtual void DecalTrace(class CGameTrace* pTrace, const char* decalName); /* slot 102 (+0x330): 0x3a5370; public Source SDK baseentity.h */ virtual void EntSlot103(); virtual void EntSlot104(); virtual void EntSlot105();
    virtual bool IsNetClient() const; /* slot 106 (+0x350): the base body 0x95290 returns false, the one of the player vtables 0x951f0 returns true; asked at 0x962bb9; public Source SDK baseentity.h */
    virtual IServerVehicle* GetServerVehicle(); // slot 107 (+0x358): 0x7c0e90 (VPhysicsShadowCollision), 0x7c4700; public Source SDK baseentity.h
    virtual bool HasVisibleModel() const; // slot 108, server.dll:0x7d8400 (inferred)
    virtual void EntSlot109(); virtual void EntSlot110();
    virtual CBaseEntity* GetEnemy(); // slot 111 (+0x378): public Source SDK baseentity.h; server.dll:0x839af0 compares its result with the entity asked about
    virtual const char* GetPlayerName(); // slot 112 (+0x380): the CBaseGameStats::Event_Player* log lines print its result with %s (server.dll:0x8606a0, 0x860700 ...); guess: SDK CBasePlayer::GetPlayerName, a virtual of the base entity here
    virtual void EntSlot113();
    virtual void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // slot 114 (+0x390)
    virtual void UseInput(void* pInputData);                                                   // slot 115 (+0x398)
    virtual void EntSlot116(); virtual void StartTouch(CBaseEntity* pOther); /* slot 117 (+0x3a8): public Source SDK baseentity.h */
    virtual void Touch(CBaseEntity* pOther); // slot 118 (+0x3b0)
    virtual void EndTouch(CBaseEntity* pOther); /* slot 119 (+0x3b8) */ virtual void EntSlot120();
    virtual void Blocked(CBaseEntity* pOther); // slot 121 (+0x3c8)
    virtual void EntSlot122(); virtual void Think(); /* slot 123 (+0x3d8): CLogicAuto 0x87dac0, CLogicRelay 0x75c740, CCommentaryAuto 0x810720; public Source SDK baseentity.h */ virtual void EntSlot124();
    virtual void PhysicsSimulate(); // slot 125 (+0x3e8)
    virtual void EntSlot126();
    virtual void PrePhysicsSimulate(); // slot 127 (+0x3f8)
    virtual void EntSlot128(); virtual uint64_t PhysicsSolidMaskForEntity(); /* slot 129 (+0x408): base 0x8b8e00; PhysicsPushEntity 0x8b8350; public Source SDK baseentity.h */
    virtual void EntSlot130(); virtual void EntSlot131(); virtual void EntSlot132();
    virtual void NotifySystemEvent(CBaseEntity* pNotify, notify_system_event_t eventType, const notify_system_event_params_t& params); // slot 133 (+0x428): public Source SDK baseentity.h; server.dll:0x8cf450, 0x90f730
    virtual void Teleport(const Vector* pNewPosition, const QAngle* pNewAngles, const Vector* pNewVelocity); // slot 134 (+0x430): public Source SDK baseentity.h; CC_Ent_Teleport & "create_flashlight" server.dll:0x8262e3 call it
    virtual bool ShouldTeleportPhysics(); /* slot 135 (+0x438): TeleportEntity 0x7da6fd; guess: name */ virtual void FireBullets(const struct FireBulletsInfo_t& info); /* slot 136 (+0x440): 0x3a9700; 0x96c820; public Source SDK baseentity.h */
    // slots 137..140: public Source SDK baseentity.h order. The MakeTracer base 0x3ab9b0 passes the results of slots 140 and 139 to the tracer
    // dispatch 0x791660 as tracer name and attachment. DoImpactEffect has two parameters more than the SDK (base 0x3ab010).
    virtual void DoImpactEffect(const CGameTrace& tr, int nDamageType, const CTakeDamageInfo* pInfo, bool bUnk); // slot 137 (+0x448); guess: last two parameter names
    virtual void MakeTracer(const Vector& vecTracerSrc, const CGameTrace& tr, int iTracerType); // slot 138 (+0x450)
    virtual int GetTracerAttachment();         // slot 139 (+0x458): 0x3aba90
    virtual const char* GetTracerType();       // slot 140 (+0x460)
    virtual void EntSlot141(); virtual bool TraceAttack(const CTakeDamageInfo& info, const Vector& vecDir, class CGameTrace* ptr); /* slot 142 (+0x470): 0x3aafe0, true (0x3aaffb) after AddMultiDamage (0x96b170), otherwise false (0x3ab002); public Source SDK baseentity.h */ virtual void EntSlot143(); virtual void EntSlot144(); virtual void EntSlot145();
    virtual bool IsAlive(); // slot 146 (+0x490)
    virtual bool IsPlayer(); // slot 147 (+0x498)
    virtual void EntSlot148(); virtual bool EntSlot149(); // slot 149 (+0x4a8): tested by the look trigger (0x97558b); guess: true for the avatar prop of a player with a head-mounted display
    virtual bool IsWorld(); // slot 150 (+0x4b0): 0x951f0 returns true in CWorld, 0x95290 returns false in every other entity; public Source SDK baseentity.h
    virtual bool ShouldDisplayInActorNames(); /* slot 151 (+0x4b8): tested by the console command ent_actornames (0x3ef5b9); guess: name */ virtual void EntSlot152(); virtual void EntSlot153(); virtual void EntSlot154(); virtual void EntSlot155();
    virtual CBasePlayer* MyCombatCharacterPointer(); // slot 156 (+0x4e0)
    virtual void EntSlot157(); virtual void EntSlot158(); virtual void EntSlot159(); virtual void EntSlot160(); virtual void* MyNextBotPointer(); /* slot 161 (+0x508): public Source SDK baseentity.h */ virtual void EntSlot162(); virtual void EntSlot163();
    virtual int GetMaxHealth() const; // slot 164 (+0x520): base server.dll:0x7e0670 `return m_iMaxHealth` (+0x204)
    virtual void SetHealth(int nHealth); // slot 165 (+0x528)
    virtual void EntSlot166(); virtual void EntSlot167(); virtual void EntSlot168(); virtual int GetDamageType() const; /* slot 169 (+0x548): 0x8b8350 (Physics_TraceEntity); public Source SDK baseentity.h */ virtual void EntSlot170(); virtual void EntSlot171();
    virtual Vector EyePosition(); // slot 172 (+0x560)
    virtual const QAngle& EyeAngles(); // slot 173 (+0x568)
    virtual const QAngle& LocalEyeAngles(); // slot 174 (+0x570): 0x7eb160 returns pl.v_angle; public Source SDK
    virtual Vector EarPosition(); // slot 175 (+0x578): public Source SDK name; CRecipientFilter::Filter server.dll:0x767c4c compares its distance with the audible radius, base 0xa2230 returns the eye position
    virtual float GetFrictionMultiplier(); // slot 176 (+0x580) server.dll:0xa2220 returns m_flFriction // guess: name
    virtual Vector BodyTarget(const Vector& posSrc, bool bNoisy); // slot 177 (+0x588)
    virtual void EntSlot178();
    virtual const Vector& GetViewOffset(); // slot 179 (+0x598)
    virtual Vector GetSmoothedVelocity(); // slot 180 (+0x5a0)
    virtual void GetVelocity(Vector* vVelocity, Vector* vAngVelocity = nullptr); // slot 181 (+0x5a8): 0x3aca60, CBaseAnimating 0x6f8cf0; public Source SDK baseentity.h (AngularImpulse is a Vector)
    virtual bool IsMoving(); // slot 182 (+0x5b0): public Source SDK baseentity.h
    virtual void EntSlot183(); virtual void EntSlot184();
    virtual float GetAttackDamageScale(CBaseEntity* pVictim);     // slot 185 (+0x5c8): 0x7d1630 multiplies the m_DamageModifiers that are not "done to me"; public Source SDK baseentity.h
    virtual float GetReceivedDamageScale(CBaseEntity* pAttacker); // slot 186 (+0x5d0): 0x7d1670, the others
    virtual void EntSlot187();
    virtual bool FVisible(CBaseEntity* pEntity, uint64_t traceMask, CBaseEntity** ppBlocker); // slot 188 (+0x5e0): 0x7d79c0, CBaseCombatCharacter 0x7b98f0; public Source SDK baseentity.h
    virtual void EntSlot189(); virtual void EntSlot190(); virtual void EntSlot191(); virtual void EntSlot192(); virtual void EntSlot193(); virtual Vector GetSoundEmissionOrigin(); /* slot 194 (+0x610): 0xa2400 returns WorldSpaceCenter(); public Source SDK baseentity.h */ virtual void ScriptEmitSound(const char* pszSoundName); /* slot 195 (+0x618): 0x952b90; guess: name */
    virtual void SetEffects(int nEffects); // slot 196 (+0x620)
    virtual void EntSlot197();
    virtual CBasePlayer* HasPhysicsAttacker(float dt); // slot 198 (+0x630): base server.dll:0x95270 returns null (Source SDK name/signature); CBreakableProp override 0x70f480
    virtual void EntSlot199(); virtual void EntSlot200(); virtual void EntSlot201(); virtual void EntSlot202(); virtual void EntSlot203(); virtual void EntSlot204();
    virtual void EntSlot205(); virtual void EntSlot206(); virtual void EntSlot207(); virtual void EntSlot208(); virtual void EntSlot209();
    // RTTI vtable server.dll:0xefe470 has 210 slots (0..209); slots 210+ belong to subclasses (CBaseModelEntity 210..214,
    // CPlayerResource ResourceThink 210 / UpdatePlayerData 211, CDAC_NPC/CDAC_Ability own slots from 210).

    void CalcAbsoluteVelocity();                                                        // server.dll:0x7dcf30
    void SetThink(void (*pfnThink)(), float flNextThink, const char* pszContext, void* pCtx); // server.dll:0x3a5850
    static CBaseEntity* Create(const char* szName, const Vector& vecOrigin, const QAngle& vecAngles, CBaseEntity* pOwner = nullptr); // server.dll:0x7d8470; public Source SDK baseentity.h
    void SetGroundEntity(CBaseEntity* ground); // server.dll:0x8bb600; public Source SDK baseentity.h
    // server.dll:0x3ad300; public Source SDK baseentity.h. The flags are of this engine: 1 no animation step, 4 no animation events;
    // false when the time is the same as before
    bool SetAnimTime(float flAnimTime, int nFlags);
    void SetNextThink(float flThinkTime, const char* pszContext);                       // server.dll:0x3a5ac0
    // Think bookkeeping: public Source SDK baseentity_shared.cpp / physics_main_shared.cpp, with the context as a string token
    typedef void (CBaseEntity::*BASEPTR)();
    void SetThink(BASEPTR func, float flNextThinkTime, CUtlStringToken nContext, HSCRIPT hFn); // server.dll:0x3a5850
    void SetNextThink(float flThinkTime, CUtlStringToken nContext); // server.dll:0x3a5ac0
    void DispatchUpdateTransmitState();
    void AddEFlags(int nEFlagMask);    // public Source SDK baseentity_shared.h
    void RemoveEFlags(int nEFlagMask); // public Source SDK
    bool IsEFlagSet(int nEFlagMask) const { return (m_iEFlags & nEFlagMask) != 0; } // public Source SDK
    void OnThinkChanged();                                          // server.dll:0x3a5ca0 guess: name
    void RunScriptThink(int nContextIndex);                         // server.dll:0x3a5da0 guess: name
    void ScriptThink(); // server.dll:0x95180 (empty body shared by the linker) guess: name
    int GetIndexForThinkContext(CUtlStringToken nContext) const;
    int RegisterThinkContext(CUtlStringToken nContext);             // server.dll:0x3a56c0
    int GetFirstThinkTick() const;
    bool WillThink() const;
    void CheckHasThinkFunction();
    int GetNextThinkTick(int nContextIndex) const;
    void SetNextThink(int nContextIndex, float flThinkTime);
    void SetLastThink(int nContextIndex, float flThinkTime);
    void PhysicsDispatchThink(int nContextIndex, BASEPTR thinkFunc);
    bool PhysicsRunSpecificThink(int nContextIndex, BASEPTR thinkFunc); // server.dll:0x8bb1e0
    // src: Source SDK 2013 game/server/baseentity.cpp CBaseEntity::CheckHasGamePhysicsSimulation (server.dll:0x3a6030:
    //      move type / m_flMoveDoneTime - m_flLocalTime test, then the EFL bit 23 update) and SetMoveDoneTime, which
    //      this build expands at its call sites (server.dll:0x7f9766 CFuncRotating::InputStopAtStartPos, 0x7f94ea SetTargetSpeed)
    void CheckHasGamePhysicsSimulation();
    float GetLocalTime() const { return m_flLocalTime; }
    // src: guess - SDK-style effects mask query used by HasVisibleModel.
    bool IsEffectActive(uint32_t effects) const { return (m_fEffects & effects) != 0; }

    // src: Source SDK 2013 game/server/baseentity.h accessors; in this build the local angles live in the scene node
    //      (server.dll:0x7f9363 reads node+0xf8, 0x7f9418 passes the node to 0x7598b0)
    const QAngle& GetLocalAngles() const { return m_pGameSceneNode->m_angRotation; }
    const QAngle& GetLocalAngularVelocity() const { return m_vecAngVelocity; }
    void SetLocalAngles(const QAngle& angles) { m_pGameSceneNode->SetLocalAngles(angles); }
    void SetMoveDoneTime(float flDelay) {
        if (flDelay >= 0)
            m_flMoveDoneTime = GetLocalTime() + flDelay;
        else
            m_flMoveDoneTime = -1;
        CheckHasGamePhysicsSimulation();
    }
    // entity I/O input handlers named by the data-description table (server.dll 0x7d22c0) - moved here from the w218 stand-in
    uint64_t ScriptGetOwnerEntity(); // server.dll:0x7dd860 (150 B): HSCRIPT of m_hOwnerEntity's entity; guess: name by the Script* accessor convention
    // VScript scene-hierarchy accessors (public SDK CBaseEntity names; each returns the script instance of the linked entity)
    float ScriptSoundDuration(const char* pszSoundName, const char* pszActorModel); // server.dll:0x952e10; str "ScriptSoundDuration"
    uint64_t ScriptGetMoveParent();     // server.dll:0x7dd700 (74 B)
    uint64_t ScriptGetRootMoveParent(); // server.dll:0x7dd750 (110 B)
    uint64_t ScriptFirstMoveChild();    // server.dll:0x7dd7c0 (74 B)
    uint64_t ScriptNextMovePeer();      // server.dll:0x7dd810 (74 B)
    // VScript bounds accessors (str "ScriptGetBoundingMins" / "ScriptGetBoundingMaxs" in the script description built by
    // server.dll:0x427f2e, exposed as "GetBoundingMins" / "GetBoundingMaxs")
    const Vector& ScriptGetBoundingMins(); // server.dll:0x7d04d0 (73 B)
    const Vector& ScriptGetBoundingMaxs(); // server.dll:0x7d0520 (73 B)
    void InputKillHierarchy(inputdata_t& inputdata);                     // server.dll:0x7d9cb0 (str "InputKillHierarchy" / "KillHierarchy"; Source SDK baseentity.cpp)
    void InputKill(inputdata_t& inputdata);                              // server.dll:0x7d9ab0 (str "InputKill" / "Kill"; Source SDK baseentity.cpp)
    void ScriptInputKill();                                              // server.dll:0x7d9a90 (script description 0x427f2e; forwards to InputKill with a local argument)
    void InputDispatchResponse(inputdata_t& inputdata);                  // server.dll:0x7de1d0 (str "InputDispatchResponse" / "DispatchResponse", input table built by 0x7d231b)
    void InputAddContext(inputdata_t& inputdata);                        // server.dll:0x7dd540 (data description name)
    void InputRemoveContext(inputdata_t& inputdata);                     // server.dll:0x7de150 (str "InputRemoveContext" / "RemoveContext")
    void InputSetParentAttachment(inputdata_t& inputdata);               // server.dll:0x7da210 (str "SetParentAttachment")
    void InputSetParentAttachmentMaintainOffset(inputdata_t& inputdata); // server.dll:0x7da280 (str "SetParentAttachmentMaintainOffset")
    void InputSetDamageFilter(inputdata_t& inputdata);                   // server.dll:0x7d9950 (data description name)
    void UpdateWaterTouch(int32_t nAction, uint64_t nContents);          // server.dll:0x7d97d0; guess: name (updates m_nWaterTouch/m_nSlimeTouch and syncs m_nWaterLevel/m_nWaterType for MOVETYPE_VPHYSICS)
    void SetParentAttachment(const char* szInputName, const char* szAttachment, bool bMaintainOffset); // server.dll:0x7d9fb0 (Source SDK name and signature)
    void SetAbsVelocity(const Vector& vecVel);                                          // server.dll:0x3acbb0
    void SetLocalVelocity(const Vector& vecVelocity);                                   // server.dll:0x3aceb0
    bool InvokeScriptFunction(int32_t eScopeMode, const char* pszFunc, void* pUnused, void* hScope); // server.dll:0xb17fa0, as in engine_entityio_p23.h
    void BaseSpawn();                                                                   // server.dll:0x7d06f0 is Activate (slot 9); older name of the sources that call it without the parameter
    void BaseUpdateTransmitState();                                                     // server.dll:0x3a40a0
    void SendOnKilledGameEvent(const CTakeDamageInfo& info); // server.dll:0x7d1d90 (event "entity_killed"); public Source SDK baseentity.cpp
    int32_t* QueryEntIndex(int32_t* pOutIndex);                                         // server.dll:0xb18d20
    SndOpEventGuid_t EmitSound(const char* pszSoundName, float flSoundTime = 0.0f, float* pDuration = nullptr); // server.dll:0x952e70 (LTCG dead-arg strips flSoundTime/pDuration)
    void BaseModifyOrAppendCriteria(void* pSet);                                        // server.dll:0x3ad490

    Vector GetEyePositionCopy();                                                        // server.dll:0x0a2230 (27 B)
    Vector GetBaseVelocityCopy();                                                       // server.dll:0x0a21f0 (30 B)
    void* GetTransmitComponentData(void* pOut, void* pArg);                             // server.dll:0x0a2770 (33 B)
    const QAngle& GetAbsAnglesRef();                                                    // server.dll:0x0a2260 (34 B)
    void PhysicsPushEntity(const Vector& push, CGameTrace* pTrace);                     // server.dll:0x8b8350; public Source SDK physics_main.cpp
    void PhysicsImpact(CBaseEntity* other, const CGameTrace& trace);                    // server.dll:0x8b8b70; public Source SDK baseentity.h
    void NotifyNetworkStateChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain);    // server.dll:0x0a3ba0 (36 B)
    bool HasNonZeroVelocity();                                                          // server.dll:0x3a96d0 (43 B)
    void PreSaveHierarchy();                                                            // server.dll:0x3ad1f0 (70 B)
    void DispatchTouch(CBaseEntity* pOther);                                            // server.dll:0x3a41c0 (78 B)
    void DispatchBlocked(CBaseEntity* pOther);                                          // server.dll:0x7d6050 (78 B)
    void* GetPhysicsObject();                                                           // server.dll:0x70f930 (80 B)
    void FireOnBreakScript(void* pUnused1, void* pUnused2, CBaseEntity* pBreaker);      // server.dll:0x437f30 (90 B)
    void DispatchUseInput(void* pInputData);                                            // server.dll:0x7d60e0 (93 B)
    int TakeDamage(const CTakeDamageInfo& info);                                         // inline, body in server_entity_take_damage.h
    int TakeDamageOld(const CTakeDamageInfo& info);                                      // server.dll:0x7d1370; str "CBaseEntity::TakeDamageOld:  with ..."
    int TakeDamageNew(const CTakeDamageInfo& info);                                      // server.dll:0x7d1200; guess: name (used with "use_new_damage_system")
    int Script_TakeDamage(HSCRIPT hInfo);                                                // server.dll:0x7d1120; str "Script_TakeDamage"
    uint32_t GetHierarchyTransmitFlagsImpl();                                           // server.dll:0x380a80 (106 B)
    Vector WorldSpaceCenterImpl();                                                      // server.dll:0x0a26f0 (117 B)
    void PhysicsSimulateProfiled();                                                     // server.dll:0x8baa00 (148 B)
    bool ShouldCollideWith(CBaseEntity* pOther);                                        // server.dll:0x0a2350 (168 B)

    CBodyComponentServer* m_CBodyComponent; // +0x38
    CNetworkTransmitComponent m_NetworkTransmitComponent; // +0x40 (320 B)
    CUtlVector<thinkfunc_t> m_aThinkFunctions; // +0x180
    int32_t m_iCurrentThinkContext; // +0x198
    int32_t m_nLastThinkTick; // +0x19c
    CGameSceneNode* m_pGameSceneNode; // +0x1a0
    int64_t m_isSteadyState; // +0x1a8
    float m_flLastNetworkChangeTime; // +0x1b0
    BASEPTR m_pfnThink; // +0x1b8 (server.dll:0x3a58b4); public Source SDK baseentity.h
    CUtlVectorRaw m_ResponseContexts; // +0x1c0
    CUtlSymbolLarge m_iszResponseContext; // +0x1d8
    void (*m_pfnTouch)(CBaseEntity*, CBaseEntity*); // +0x1e0
    typedef void (CBaseEntity::*USEPTR)(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // public Source SDK baseentity.h
    USEPTR m_pfnUse; // +0x1e8 (data description server.dll:0x7d22c0)
    void (*m_pfnBlocked)(CBaseEntity*, CBaseEntity*); // +0x1f0
    void (CBaseEntity::*m_pfnMoveDone)(); // +0x1f8 (data description server.dll:0x7d22c0 names +0x1f8 "m_pfnMoveDone"); SDK SetMoveDone target
    int32_t m_iHealth; // +0x200
    CNetworkVar(int32_t, m_iMaxHealth); // +0x204 (public Source SDK baseentity.h)
    uint8_t m_lifeState; // +0x208
    uint8_t m_takedamage; // +0x209
    bool m_bIsNPC; // +0x20a
    bool m_bIsDACNPC; // +0x20b
    uint8_t m_MoveCollide; // +0x20c
    uint8_t m_MoveType; // +0x20d
    uint8_t m_nWaterTouch; // +0x20e
    uint8_t m_nSlimeTouch; // +0x20f
    bool m_bRestoreInHierarchy; // +0x210
    CUtlSymbolLarge m_target; // +0x218
    float m_flMoveDoneTime; // +0x220
    CBaseHandle m_hDamageFilter; // +0x224
    CUtlSymbolLarge m_iszDamageFilterName; // +0x228
    float m_flAnimTime; // +0x230
    float m_flSimulationTime; // +0x234
    float m_flCreateTime; // +0x238
    CNetworkVar(bool, m_bClientSideRagdoll); // +0x23c: reported by CBaseEntity::Spawn (0x7d94a0)
    uint8_t m_ubInterpolationFrame; // +0x23d
    uint8_t m_PreStasisMoveType; // +0x23e
    uint8_t m_iTeamNum; // +0x23f
    CUtlSymbolLarge m_iGlobalname; // +0x240
    int32_t m_iSentToClients; // +0x248
    float m_flSpeed; // +0x24c
    int32_t m_iHammerID; // +0x250
    uint32_t m_spawnflags; // +0x254
    int32_t m_nNextThinkTick; // +0x258
    int32_t m_nSimulationTick; // +0x25c
    CEntityOutput m_OnKilled; // +0x260
    uint32_t m_fFlags; // +0x288
    Vector m_vecAbsVelocity; // +0x28c
    uint8_t m_vecVelocity[104]; // +0x298
    Vector m_vecBaseVelocity; // +0x300
    int32_t m_nPushEnumCount; // +0x30c
    void* m_pCollision; // +0x310
    CBaseHandle m_hEffectEntity; // +0x318
    CBaseHandle m_hOwnerEntity; // +0x31c
    uint32_t m_fEffects; // +0x320
    CBaseHandle m_hGroundEntity; // +0x324
    float m_flFriction; // +0x328
    float m_flElasticity; // +0x32c
    uint8_t m_Gender; // +0x330
    CNetworkVar(uint8_t, m_nWaterLevel); // +0x331
    bool m_bSimulatedEveryTick; // +0x332
    bool m_bAnimatedEveryTick; // +0x333
    uint8_t m_nMinCPULevel; // +0x334
    uint8_t m_nMaxCPULevel; // +0x335
    uint8_t m_nMinGPULevel; // +0x336
    uint8_t m_nMaxGPULevel; // +0x337
    uint8_t m_iTextureFrameIndex; // +0x338
    bool m_bSessionPersister; // +0x339
    bool m_bDisableLowViolence; // +0x33a
    uint8_t m_nWaterType; // +0x33b
    int32_t m_iEFlags; // +0x33c
    uint8_t m_DamageModifiers[48]; // +0x340
    CEntityOutput m_OnUser1; // +0x370
    CEntityOutput m_OnUser2; // +0x398
    CEntityOutput m_OnUser3; // +0x3c0
    CEntityOutput m_OnUser4; // +0x3e8
    int32_t m_iInitialTeamNum; // +0x410
    float m_flNavIgnoreUntilTime; // +0x414
    QAngle m_vecAngVelocity; // +0x418
    float m_flGroundChangeTime; // +0x424
    float m_flGravity; // +0x428
    bool m_bNetworkQuantizeOriginAndAngles; // +0x42c
    bool m_bLagCompensate; // +0x42d
    float m_flOverriddenFriction; // +0x430
    uint32_t m_pBlocker; // +0x434
    float m_flLocalTime; // +0x438
    float m_flVPhysicsUpdateLocalTime; // +0x43c
};
static_assert(offsetof(CBaseEntity, m_pGameSceneNode) == 0x1a0, "CBaseEntity::m_pGameSceneNode");
static_assert(offsetof(CBaseEntity, m_iHealth) == 0x200, "CBaseEntity::m_iHealth");
static_assert(offsetof(CBaseEntity, m_takedamage) == 0x209, "CBaseEntity::m_takedamage");
static_assert(offsetof(CBaseEntity, m_MoveType) == 0x20d, "CBaseEntity::m_MoveType");
static_assert(offsetof(CBaseEntity, m_vecAbsVelocity) == 0x28c, "CBaseEntity::m_vecAbsVelocity");
static_assert(offsetof(CBaseEntity, m_iEFlags) == 0x33c, "CBaseEntity::m_iEFlags");
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

struct datamap_t;
class CPointEntity : public CBaseEntity {
public:
    int ShouldTransmit(const CCheckTransmitInfo* pInfo) override; // slot 68 (+0x220): server.dll:0x3ae000
    static datamap_t m_DataMap; // src: server.dll:0x1156be0 (the map the recorded data description of CPointEntity fills; named by its entity class info)
};
static_assert(sizeof(CPointEntity) == 0x440, "CPointEntity size");

class CServerOnlyEntity : public CBaseEntity {
public:
    static datamap_t m_DataMap; // src: server.dll:0x118d318 (the map the recorded data description of CServerOnlyEntity fills; named by its entity class info)
};
static_assert(sizeof(CServerOnlyEntity) == 0x440, "CServerOnlyEntity size");

class CLogicalEntity : public CServerOnlyEntity {};
static_assert(sizeof(CLogicalEntity) == 0x440, "CLogicalEntity size");

// ---- CAmbientGeneric (schema server.dll.json: sizeof 0x4d8, 11 fields) ----
class CAmbientGeneric : public CPointEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x7b55b0 (2287 B); public Source SDK sound.cpp
    void RampThink();                                        // server.dll:0x7b45e0; data description name
    void InitModulationParms();                              // server.dll:0x7b4b20; public Source SDK sound.cpp

    // CPointEntity has 210 slots
    virtual void AmbientSlot210();
    virtual void RestartSound(); // slot 211 (+0x698): server.dll:0x7b4e10 guess: name (Source SDK UTIL_RestartAmbientSounds calls SendSound(SND_CHANGE_VOL) here)

    float m_radius;                 // +0x440
    float m_flMaxRadius;            // +0x444
    int32_t m_iSoundLevel;          // +0x448
    uint8_t m_dpv[100];             // +0x44c
    uint8_t m_fActive;              // +0x4b0
    bool m_fLooping;                // +0x4b1
    CUtlSymbolLarge m_iszSound;     // +0x4b8
    uint64_t m_sSourceEntName;      // +0x4c0
    CBaseHandle m_hSoundSource;     // +0x4c8
    int32_t m_nSoundSourceEntIndex; // +0x4cc
    int64_t m_nGUID;                // +0x4d0
};
static_assert(offsetof(CAmbientGeneric, m_fActive) == 0x4b0, "CAmbientGeneric::m_fActive");
static_assert(offsetof(CAmbientGeneric, m_iszSound) == 0x4b8, "CAmbientGeneric::m_iszSound");
static_assert(sizeof(CAmbientGeneric) == 0x4d8, "CAmbientGeneric size");

// ---- CInfoDynamicShadowHint (schema server.dll.json: sizeof 0x458, 5 fields) ----
class CInfoDynamicShadowHint : public CPointEntity {
public:
    void BaseSpawn();
    void Spawn(); // server.dll:0xaa700 / client.dll:0x251570

    uint32_t m_bDisabled; // +0x440
    float m_flRange; // +0x444
    int32_t m_nImportance; // +0x448
    int32_t m_nLightChoice; // +0x44c
    uint64_t m_hLight; // +0x450
};
static_assert(sizeof(CInfoDynamicShadowHint) == 0x458, "CInfoDynamicShadowHint size");
extern CUtlVector<CInfoDynamicShadowHint*> g_vecDynamicShadowHints;

// ---- CInfoSpawnGroupLoadUnload (schema server.dll.json: sizeof 0x540, 11 fields) ----
class CInfoSpawnGroupLoadUnload : public CLogicalEntity {
public:
    CInfoSpawnGroupLoadUnload();                        // server.dll:0xa6b950 (220 B)
    void SpawnGroupLoadingThink();                      // server.dll:0xa6c070 (346 B); name: data description 0xa6b110
    void PostSpawn(CEntityKeyValues* pKV);              // server.dll:0xa6bb90 (298 B)
    void Spawn();                                       // server.dll:0xa6bcc0 (132 B)
    void InputSetSpawnGroupName(inputdata_t& inputdata); // server.dll:0xa6bd50 (112 B)
    void InputActivateSpawnGroup();                     // server.dll:0xa6bfa0 (195 B)

    CEntityOutput m_OnSpawnGroupLoadStarted;    // +0x440
    CEntityOutput m_OnSpawnGroupLoadFinished;   // +0x468
    CEntityOutput m_OnSpawnGroupUnloadStarted;  // +0x490
    CEntityOutput m_OnSpawnGroupUnloadFinished; // +0x4b8
    CUtlSymbolLarge m_iszSpawnGroupName;          // +0x4e0
    CUtlSymbolLarge m_iszSpawnGroupFilterName;    // +0x4e8
    CUtlSymbolLarge m_iszLandmarkName;            // +0x4f0
    CUtlString m_sFixedSpawnGroupName;            // +0x4f8
    float m_flTimeoutInterval;                    // +0x500
    bool m_bStreamingStarted;                     // +0x504
    bool m_bUnloadingStarted;                     // +0x505
    uint8_t m_nUnknown506[14];                    // +0x506..+0x514 // RULE-EXCEPTION: filler-member, meaning unknown
    uint32_t m_hSpawnGroup;                       // +0x514 guess: name; written at server.dll:0xa6b9f7, read at 0xa6c0d0 and 0xa6c0e9
    uint8_t m_nUnknown518[40];                    // +0x518..+0x540 // RULE-EXCEPTION: filler-member, meaning unknown
};
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_iszSpawnGroupName) == 0x4e0, "CInfoSpawnGroupLoadUnload::m_iszSpawnGroupName");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_sFixedSpawnGroupName) == 0x4f8, "CInfoSpawnGroupLoadUnload::m_sFixedSpawnGroupName");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_flTimeoutInterval) == 0x500, "CInfoSpawnGroupLoadUnload::m_flTimeoutInterval");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_hSpawnGroup) == 0x514, "CInfoSpawnGroupLoadUnload::m_hSpawnGroup");
static_assert(sizeof(CInfoSpawnGroupLoadUnload) == 0x540, "CInfoSpawnGroupLoadUnload size");

// ---- CTriggerCamera (schema server.dll.json: sizeof 0x4d0, 22 fields) ----
class CTriggerCamera : public CBaseEntity {
public:
    CBaseHandle m_hPlayer;            // +0x440
    CBaseHandle m_hTarget;            // +0x444
    void* m_pPath;                    // +0x448
    uint64_t m_sPath;                 // +0x450
    float m_flWait;                   // +0x458
    float m_flReturnTime;             // +0x45c
    float m_flStopTime;               // +0x460
    uint32_t m_moveDistance;          // +0x464
    uint32_t m_targetSpeed;           // +0x468
    int32_t m_initialSpeed;           // +0x46c
    uint32_t m_acceleration;          // +0x470
    uint32_t m_deceleration;          // +0x474
    uint32_t m_state;                 // +0x478
    Vector m_vecMoveDir;              // +0x47c
    uint32_t m_fov;                   // +0x488
    uint32_t m_fovSpeed;              // +0x48c
    CUtlSymbolLarge m_iszTargetAttachment; // +0x490
    int32_t m_iAttachmentIndex;       // +0x498
    uint32_t m_bSnapToGoal;           // +0x49c
    int32_t m_nPlayerButtons;         // +0x4a0
    int32_t m_nOldTakeDamage;         // +0x4a4
    CEntityOutput m_OnEndFollow;    // +0x4a8
};
static_assert(sizeof(CTriggerCamera) == 0x4d0, "CTriggerCamera size");

class KeyValues;
struct KeyValues3;           // tier1/kv3.h
class CDAC_NPC;
class CDAC_Item;
class DACAbilityID_t;          // dac_shareddefs.h (RTTI .?AVDACAbilityID_t@@): 4-byte id class returned by value (slot 211, server.dll:0xb4e20)
struct DACProjectileHitInfo_t;  // guess: 0x20-byte record CDAC_ProjectileManager passes to slot 255 (map 2.3)
class CDAC_Modifier;
class IDACIntrinsicModifier;
struct DAC_AbilityData_t;       // RTTI .?AUDAC_AbilityData_t@@ (server_abilities.h)

// ---- Intrusive doubly-linked modifier reference node (CDAC_Ability::m_IntrinsicBuff @ +0x518) ----
struct CDAC_IntrinsicBuffRef;
struct CDAC_IntrinsicBuffList {
    void* m_pOwner;                  // +0x00
    CDAC_IntrinsicBuffRef* m_pHead;  // +0x08
};

struct CDAC_IntrinsicBuffRef {
    ~CDAC_IntrinsicBuffRef() { Unlink(); } // expanded in ~CDAC_Ability (server.dll:0xb5239..0xb528e)
    CDAC_Modifier* Get() const { return reinterpret_cast<CDAC_Modifier*>(m_pList); }
    void Unlink();
    void Link(CDAC_IntrinsicBuffList* pList);
    void Set(CDAC_Modifier* pModifier);
    CDAC_IntrinsicBuffRef* m_pNext;  // +0x00
    CDAC_IntrinsicBuffRef* m_pPrev;  // +0x08
    CDAC_IntrinsicBuffList* m_pList; // +0x10
};
static_assert(sizeof(CDAC_IntrinsicBuffRef) == 0x18, "CDAC_IntrinsicBuffRef size");

// src: guess - server.dll:0x0ccd6b..0x0ccde3 moves the ability reference between modifier lists.
inline void CDAC_IntrinsicBuffRef::Unlink()
{
    if (m_pList) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext)
                m_pNext->m_pPrev = m_pPrev;
        } else if (m_pList->m_pHead == this) {
            CDAC_IntrinsicBuffRef* pNext = m_pNext;
            m_pList->m_pHead = pNext;
            if (pNext)
                pNext->m_pPrev = nullptr;
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pList = nullptr;
    }
}

// ---- CDAC_Ability (schema server.dll.json: sizeof 0x538, 26 fields) ----
class CDAC_Ability : public CBaseEntity {
public:
    CDAC_Ability(); // server.dll:0xc9360: called by the schema class operations of 135 ability and item classes
    virtual ~CDAC_Ability() {} // deleting destructor server.dll:0xb5220; expanded in 27 more functions, e.g. 0x17ebd0, 0x17ef20, 0x183860
    void Precache(class CEntityPrecacheContext* pContext); // slot 5: server.dll:0x0c9440
    void InterruptChannel(); // server.dll:0x0ca3b0; guess: name
    // own vtable slots 210..270 (RTTI vtable server.dll:0xd1ffa0, 271 slots; work/notes/dac-vtable-and-type-map.md 1.3)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xc9570 (h1: 208 ability slot-7 overrides call it first)
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 96: server.dll:0xc9e60
    virtual void SetLevel(int nLevel);                 // slot 210 (+0x690): 0xcc850 `m_iLevel = nLevel`
    virtual DACAbilityID_t GetAbilityID();             // slot 211 (+0x698): 0xb4e20 definition id by value (recorded name)
    virtual bool IsAbilityReady();                     // slot 212 (+0x6a0)
    virtual bool IsCastOnEnemy();                      // slot 213 (+0x6a8): guess: base true, only CDAC_Ability_Wisp_Tether (ally-target) returns false
    virtual bool IsItem();                             // slot 214 (+0x6b0): guess: name; false in all 209 ability classes (server.dll:0x95290), true in all 115 item classes (0x951f0)
    virtual int GetAbilityCastRange(const Vector& vecLocation, CBaseEntity* pTarget); // slot 215 (+0x6b8): 0xc9ed0 (recorded name); arguments: 0x3146d7, 0xc9570 pass vec3_origin and null; guess: their names
    virtual float GetAbilityDuration();                // slot 216 (+0x6c0): 0xcd840 (recorded name)
    virtual int GetAbilityTargetType();                // slot 217 (+0x6c8): guess: constant -1 (base) / 0 / 1 / 2 per ability class, 135 overrides
    virtual void* FindBestTarget();                    // slot 218 (+0x6d0): base returns null, 69 overrides
    virtual bool CanCastOnTarget(CDAC_NPC* pTarget);   // slot 219 (+0x6d8): guess: 0xcb710 `pTarget && pTarget->IsAlive()`, 63 overrides
    virtual Vector GetCastTargetPosition();            // slot 220 (+0x6e0): guess: 0xb4e60 returns g_vecInvalidPosition by value, 17 overrides
    virtual bool HasValidCastPosition();               // slot 221 (+0x6e8): 0xcc3a0 compares m_vCastPosition with g_vecInvalidPosition (name from the recorded Illuminate override 0xf0790)
    virtual bool Unk_222();                            // slot 222 (+0x6f0): returns false; no override, no caller
    virtual bool Unk_223();                            // slot 223 (+0x6f8): returns false; no override, no caller
    virtual bool IsCastBlocked();                      // slot 224 (+0x700): guess: base false, no override; callers skip the cast when it returns true
    virtual void StartCooldown(float flCooldown);      // slot 225 (+0x708): 0xcc4e0 float argument, calls GetEffectiveCooldown / IsItem (Dota name)
    virtual void ModifyCooldown(float flDelta);        // slot 226 (+0x710): guess: 0xcc830 `m_fCooldown = max(m_fCooldown + flDelta, 0)`
    virtual float GetAbilityCooldown(int nLevel);      // slot 227 (+0x718): 0xcd8d0 (recorded name)
    virtual float GetCooldownMultiplier(int nLevel);    // slot 228 (+0x720): guess: 0xcd950 owner lookup, cooldown modifier property; multiplied with slot 227 by slot 229
    virtual float GetEffectiveCooldown(int nLevel);    // slot 229 (+0x728): 0xcc9e0 (recorded name)
    virtual bool IsAbilityActivatable();               // slot 230 (+0x730): 0xcdd10
    virtual void OnCombatThink();                      // slot 231 (+0x738): 0xce020, calls slot 232
    virtual bool CanCombatThink();                     // slot 232 (+0x740): guess: base true, gate tested by OnCombatThink; 17 overrides
    virtual float GetAbilityCastPoint();               // slot 233 (+0x748): 0xc9f50 m_flOverrideCastPoint first (recorded name)
    virtual float GetEffectiveCastPoint();             // slot 234 (+0x750): 0xca1e0 GetAbilityCastPoint() scaled by the lowest MODIFIER_PROPERTY_CASTTIME_PERCENTAGE value of the owner; guess: name
    virtual int GetAbilityNameToken();                 // slot 235 (+0x758): guess: 0xca370 looks the definition class name up in the string table 0x12542a8, -1 when absent
    virtual bool CheckCastCondition();                 // slot 236 (+0x760): base true, 55 overrides
    virtual bool Unk_237();                            // slot 237 (+0x768): returns true; no override, no caller
    virtual const char* GetIntrinsicModifierName();    // slot 238 (+0x770): base null, 196 overrides return "modifier_*" (Dota name)
    CDAC_IntrinsicBuffRef& IntrinsicBuffRef();
    void PopulateHiddenIntrinsicModifierKV(KeyValues* pKV); // src: guess - server.dll:0x0cce40, extra KV setup for slot 241
    virtual IDACIntrinsicModifier* RefreshIntrinsicModifier(); // slot 239 (+0x778): 0xccc10 str "RefreshIntrinsicModifier"
    virtual IDACIntrinsicModifier* GetIntrinsicModifier(); // slot 240 (+0x780): 0xb4e80 returns +0x528
    virtual bool IsIntrinsicModifierHidden();          // slot 241 (+0x788): guess: base false, true in the 108 classes that name a "*_3star"-style intrinsic modifier
    virtual void PopulateIntrinsicModifierKV(KeyValues* pKV); // slot 242 (+0x790): base empty; overrides set "iLevel" etc. (name from recorded CDAC_Item sources)
    virtual void OnAbilityPhaseStart();                // slot 243 (+0x798): guess: base empty; 19 overrides play the cast sound / release cast particles
    virtual void OnChannelFinish(float flChannelTime); // slot 244 (+0x7a0): base empty (name from the recorded Powershot override 0x122e70)
    virtual void OnSpellStart();                       // slot 245 (+0x7a8): name from str "CDAC_Item_BloodthornOld::OnSpellStart" (server.dll:0xd4b070, KeyValues name in 0x24ca30); base empty, 135 overrides are the cast effect on m_hCastTarget
    virtual void OnChannelInterrupted(bool bInterrupted); // slot 246 (+0x7b0): guess: name; empty, no override; 0xca3e7 calls it with true before "dota_ability_channel_finished"
    virtual void OnOwnerSpawned();                     // slot 247 (+0x7b8): guess: 0xccc00 tail-calls RefreshIntrinsicModifier
    virtual void OnCombatStart();                      // slot 248 (+0x7c0): guess: base empty, no override; called for every ability of a unit by the combat-start path
    virtual void OnCombatEnd();                        // slot 249 (+0x7c8): guess: base empty, no override; called for every ability of a unit by the round-end path
    virtual int GetAbilityManaCost(int nLevel);        // slot 250 (+0x7d0): 0xcca30 (recorded name); argument: 0x3146bb, 0xc9570 pass -1; guess: its name
    virtual int GetAbilityDamage();                    // slot 251 (+0x7d8): 0xccab0 (recorded name)
    virtual int GetManaCost(int nLevel);               // slot 252 (+0x7e0): guess: name; 0xccb30 scales slot 250 by a factor of the owning NPC, 0xce2e0 stores the result as an integer; CDAC_Item override 0xb6840
    virtual void SetOverrideManaCost(int nManaCost);   // slot 253 (+0x7e8): 0xb4e90 `m_nOverrideManaCost = nManaCost`
    virtual void OnOwnerTakeDamage(CBaseEntity* pAttacker, int nDamage); // slot 254 (+0x7f0), guess: empty base, arguments from 0xc9eb1..0xc9eba
    virtual bool OnProjectileHit(const DACProjectileHitInfo_t& info); // slot 255 (+0x7f8): base false, 39 overrides (Dota name)
    virtual void OnProjectileThink(const DACProjectileHitInfo_t& info); // slot 256 (+0x800): guess: base empty; overrides copy the record position (+0x04..+0x0c)
    virtual void Unk_257();                            // slot 257 (+0x808): empty; no override, no caller
    virtual bool Unk_258();                            // slot 258 (+0x810): returns true; no override, no caller
    virtual bool IsInterruptible();                    // slot 259 (+0x818): guess: base true; false in Dissimilate / Shukuchi / Toss / Poof (movement casts)
    virtual bool IsUnderlordAbility();                 // slot 260 (+0x820): guess: base false, true in the Anessix / Jull / Hobgen / Enno ability classes
    virtual void ReleaseChanneledEffect();             // slot 261 (+0x828): 0xcb7a0
    virtual KeyValues3* GetAbilityKeyValues();         // slot 262 (+0x830): 0xce4d0 loads the definition lazily (0xc98c0) and returns its KV3 node; callers pass the result to KeyValues3 FindMember 0xb5dc60 (LoadSpecialValues family)
    virtual const char* GetChargesModifierName();      // slot 263 (+0x838): guess: base null; CDAC_Item_ForceStaff returns "modifier_force_staff_charges"
    virtual int GetMaxCharges();                       // slot 264 (+0x840): base 0
    virtual float GetChargeRestoreTime();              // slot 265 (+0x848): guess: base 0.0f; CDAC_Item_ForceStaff reads a per-level special
    virtual int GetCurrentCharges();                   // slot 266 (+0x850): 0xce5b0
    virtual void ConsumeCharge();                      // slot 267 (+0x858): 0xce670
    virtual void OnOwnerAttackLanded();                // slot 268 (+0x860): guess: base empty; CDAC_Ability_TemplarAssassin_Meld sets its +0x550 flag
    virtual void OnOwnerTeleported();                  // slot 269 (+0x868): guess: base empty; CDAC_Ability_Venomancer_VenomousGale override; one caller
    virtual void AddModifierToUnitsInRowRange(int nRowRadius, int nColumnRadius, const char* pszModifierName, KeyValues* pModifierKV, int nTargetTeam, int nTargetType, int nTargetFlags); // slot 270 (+0x870): 0xcfba0 guess: name and parameter names (h2: callers 0x29b110 / 0x26cad0 / 0x26fe30 pass KV "row_radius", "modifier_vitality_booster")

    int32_t m_iAbilityIndex;          // +0x440
    bool m_bHidden;                   // +0x444
    bool m_bActivated;                // +0x445
    bool m_bToggleState;              // +0x446
    bool m_bRefCountsModifiers;       // +0x447
    int32_t m_iModifierRefCount;      // +0x448
    bool m_bIsEnabled;                // +0x44c schema type bool (byte test at server.dll:0x2c0f7c)
    float m_fCooldown;                // +0x450 schema type float (movss at server.dll:0x2c0fc0)
    int32_t m_iCastRange;             // +0x454
    float m_flCooldownLength;         // +0x458
    int32_t m_iManaCost;              // +0x45c
    float m_flOverrideCastPoint;      // +0x460
    uint32_t m_bAutoCastState;        // +0x464
    float m_flCastStartTime;          // +0x468
    bool m_bInIndefiniteCooldown;     // +0x46c
    uint8_t m_bFrozenCooldown[3];     // +0x46d
    int32_t m_nCastTimes;             // +0x470
    bool m_bIsStolen;                 // +0x474 schema
    // +0x478 non-schema: the ability definition (server.dll:0x0c9440 stores FindAbilityDefinitionByName's result or a
    // new 0xf8-byte DAC_AbilityData_t; slot 250 0xcca30 `mov rcx,[rcx+0x478]` and loads it through 0xc98c0 when
    // null; slots 211 / 215 / 216 / 227 / 233 / 251 / 262 read it). guess: name (i4b REQUEST 2026-11-28)
    DAC_AbilityData_t* m_pAbilityData;
    bool m_bInAbilityPhase;           // +0x480
    uint8_t m_bChanneling[3];         // +0x481
    float m_flChannelStartTime;       // +0x484
    int32_t m_iLevel;                 // +0x488
    int32_t m_nOverrideManaCost;      // +0x48c
    // Values of the ability keys that were read already, by key name. guess: names, and the element types of the first two (their
    // destructors are folded into server.dll:0x1f3230: 0x20-byte entries, a value of 24 bytes with elements that own nothing)
    CUtlHashDict<CUtlVector<int32_t> > m_mapCachedInts;       // +0x490
    CUtlHashDict<CUtlVector<float> > m_mapCachedFloats;       // +0x4b8
    CUtlHashDict<CUtlVector<CUtlString> > m_mapCachedStrings; // +0x4e0 its destructor 0x1f5220 frees strings (0x205990)
    CBaseHandle m_hCastTarget;        // +0x508
    Vector m_vCastPosition;           // +0x50c
    CDAC_IntrinsicBuffRef m_IntrinsicBuff; // +0x518
    uint64_t m_nUnknown530;           // +0x530
};
static_assert(offsetof(CDAC_Ability, m_mapCachedInts) == 0x490, "CDAC_Ability::m_mapCachedInts");
static_assert(offsetof(CDAC_Ability, m_IntrinsicBuff) == 0x518, "CDAC_Ability::m_IntrinsicBuff");
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

typedef struct HSCRIPT__* HSCRIPT;      // src: public SDK vscript/ivscript.h (script instance handle); same as vscript/hscript.h
struct CScriptVariant;                  // script variant value (vscript_binding_g15.h)
typedef CScriptVariant ScriptVariant_t; // SDK name
enum VRControllerType_t : int;          // guess: return type of CBasePlayer::GetVRControllerType (field type stays unknown)

// ---- CSceneEntity (schema server.dll.json: sizeof 0x8e0, 81 fields, MI IChoreoEventCallback @ +0x440) ----
// src: guess - variadic scene diagnostics, server.dll:0x936ed0 calls V_vsnprintf
void ScenePrintf(const char* format, ...);

class CSceneListManager; // source2/server_scene_list_manager.h
class CUtlSymbolTable;   // tier1/utlsymbol.h

class CSceneEntity : public CPointEntity, public IChoreoEventCallback {
public:
    void InputTriggerEvent(inputdata_t& inputdata); // server.dll:0x93e470 (data description name)
    typedef CSceneEntity ThisClass;
    class CChoreoScene* GenerateSceneForSound(CBaseEntity* pFlexActor, const char* soundname); // server.dll:0x93b730
    CSceneEntity(); // server.dll:0x93abc0 (schema class ops 0x9478f0, 0x947de0)
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    struct SpeakEventSound_t {
        uint16_t m_nSymbol;
        float m_flTime;
        SpeakEventSound_t() : m_nSymbol(0xFFFF) {}
        SpeakEventSound_t(const SpeakEventSound_t& other)
            : m_nSymbol(other.m_nSymbol), m_flTime(other.m_flTime) {}
    };

    // own vtable slots start at 210 (RTTI vtable server.dll:0xf81db0, 261 slots; CPointEntity has 210)
    virtual void OnLoaded(); // slot 210 (+0x690): server.dll:0x93eb90; public Source SDK sceneentity.cpp (CInstancedSceneEntity::OnLoaded 0x945d90 has the SDK body)
    virtual void OnSceneFinished(bool cancelled, bool fireoutput); // slot 211 (+0x698): server.dll:0x943bd0, tests m_pScene first (Source SDK sceneentity.cpp)
    // slots 212 to 223: public Source SDK sceneentity.cpp
    virtual void DoThink(float frametime);                      // slot 212 (+0x6a0): server.dll:0x93de90
    virtual void PauseThink();                                  // slot 213 (+0x6a8): server.dll:0x93bf70 (str "%s : PauseThink canceling playback\n")
    virtual void ClearInterrupt();                              // slot 214 (+0x6b0): server.dll:0x943190
    virtual void CheckInterruptCompletion();                    // slot 215 (+0x6b8): server.dll:0x943110
    virtual bool InterruptThisScene(CSceneEntity* otherScene);  // slot 216 (+0x6c0): server.dll:0x943070
    virtual void NotifyOfCompletion(CSceneEntity* interruptor); // slot 217 (+0x6c8): server.dll:0x9433c0
    virtual void StartPlayback();                               // slot 218 (+0x6d0): server.dll:0x93ec10
    virtual void PausePlayback(); // slot 219 (+0x6d8)
    virtual void ResumePlayback(); // slot 220 (+0x6e0): server.dll:0x93f630
    virtual void CancelPlayback(); // slot 221 (+0x6e8)
    virtual void PitchShiftPlayback(float fPitch); // slot 222 (+0x6f0): server.dll:0x93f830
    virtual void QueueResumePlayback();            // slot 223 (+0x6f8): server.dll:0x93fb20
    // src: guess - EndEvent (server.dll:0x940770) dispatches by event type, named by the table at 0x1116248.
    virtual void SceneSlot224();
    virtual void DispatchEndExpression(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot226();
    virtual void DispatchEndFlexAnimation(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot228();
    virtual void DispatchEndGesture(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot230();
    virtual void DispatchEndLookAt(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot232();
    virtual void DispatchEndMoveTo(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot234();
    virtual void DispatchStartFlaggedEvent(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // slot 235, server.dll:0x93dcf0
    virtual void SceneSlot236();
    virtual void DispatchEndFace(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot238();
    virtual void DispatchEndSequence(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot240();
    virtual void DispatchEndAnimGraphController(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot242();
    virtual void DispatchStartInterrupt(); // slot 243, server.dll:0x93c410 (guess: interrupt start handler)
    virtual void DispatchEndInterrupt(CChoreoScene* scene, CChoreoEvent* event);
    virtual void SceneSlot245();
    virtual void DispatchEndGeneric(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void SceneSlot247();
    virtual void DispatchEndPermitResponses(CChoreoScene* scene, CBaseFlex* actor, CChoreoEvent* event);
    virtual void DispatchProcessLoop(CChoreoScene* scene, CChoreoEvent* event); // slot 249 (+0x7c8): server.dll:0x93c290; public Source SDK sceneentity.cpp
    virtual void DispatchPauseScene(CChoreoScene* scene, const char* parameters); // slot 250 (+0x7d0): server.dll:0x93c130; public Source SDK sceneentity.cpp
    virtual void SceneSlot251();
    virtual float EstimateLength(); // slot 252 (+0x7e0): bound as vcall thunk server.dll:0x965804 by the class description builder 0x939db0
    virtual float GetPostSpeakDelay(); // slot 253 (+0x7e8): server.dll:0xc8e80 returns 0, CInstancedSceneEntity 0x944980
    // MSVC places overloads in the reverse order of their declarations.
    virtual CBaseFlex* FindNamedActor(int index);                         // slot 256 (+0x800): server.dll:0x941550
    virtual CBaseFlex* FindNamedActor(class CChoreoActor* pChoreoActor);  // slot 255 (+0x7f8): server.dll:0x9417b0
    virtual CBaseFlex* FindNamedActor(const char* name);                  // slot 254 (+0x7f0): server.dll:0x9417f0
    virtual CBaseEntity* FindNamedEntity(const char* pszName, CBaseEntity* pSearchingEntity, bool bAllowWildcard, bool bForceFind); // slot 257 (+0x808)
    virtual CBaseEntity* FindNamedEntityClosest(const char* name, CBaseEntity* pActor = nullptr, bool bBaseFlexOnly = false, bool bUseClear = false, const char* pszSecondary = nullptr); // slot 258 (+0x810): server.dll:0x942a20; public Source SDK sceneentity.cpp
    virtual CBaseEntity* FindCamera(); // slot 259 (+0x818): server.dll:0x942ca0; the script binding ScriptFindCamera 0x941e70 calls it
    virtual void SetCamera(CBaseEntity* pCam); // slot 260 (+0x820)

    // src: script binding names in the class description builder server.dll:0x939db0 (#func strings)
    bool IsPlayingBack();                                                     // server.dll:0x936950
    bool IsPaused();                                                          // server.dll:0x936960
    void ScriptStartPlayback(HSCRIPT hActivator);                             // server.dll:0x93e160 guess: parameter name
    void ScriptCancelPlayback();                                              // server.dll:0x93e340
    void AddBroadcastTeamTarget(int nTeamIndex);                              // server.dll:0x944590
    void RemoveBroadcastTeamTarget(int nTeamIndex);                           // server.dll:0x944780
    HSCRIPT ScriptFindNamedEntity(const char* pszName);                       // server.dll:0x941e20
    bool ScriptLoadSceneFromString(const char* pszFilename, const char* pszData); // server.dll:0x940e30
    HSCRIPT ScriptFindCamera();                                               // server.dll:0x941e70

    void Precache();                                                                   // server.dll:0x93bbc0 (89 B)
    void DispatchStartStopPoint();                                                     // server.dll:0x93c350 (178 B)
    void DispatchStartFireTrigger(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93c4e0 (31 B)
    void DispatchStartSpeak(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent, void* pExtra); // server.dll:0x93c690 (30 B)
    void DispatchStartAnimGraphController(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93c6b0 (117 B)
    void DispatchStartPermitResponses(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93dd70 (120 B)

    void StartEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;   // server.dll:0x93fbf0
    void EndEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;     // server.dll:0x940770
    void ProcessEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override; // server.dll:0x941150
    bool CheckEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event) override;   // server.dll:0x941420
    void OnRestore() override;                     // slot 17, server.dll:0x93bc20
    void SetCurrentTime(float t, bool forceClientSync); // inlined into DoThink and StartPlayback; public Source SDK sceneentity.cpp
    bool ShouldNetwork() const;                    // inlined into OnRestore and StartPlayback; public Source SDK sceneentity.cpp
    void SetRestoring(bool bRestoring);            // inlined into OnRestore; public Source SDK sceneentity.cpp
    bool CheckActors();                            // server.dll:0x93e700; public Source SDK sceneentity.cpp
    void ClearSceneEvents(CChoreoScene* scene, bool canceled); // server.dll:0x942db0; public Source SDK sceneentity.cpp
    void UnloadScene();                            // server.dll:0x940fd0; public Source SDK sceneentity.cpp
    bool InvolvesActor(CBaseEntity* pActor);       // inlined into OnSceneFinished and CheckActors; public Source SDK sceneentity.cpp
    static bool SpeakEventSoundLessFunc(const SpeakEventSound_t& lhs, const SpeakEventSound_t& rhs); // server.dll:0x93f170; public Source SDK sceneentity.cpp
    void BuildSortedSpeakEventSoundsPrefetchList(CChoreoScene* scene, CUtlSymbolTable& table,
                                                 CUtlRBTree<SpeakEventSound_t>& soundnames, float timeOffset); // server.dll:0x93f180
    void ClearSchedules(CChoreoScene* scene);      // server.dll:0x942fd0; public Source SDK sceneentity.cpp

    void BasePrecache();                                                               // server.dll:0xb19690

    CUtlSymbolLarge m_iszSceneFile;          // +0x448
    CUtlSymbolLarge m_iszResumeSceneFile;    // +0x450
    CUtlSymbolLarge m_iszTarget1;            // +0x458
    CUtlSymbolLarge m_iszTarget2;            // +0x460
    CUtlSymbolLarge m_iszTarget3;            // +0x468
    CUtlSymbolLarge m_iszTarget4;            // +0x470
    CUtlSymbolLarge m_iszTarget5;            // +0x478
    CUtlSymbolLarge m_iszTarget6;            // +0x480
    CUtlSymbolLarge m_iszTarget7;            // +0x488
    CUtlSymbolLarge m_iszTarget8;            // +0x490
    CBaseHandle m_hTarget1;                  // +0x498
    CBaseHandle m_hTarget2;                  // +0x49c
    CBaseHandle m_hTarget3;                  // +0x4a0
    CBaseHandle m_hTarget4;                  // +0x4a4
    CBaseHandle m_hTarget5;                  // +0x4a8
    CBaseHandle m_hTarget6;                  // +0x4ac
    CBaseHandle m_hTarget7;                  // +0x4b0
    CBaseHandle m_hTarget8;                  // +0x4b4
    CNetworkVar(bool, m_bIsPlayingBack); // +0x4b8
    CNetworkVar(bool, m_bPaused); // +0x4b9
    CNetworkVar(bool, m_bMultiplayer); // +0x4ba
    CNetworkVar(bool, m_bAutogenerated); // +0x4bb
    CNetworkVar(float, m_flForceClientTime); // +0x4bc
    float m_flCurrentTime = 0.0f; // +0x4c0
    float m_flFrameTime = 0.0f; // +0x4c4
    bool m_bCancelAtNextInterrupt = false; // +0x4c8
    float m_fPitch = 1.0f; // +0x4cc
    bool m_bAutomated = false; // +0x4d0 (one byte in the data description 0x937230)
    int32_t m_nAutomatedAction = 0; // +0x4d4
    float m_flAutomationDelay = 0.0f; // +0x4d8
    float m_flAutomationTime = 0.0f; // +0x4dc
    CBaseHandle m_hWaitingForThisResumeScene;// +0x4e0
    bool m_bWaitingForResumeScene = false; // +0x4e4
    bool m_bPausedViaInput = false; // +0x4e5
    bool m_bPauseAtNextInterrupt = false; // +0x4e6
    bool m_bWaitingForActor = false; // +0x4e7
    bool m_bWaitingForInterrupt = false; // +0x4e8
    bool m_bInterruptedActorsScenes = false; // +0x4e9
    bool m_bBreakOnNonIdle = false; // +0x4ea
    CUtlVector<CHandle<CBaseFlex>> m_hActorList; // +0x4f0 (element type: RTTI of the CUtlVectorDataOps instance in the data description 0x937230)
    CUtlVector<CHandle<CBaseEntity>> m_hRemoveActorList;        // +0x508
    CChoreoScene* m_pScene = nullptr; // +0x520 (within m_hRemoveActorList 32B span)
    int32_t m_nSceneFlushCounter = 0; // +0x528
    CNetworkVar(uint16_t, m_nSceneStringIndex);            // +0x52c (16 bit: server.dll:0x93edef)
    CEntityOutput m_OnStart;               // +0x530
    CEntityOutput m_OnCompletion;          // +0x558
    CEntityOutput m_OnCanceled;            // +0x580
    CEntityOutput m_OnPaused;              // +0x5a8
    CEntityOutput m_OnResumed;             // +0x5d0
    CEntityOutput m_OnTrigger1;            // +0x5f8
    CEntityOutput m_OnTrigger2;            // +0x620
    CEntityOutput m_OnTrigger3;            // +0x648
    CEntityOutput m_OnTrigger4;            // +0x670
    CEntityOutput m_OnTrigger5;            // +0x698
    CEntityOutput m_OnTrigger6;            // +0x6c0
    CEntityOutput m_OnTrigger7;            // +0x6e8
    CEntityOutput m_OnTrigger8;            // +0x710
    CEntityOutput m_OnTrigger9;            // +0x738
    CEntityOutput m_OnTrigger10;           // +0x760
    CEntityOutput m_OnTrigger11;           // +0x788
    CEntityOutput m_OnTrigger12;           // +0x7b0
    CEntityOutput m_OnTrigger13;           // +0x7d8
    CEntityOutput m_OnTrigger14;           // +0x800
    CEntityOutput m_OnTrigger15;           // +0x828
    CEntityOutput m_OnTrigger16;           // +0x850
    CBaseHandle m_hInterruptScene;           // +0x878
    int32_t m_nInterruptCount = 0; // +0x87c
    bool m_bSceneMissing = false; // +0x880
    bool m_bInterrupted = false; // +0x881
    bool m_bCompletedEarly = false; // +0x882
    bool m_bInterruptSceneFinished = false; // +0x883
    bool m_bRestoring = false; // +0x884
    bool m_bGenerated = false; // +0x885
    CUtlVector<CHandle<CSceneEntity>> m_hNotifySceneCompletion; // +0x888 element types: public Source SDK sceneentity.cpp
    CUtlVector<CHandle<CSceneListManager>> m_hListManagers;     // +0x8a0
    CUtlSymbolLarge m_iszSoundName;          // +0x8b8
    CBaseHandle m_hActor;                    // +0x8c0
    CBaseHandle m_hActivator;                // +0x8c4
    CBaseHandle m_hCamera;                   // +0x8c8
    uint32_t m_BusyActor = 0; // +0x8cc
    int32_t m_iPlayerDeathBehavior = 0; // +0x8d0
    void* m_pRecipientFilter = nullptr; // +0x8d8
};
static_assert(sizeof(CSceneEntity::SpeakEventSound_t) == 8, "SpeakEventSound_t size");
static_assert(offsetof(CSceneEntity, m_iszSceneFile) == 0x448, "CSceneEntity::m_iszSceneFile");
static_assert(offsetof(CSceneEntity, m_pScene) == 0x520, "CSceneEntity::m_pScene");
static_assert(offsetof(CSceneEntity, m_OnCompletion) == 0x558, "CSceneEntity::m_OnCompletion");
static_assert(offsetof(CSceneEntity, m_hInterruptScene) == 0x878, "CSceneEntity::m_hInterruptScene");
static_assert(offsetof(CSceneEntity, m_bGenerated) == 0x885, "CSceneEntity::m_bGenerated");
static_assert(offsetof(CSceneEntity, m_hCamera) == 0x8c8, "CSceneEntity::m_hCamera");
static_assert(offsetof(CSceneEntity, m_pRecipientFilter) == 0x8d8, "CSceneEntity::m_pRecipientFilter");
static_assert(sizeof(CSceneEntity) == 0x8e0, "CSceneEntity size");
DECLARE_ENTITY_CLASS_ALIAS(logic_choreographed_scene, CSceneEntity); // RTTI; schema class ops 0x9478f0

// ---- CDAC_NPC (schema server.dll.json: sizeof 0x8a0, 61 fields) ----
enum EUnitKeyword : int; // protobuf enum of dac_gamemessages.proto (values in work/src/server.dll/include/dac_modifier_events.h)
class CDAC_NPC : public CBaseEntity {
public:
    void EquipItem(CDAC_Item* pItem); // server.dll:0x2bd170 (str "CDAC_NPC::EquipItem")
    void SetHealth(int nHealth) override; // slot 165: server.dll:0x2b7710
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2af7f0
    CUtlVector<EUnitKeyword> GetKeywords(); // server.dll:0x2be1a0 guess: name; unit keyword list by value (rcx = this, rdx = hidden result) (h1)
    void Think() override; // slot 123, 0x2b1910 updates unit state and checks regen
    void RecalculateMaxHealth(); // server.dll:0x2b7320; guess: name
    // own vtable slots 210..232 (RTTI vtable server.dll:0xdb9ef8, 233 slots; work/notes/dac-vtable-and-type-map.md 1.2)
    virtual void Resurrect();                         // src: guess - slot 210 (+0x690), server.dll:0x2b6400 logs resurrection and resets life state
    virtual bool IsUnderlord();                        // slot 211 (+0x698): guess: 0x2bd380 `m_pUnitData->+0x28 == 10` (definition pointer at +0x608)
    virtual bool HasUnreadyActiveAbility();           // slot 212 (+0x6a0): guess: 0x2b2db0 tests !IsItem() && !IsAbilityReady()
    virtual float GetPhysicalArmorValue();             // slot 213 (+0x6a8): 0x2b25c0 IGNORE_PHYSICAL_ARMOR list, m_flPhysicalArmorValue (Dota name)
    virtual float GetBaseMagicalResistanceValue();     // slot 214 (+0x6b0): 0x2b2380 `return m_flMagicalResistanceValue` (Dota name)
    virtual void RegenThink();                         // slot 215 (+0x6b8): guess: 0x2b1680 needs m_bCombatStarted, calls slots 221 / 217
    virtual float GetConstantBasedManaRegen();         // slot 216 (+0x6c0): 0x2b0f60 MANA_REGEN_CONSTANT lists (Dota name)
    virtual float GetManaRegen();                      // slot 217 (+0x6c8): 0x2b1080 (Dota name)
    virtual float GetBaseHealthRegen();                // slot 218 (+0x6d0): 0x298b80 `return m_flHealthRegen`
    virtual float GetBaseManaRegen();                  // slot 219 (+0x6d8): 0x298b90 `return m_flManaRegen`
    virtual float GetConstantBasedHealthRegen();       // slot 220 (+0x6e0): guess: 0x2b1200 sums HEALTH_REGEN_CONSTANT
    virtual float GetHealthRegen();                    // slot 221 (+0x6e8): 0x2b14d0 (Dota name)
    virtual int GetBaseDamageMin();                    // slot 222 (+0x6f0): guess: 0x2ba9e0 m_nMinBaseAttackDamage + BASEATTACK_BONUSDAMAGE (int result: `cvttss2si eax; add eax,[rsi+0x480]`)
    virtual int GetBaseDamageMax();                    // slot 223 (+0x6f8): guess: 0x2baa90 twin of slot 222 (int result)
    virtual void ResetAttackState();                   // slot 224 (+0x700): guess: base empty; CDAC_NPC_AssassinBase 0x2c8370 resets its +0x8ac timer to -1
    virtual bool UpdateSpecialAttack();                // slot 225 (+0x708): guess: base false; one override
    virtual CDAC_NPC* GetCurrentEnemy();               // slot 226 (+0x710): 0x2be490 `return m_pCurrentEnemy`
    virtual void ClearCurrentEnemy();                  // slot 227 (+0x718): guess: 0x2be4a0 tail-calls SetCurrentEnemy(nullptr)
    virtual CDAC_NPC* FindBestEnemy(bool bIgnoreRange); // slot 228 (+0x720): guess: 0x2be800 BEST_TARGET list, str "CDACPathFinderScopeCache", calls 226 / 230
    virtual bool IsTargetInRange(CDAC_NPC* pTarget, int nExtraRange); // slot 229 (+0x728): guess: 0x2be4b0 follow-target / scene-node distance; called by slot 230
    virtual bool CanAttackTarget(CDAC_NPC* pTarget, int nFlags); // slot 230 (+0x730): 0x2bf310 (name from server_dac_modifier_pangolier_targeting.h); nFlags: bits 1, 2 and 4 are tested, server.dll:0x35eb70 passes 4 for an assassin; guess: name nFlags
    virtual void SetCurrentEnemy(CDAC_NPC* pEnemy);    // slot 231 (+0x738): 0x2bf980 `m_pCurrentEnemy = pEnemy`
    virtual bool IsSpecialAttackActive();              // slot 232 (+0x740): guess: base false; CDAC_NPC_AssassinBase 0x2c8840 runs its +0x8ac timer

    // non-virtual (i3b REQUEST; inline body of AddNewModifier lives in dac_npc_modifiers.h)
    CDAC_Modifier* AddNewModifier(CBaseEntity* pCaster, CDAC_Ability* pAbility, const char* pszModifierName, KeyValues* pKV, bool bIgnoreStatusResist); // src: server.dll:0x2b3190 (196 B out-of-line copy, inlined into its callers); guess: name (Dota AddNewModifier)
    float GetStatusResistedDuration(float flDuration, CDAC_NPC* pCaster); // src: server.dll:0x2b28b0 (701 B, chained); guess: name

    CDAC_ModifierManager* m_pModifierManager; // +0x440 (verified in server.dll:0x2b25c0)
    void* m_pModifierReserved;                // +0x448
    int64_t m_nUnitState64;                   // +0x450
    void* m_pCurrentEnemy;                    // +0x458
    void* m_pUnitState;                       // +0x460
    int32_t m_nUnitID;                        // +0x468
    int32_t m_nEntIndex;                      // +0x46c
    int32_t m_nRank;                          // +0x470
    int32_t m_nTeamNumber;                    // +0x474
    float m_flPhysicalArmorValue;             // +0x478
    float m_flMagicalResistanceValue;         // +0x47c
    int32_t m_nMinBaseAttackDamage;           // +0x480
    int32_t m_nMaxBaseAttackDamage;           // +0x484
    float m_flMana;                           // +0x488
    float m_flMaxMana;                        // +0x48c
    bool m_bSpecialSummon;                    // +0x490
    uint8_t m_bForceBigHealthbar[3];          // +0x491
    int32_t m_iStartingMaxHealth;             // +0x494
    float m_flBaseMaxHealth;                  // +0x498 (schema float32; server.dll:0x2b7419 stores a float)
    void* m_pScaryEnemy;                      // +0x4a0
    int32_t m_nFearRange;                     // +0x4a8
    float m_flFearCompletionTime;             // +0x4ac
    float m_flNextRegenThink;                 // +0x4b0
    float m_flHealthRegen;                    // +0x4b4
    float m_flHealthRegenCounter;             // +0x4b8
    float m_flHealthThinkRegen;               // +0x4bc
    float m_flManaRegenCounter;               // +0x4c0
    float m_flManaThinkRegen;                 // +0x4c4
    float m_flManaRegen;                      // +0x4c8
    float m_flAttackRate;                     // +0x4cc
    float m_flAttackAnimationPoint;           // +0x4d0
    int32_t m_nAttackRange;                   // +0x4d4
    float m_flLastAttackTime;                 // +0x4d8
    float m_flHealingAccumulator;             // +0x4dc
    uint64_t m_flDamageAccumulator;           // +0x4e0
    uint8_t m_StoredDamageInfo[152];          // +0x4e8
    uint32_t m_bHasStoredDamageInfo;          // +0x580
    CBaseHandle m_hSummonOwner;               // +0x584
    bool m_bIsPlaceableItem;                  // +0x588
    bool m_bIgnoreForRoundEnd;                // +0x589
    uint8_t m_bWalkThroughGate[6];            // +0x58a
    CUtlVector<CHandle<CBaseEntity>> m_vecAbilities; // +0x590 (24 B)
    uint8_t m_vecParticleAttachments[88];     // +0x5a8
    CHandle<CDAC_Ability> m_hAbility;         // +0x600 guess: 0x2c8e9b resolves this and calls IsItem
    struct DACUnitRuntime* m_pUnitData;       // +0x608 ctor 0x2af460 stores the result of 0x2c1c80
    // guess: name. Pseudo-random roll state: key = roll id constant of the call site, value = running chance
    // (server.dll:0x310d7d `lea rcx,[unit+0x610]; call 0x2d95c0` = InsertUnconstructed; node memory +0x640; the
    // constructor server.dll:0x2aee10 initialises six such containers at +0x610, +0x698, +0x6f0, +0x748, +0x7a0, +0x7f8;
    // mac552 server 0x551af0 = RollPseudoRandomPercentage(unsigned, int, CDAC_NPC*) is its only typed user so far).
    CUtlHashMap<int, float> m_mapPseudoRandom; // +0x610 (0x58 B)
    bool m_bExpired;                          // +0x668
    uint8_t m_bIsNeutralCreep[3];             // +0x669
    uint8_t m_nTotalDamageGiven[484];         // +0x66c
    int32_t m_nTotalHealingDone;              // +0x850
    float m_flTotalKills;                     // +0x854
    int32_t m_nRoundKills;                    // +0x858
    int32_t m_nKillStreak;                    // +0x85c
    int32_t m_nDuelBonusDamage;               // +0x860
    float m_flTimeOfDeath;                    // +0x864
    bool m_bForceKill;                        // +0x868
    bool m_bCombatStarted;                    // +0x869
    uint16_t m_bPostCombatSequenceOver;       // +0x86a
    float m_fUnderlordPower;                  // +0x86c movss at server.dll:0x2c106c
    uint32_t m_fUnderPowerModifier;           // +0x870
    uint32_t m_fUnderPowerModifierIncrement;  // +0x874
    void* m_pFollowTarget;                    // +0x878
    int64_t m_nFollowDistance;                // +0x880
    uint8_t m_RecalculateReachableEnemy[16];  // +0x888
    int32_t m_nStatusEffectIndex;             // +0x898
    int32_t m_itemOverride;                   // +0x89c
};
static_assert(offsetof(CDAC_NPC, m_pModifierManager) == 0x440, "CDAC_NPC::m_pModifierManager");
static_assert(offsetof(CDAC_NPC, m_flPhysicalArmorValue) == 0x478, "CDAC_NPC::m_flPhysicalArmorValue");
static_assert(offsetof(CDAC_NPC, m_vecAbilities) == 0x590, "CDAC_NPC::m_vecAbilities");
static_assert(sizeof(CDAC_NPC) == 0x8a0, "CDAC_NPC size");

// ---- CTeam (schema server.dll.json: sizeof 0x508, 7 fields) ----
class CTeam : public CBaseEntity {
public:
    virtual void Init(const char* pName, int iNumber); // slot 210 (+0x690): server.dll:0x96ba30; public Source SDK team.h, like the names below
    virtual const char* GetName(); // slot 211 (+0x698): 0x96bb10, 0x8f4b40; public Source SDK team.h, after Init
    virtual void TeamSlot212();
    // src: guess - slot 213 (+0x6a8), team policy consulted by CBaseEntity::ShouldTransmit at 0x7d9613.
    virtual int ShouldTransmitEntity(const CCheckTransmitInfo* pInfo, CBaseEntity* pEntity);
    virtual void InitializeSpawnpoints();                       // slot 214 (+0x6b0): called by Init
    virtual void AddSpawnpoint(CTeamSpawnPoint* pSpawnPoint);    // slot 215 (+0x6b8): server.dll:0x96bb30
    virtual void RemoveSpawnpoint(CTeamSpawnPoint* pSpawnPoint); // slot 216 (+0x6c0): server.dll:0x96bc40
    virtual CBaseEntity* SpawnPlayer(CBasePlayer* pPlayer); // slot 217 (+0x6c8): server.dll:0x96bcd0; public Source SDK team.cpp
    virtual void InitializePlayers();               // slot 218 (+0x6d0): called by Init
    virtual void AddPlayer(CBasePlayer* pPlayer);    // slot 219 (+0x6d8): server.dll:0x96be30
    virtual void RemovePlayer(CBasePlayer* pPlayer); // slot 220 (+0x6e0): server.dll:0x96bfa0

    typedef CTeam ThisClass;

    CUtlVector<CTeamSpawnPoint*> m_aSpawnPoints; // +0x440
    CUtlVectorRaw m_aPlayers; // +0x458
    CNetworkVar(int32_t, m_iScore); // +0x470
    int32_t m_iRoundsWon; // +0x474
    char m_szTeamname[132]; // +0x478
    int32_t m_iDeaths; // +0x4fc
    int32_t m_iLastSpawn; // +0x500 (read and written as 32 bits, 0x96bcd0)
};
static_assert(offsetof(CTeam, m_aSpawnPoints) == 0x440, "CTeam::m_aSpawnPoints");
static_assert(sizeof(CTeam) == 0x508, "CTeam size");

struct InfoForResourceTypeCModel;
template <class T> class CWeakHandle;
typedef CWeakHandle<InfoForResourceTypeCModel> HModel;

// ---- CBaseModelEntity (schema server.dll.json: sizeof 0x638, 22 fields) ----
class CBaseModelEntity : public CBaseEntity {
public:
    typedef CBaseModelEntity ThisClass;
    void InputSkin(inputdata_t& inputdata); // server.dll:0x704de0 (data description 0x7062c0)
    void SetSkin(int nSkinIndex);           // server.dll:0x704ee0; public Source SDK name
    uint64_t GetMeshGroupMask() const;      // guess: name, from its script binding below; expanded everywhere
    void SetMeshGroupMask(uint64_t nMask);  // guess: name, the same way
    void EnableMeshGroup_LegacyDoNotUse(const char* pszMeshGroup, bool bEnable); // src: server.dll:0x704a10 (string with this name)
    void SetBodygroupByName(const char* pszName, int nValue); // src: server.dll:0x704d40 (script binding name)
    void SetBodygroup(int nGroup, int nValue); // src: server.dll:0x704bb0 (script binding at 0x430438; warning string)
    void CopyMeshGroupMask(const CBaseModelEntity* pSource); // src: server.dll:0x704910 guess: name
    // Script functions, bound with these names at server.dll:0x430015, 0x430183 and 0x4302d5
    void ScriptSetSingleMeshGroup(const char* pMeshGroupName); // src: server.dll:0x434f70
    void ScriptSetMeshGroupMask(uint64_t nMeshGroupMask);      // src: server.dll:0x434ee0
    uint64_t ScriptGetMeshGroupMask();                         // src: server.dll:0x434e80
    bool TraceAttack(const CTakeDamageInfo& info, const Vector& vecDir, class CGameTrace* ptr) override; // slot 142, server.dll:0x7040e0
    void OnRestore() override; // slot 17, server.dll:0x703fa0; public Source SDK baseentity.h
    static datamap_t m_DataMap; // src: server.dll:0x117cac0 (the map the recorded data description of CBaseModelEntity fills; named by its entity class info)
    // src: server.dll:0x704fb0 (1,220 B), bound as the "SetRenderAttribute" input by the class getter server.dll:0x4354c0
    // (handler form of server.dll:0x3c67e0: caller, context, activator, value). guess: name (Input + the input name).
    void InputSetRenderAttribute(CEntityInstance* pCaller, void* pContext, CEntityInstance* pActivator, const CVariant& value);
    void InputAlpha(inputdata_t& inputdata); // server.dll:0x7060e0 (str "InputAlpha" / "Alpha" in the class data description 0x7062c0)
    CBaseModelEntity(); // server.dll:0x703570 (schema class ops 0x43f360, 0xa03550)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops server.dll:0x42edd0
    // so6 2026-11-29: out-of-line destructor (address not located). Evidence: m_Collision has a user-written
    // destructor that re-stores its vtable (schema class ops server.dll:0x3dc200, ops 3 / 5), and no derived-class
    // destructor stores that vtable at +0x4a8 (e.g. server.dll:0x09e740), so the model-entity destructor is a call.
    ~CBaseModelEntity();
    // own vtable slots 210..214 (RTTI vtable server.dll:0xedfd78, 215 slots)
    virtual float GetFadeScale();                                       // slot 210 (+0x690): 0xa2150 `return m_flFadeScale` (+0x5a4); CBaseAnimating overrides (0x6f32f0)
    virtual const char* DamageDecal(int bitsDamageType, int gameMaterial); // slot 211 (+0x698): 0x704250, str "BulletProof"/"ManhackCut" = Source SDK CBaseEntity::DamageDecal
    virtual void Unk_212();                                             // slot 212 (+0x6a0): 0x95180 empty; no name evidence
    virtual bool SUB_AllowedToFade();                                   // slot 213 (+0x6a8): 0x7056a0; public Source SDK subs.cpp
    virtual void SetViewOffset(const Vector& v);                        // slot 214 (+0x6b0): 0xa2140 tail-calls the m_vecViewOffset (+0x5d0) setter (Source SDK name)

    void SetModel(const char* pszModelName); // server.dll:0x7043b0
    // public Source SDK subs.cpp, names from the data description 0x7062c0
    void SUB_StartShadowFadeOut(float flDelay); // server.dll:0x705a00
    void SUB_PerformShadowFadeOut();            // server.dll:0x705b50 (think function)
    void SUB_StartShadowFadeIn(float flDelay);  // server.dll:0x705d20
    void SUB_PerformShadowFadeIn();             // server.dll:0x705e30 (think function)
    void SUB_StopShadowFade();                  // server.dll:0x706050 (think function)
    void SUB_StartFadeOut(float flDelay, bool bNotSolid); // server.dll:0x705480; public Source SDK subs.cpp, data description 0x7062c0
    void SUB_FadeOut();                                   // server.dll:0x7057f0; public Source SDK subs.cpp (think function)
    void SetCollisionBoundsFromModel(HModel hModel); // server.dll:0x704290 guess: name; the client has the same function (client_entity_model.h)

    uint64_t m_CRenderComponent; // +0x440
    int8_t m_nRenderMode; // +0x448
    int8_t m_nRenderFX; // +0x449
    bool m_bAllowFadeInView; // +0x44a
    uint8_t m_clrRender[5]; // +0x44b
    uint8_t m_RenderAttributeIDs[16]; // +0x450
    uint8_t m_RenderAttributeValues[64]; // +0x460
    CUtlStringToken m_LightGroup; // +0x4a0 src: field type 38 in the data description (server.dll:0x7062c0)
    uint32_t m_bRenderToCubemaps; // +0x4a4
    CCollisionProperty m_Collision; // +0x4a8 (168 B)
    uint8_t m_Glow[72]; // +0x550
    float m_flGlowBackfaceMult; // +0x598
    float m_fadeMinDist; // +0x59c
    float m_fadeMaxDist; // +0x5a0
    float m_flFadeScale; // +0x5a4
    float m_flShadowStrength; // +0x5a8
    int32_t m_nAddDecal; // +0x5ac
    Vector m_vDecalPosition; // +0x5b0
    Vector m_vDecalForwardAxis; // +0x5bc
    float m_flDecalHealBloodRate; // +0x5c8
    float m_flDecalHealHeightRate; // +0x5cc
    uint8_t m_vecViewOffset[104]; // +0x5d0
};
static_assert(offsetof(CBaseModelEntity, m_Collision) == 0x4a8, "CBaseModelEntity::m_Collision");
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

// ---- CBaseAnimating (schema server.dll.json: sizeof 0x7a0, 10 fields) ----
class CUtlString;   // tier1/utlstring.h
class CAnimVariant; // anim_variant.h

// src: RTTI CAudioEventTagListener (server.dll:0xee18a0). The owner is bound after construction.
class CAudioEventTagListener : public IAnimTagListener {
public:
    CAudioEventTagListener() { m_Listener.m_pObj = nullptr; }
    void OnAnimTag(IAnimTag* pTag, void* pArg) override;

    CBaseAnimating* m_pOwner;
    // src: guess - 0x6f0f30 hashes a 32-bit tag ID and passes the 8-byte sound event to 0x3f5a40.
    CUtlHashtable<uint32_t, SndOpEventGuid_t> m_Events;
    AnimTagRefPtr m_Listener;
};
static_assert(sizeof(CAudioEventTagListener) == 0x38, "CAudioEventTagListener size");

// src: guess - server.dll:0xb95130 initializes the easing state and rate.
struct AnimFloatEasing {
    explicit AnimFloatEasing(float flRate);
    float m_flStart;
    float m_flEnd;
    float m_flTime;
    float m_flPrevious;
    bool m_bActive;
    float m_flRate;
};

// src: schema CBaseAnimatingEasingFloat_t and CBaseAnimatingEasings_t.
// The server versions forward changes to the enclosing network variable.
struct CBaseAnimatingEasingFloat_t {
    typedef CBaseAnimatingEasingFloat_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);

    static constexpr float kDefaultRate = 5.0f;
    static constexpr float kFullBlend = 1.0f;
    CBaseAnimatingEasingFloat_t() : m_Easing(kDefaultRate), m_flGoal(kFullBlend) {}

    struct GraphParameterName {
        GraphParameterName() { m_Name = CUtlStringOwned(nullptr); }
        CUtlStringOwned m_Name;
    } m_GraphParameterName;
    AnimFloatEasing m_Easing;
    CNetworkVar(float, m_flGoal);
};

struct CBaseAnimatingEasings_t {
    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t, int32_t, ChangeAccessorFieldPathIndex_t);

    class NetworkVar_m_IKMasterBlendAmountEasing : public CBaseAnimatingEasingFloat_t {
    public:
        void NetworkStateChanged(uint32_t, int32_t, ChangeAccessorFieldPathIndex_t) override;
    } m_IKMasterBlendAmountEasing;
};

// src: guess - server.dll:0x865140 binds the owner and resets glow state.
void InitGlow(void* pGlow, CBaseModelEntity* pOwner);

class CBaseAnimating : public CBaseModelEntity {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x6f2410
    typedef CBaseAnimating ThisClass;
    int Restore(class IRestore& restore) override; // slot 15, server.dll:0x6f30f0
    void Teleport(const Vector* pNewPosition, const QAngle* pNewAngles, const Vector* pNewVelocity) override; // slot 134, server.dll:0x6f8ae0; public Source SDK baseanimating.h
    void Activate(int nActivateType) override; // slot 9, server.dll:0x6f2ea0; public Source SDK baseanimating.h
    void ScriptSetGraphLookTarget(Vector vValue); // server.dll:0x6f64b0
    float SetPoseParameter(const char* szName, float flValue); // server.dll:0x6f4de0 (297 B); public Source SDK baseanimating.h
    // script functions, strings "ScriptGetAttachmentOrigin", "ScriptGetAttachmentAngles", "ScriptGetAttachmentForward"
    const Vector& ScriptGetAttachmentOrigin(int iAttachment);  // server.dll:0x6f4500
    const Vector& ScriptGetAttachmentAngles(int iAttachment);  // server.dll:0x6f4600
    const Vector& ScriptGetAttachmentForward(int iAttachment); // server.dll:0x6f4760
    CBaseAnimating(); // server.dll:0x6f1f50 (schema class ops 0x8afb00, 0x43f5f0)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops server.dll:0x424a40
    ~CBaseAnimating(); // src: server.dll:0x430b80 (out of line; destroys m_CHitboxComponent through server.dll:0xa6980)
    virtual void AnimSlot215();
    virtual void AnimSlot216(); virtual void AnimSlot217(); virtual void AnimSlot218(); virtual void AnimSlot219();
    virtual void AnimSlot220(); virtual void AnimSlot221(); virtual bool GetAttachment(uint8_t nAttachment, struct matrix3x4_t& attachmentToWorld); /* slot 222 (+0x6f0): 0x6f44c0; public Source SDK baseanimating.h */ virtual void AnimSlot223();
    virtual void SetModelScale(float flScale); /* slot 224 (+0x700): 0x83e870 in the test mode "TEST_MODEL_SCALE"; public Source SDK baseanimating.h */ virtual void AnimSlot225(); virtual void OnPlaybackRateChanged(); /* slot 226 (+0x710): called by SetPlaybackRate at 0x6fca5a, empty here; guess: name */ virtual bool IsActivityFinished(); /* slot 227 (+0x718): 0x380990; public Source SDK baseanimating.h */
    virtual void OnSequenceFinished(bool bLooping); /* slot 228 (+0x720): called by server.dll:0x6fb6f0 when m_bNotifyWhenSequenceFinished is set; guess: name */ virtual void AnimSlot229(); virtual void AnimSlot230();
    virtual float GetIdealSpeed(); // slot 231 (+0x738)
    // slots 232..259: RTTI vtable of CBaseAnimating has 260 slots (server.dll vtable walk, work/cal/i9/vtc.py)
    virtual void AnimSlot232(); virtual void AnimSlot233(); virtual void AnimSlot234(); virtual void AnimSlot235(); virtual void OnAnimationChanged(float flAnimTime, int nChangeFlags); /* slot 236 (+0x760): 0x6f52a0; guess: name */ virtual void AnimSlot237(); virtual void AnimSlot238(); virtual void AnimSlot239();
    virtual void HandleAnimEvent(struct animevent_t* pEvent); /* slot 240 (+0x780): 0x7c4f10; public Source SDK baseanimating.h */ virtual void AnimSlot241(); virtual void AnimSlot242(); virtual void AnimSlot243(); virtual void AnimSlot244();
    virtual bool IsViewModel() const; /* src: guess - slot 245 returns true in CBaseViewModel, false in CBaseAnimating */
    virtual bool IsRagdoll(); /* slot 246 (+0x7b0): 0x7c0f92 ignores a collision with a ragdoll; public Source SDK baseanimating.h */ virtual void AnimSlot247();
    virtual bool BecomeRagdollOnClient(const Vector& force, bool bForce = false); /* slot 248 (+0x7c0): 0x6f8700; public Source SDK baseanimating.h; guess: name of the second parameter (goes on although CanBecomeRagdoll, slot 249, says no) */ virtual bool CanBecomeRagdoll(); /* slot 249 (+0x7c8): 0x6f8718; public Source SDK baseanimating.h */ virtual bool IsRemovedAfterRagdoll(); /* slot 250 (+0x7d0): 0x6f8750, 0x6f892c: the entity gives up its physics object and removes itself two seconds later; guess: name */ virtual void ClampRagdollForce(const Vector& vecForceIn, Vector* vecForceOut); /* slot 251 (+0x7d8): 0x6f884e; public Source SDK baseanimating.h */ virtual void AnimSlot252();
    virtual const char* GetParticleEffectName(); // slot 253 (+0x7e8) guess: name from the CEconEntity override user (server.dll:0x6f2df0 precaches the returned particle system name)
    virtual void Ignite(float flFlameLifetime, bool bNPCOnly = true, float flSize = 0.0f, bool bCalledByLevelDesigner = false); /* slot 254 (+0x7f0): 0x6f9690; public Source SDK baseanimating.h */ virtual void AnimSlot255(); virtual void AnimSlot256(); virtual void AnimSlot257(); virtual bool Dissolve(const char* pMaterialName, float flStartTime, bool bNPCOnly, int nDissolveType, Vector vDissolverOrigin, int nMagnitude); /* slot 258 (+0x810): 0x6f9700; public Source SDK baseanimating.h */ virtual void AnimSlot259();

    void BaseAnimatingSpawn(); // server.dll:0x6f2ea0
    void StudioFrameAdvance(); // server.dll:0x6f3670; public Source SDK baseanimating.cpp
    void StudioFrameAdvanceManual(float flInterval); // server.dll:0x6f3ad0; public Source SDK baseanimating.cpp
    void* GetModelPtr();       // server.dll:0x6f31a0

    float GetIdealSpeedWithBonus();                                        // server.dll:0x6f69a0 (26 B)
    float GetGroundSpeed();                                                // server.dll:0x6f6960 (49 B)
    float GetSequenceGroundSpeed(HSequence hSequence);                     // server.dll:0x6f69c0 (219 B); public Source SDK baseanimating.h
    void InputSetBodyGroup(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value); // src: server.dll:0x6f4170 (str "CBaseAnimating::InputSetBodyGroup")
    void InputSetSequence(CBaseEntity* pActivator, CBaseEntity* pCaller, int nOutputID, const CVariant& value);  // server.dll:0x6f4050 (281 B)
    int LookupAttachment(const char* pszAttachmentName);                    // server.dll:0x6f43c0 (242 B); public Source SDK baseanimating.h
    float GetFadeScale() override;                                         // server.dll:0x6f32f0 (56 B), CBaseModelEntity slot 210
    void ResetAnimationController();                                       // server.dll:0x380990 (59 B)
    bool HasAnimGraph();                                                   // server.dll:0x6f50b0 (61 B)
    Vector GetOriginWithZOffset();                                         // server.dll:0x6f8a60 (82 B)
    // Animation-graph parameter setters (ut5; declarations only). Names: script binding strings "SetGraphParameter",
    // "SetGraphParameterBool" / "Int" / "Float" / "Vector" (server.dll). Each wraps the name in a CUtlString and the
    // value in a CAnimVariant (anim_variant.h) and calls the general setter.
    void SetGraphParameter(const CUtlString& sName, const CAnimVariant& value); // server.dll:0x6f5990 (725 B; str "%s: AnimGraph Variable: \"%s\" set to \"%s\"")
    void ScriptSetGraphParameter(const char* pszName, const CVariant& value); // server.dll:0x6f6220 guess: name (script binding "SetGraphParameter")
    void SetGraphParameterBool(const char* pszName, bool bValue);             // server.dll:0x6f6340 (80 B)
    void SetGraphParameterFloat(const char* pszName, float flValue);          // server.dll:0x6f6390 (81 B)
    void SetGraphParameterInt(const char* pszName, int nValue);               // server.dll:0x6f63f0 (80 B)
    void SetGraphParameterVector(const char* pszName, const Vector& vValue);  // server.dll:0x6f6440 (110 B)

    CHitboxComponent m_CHitboxComponent; // +0x638
    // src: SDK networkvar.h CNetworkVectorBase. Init reports a change before replacing the components.
    class NetworkVar_m_vecForce : public Vector {
    public:
        NetworkVar_m_vecForce() {
            x = y = z = 0.0f;
            Init();
        }
        void Init(float x = 0, float y = 0, float z = 0) {
            if (*this != Vector(x, y, z)) {
                NetworkVarStateChanged<CBaseAnimating>(this, offsetof(CBaseAnimating, m_vecForce), {});
                Vector::Init(x, y, z);
            }
        }
    } m_vecForce; // +0x650
    CNetworkVar(int32_t, m_nForceBone); // +0x65c
    CUtlVector<int> m_HandPoses; // +0x660 guess: element type
    bool m_bHasAnimGraphCache; // +0x678
    CNetworkVar(bool, m_bShouldAnimateDuringGameplayPause); // +0x679
    CNetworkVar(bool, m_bAnimGraphUpdateEnabled); // +0x67a
    CNetworkVar(uint8_t, m_nMuzzleFlashParity); // +0x67b
    float m_flDissolveStartTime; // +0x67c
    CEntityOutput m_OnIgnite; // +0x680
    CStatusTagProxy m_StatusTags;
    CAnimTagListenerHelper<IClothSettingsAnimTag> m_ClothSettings;
    CAnimTagListenerHelper<IParticleAnimTag> m_Particles;
    CAudioEventTagListener m_AudioEvents;
    CFootstepLandedTagListener m_Footsteps{nullptr};
    class NetworkVar_m_Easings : public CBaseAnimatingEasings_t {
    public:
        void NetworkStateChanged(uint32_t, int32_t, ChangeAccessorFieldPathIndex_t) override;
    } m_Easings; // +0x768
};
static_assert(offsetof(CBaseAnimating, m_nMuzzleFlashParity) == 0x67b, "CBaseAnimating::m_nMuzzleFlashParity");
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class CBaseAnimatingOverlay : public CBaseAnimating {
public:
    void RemoveLayer(int iLayer, float flKillRate = 0.2f, float flKillDelay = 0.0f); // server.dll:0x6ffbc0; public Source SDK BaseAnimatingOverlay.h
    static datamap_t m_DataMap; // src: server.dll:0x117cba0 (the map the recorded data description of CBaseAnimatingOverlay fills; named by its entity class info)
    virtual void OverlaySlot260(); // slot 260: RTTI vtable of CBaseAnimatingOverlay has 261 slots
};
static_assert(sizeof(CBaseAnimatingOverlay) == 0x7a0, "CBaseAnimatingOverlay size");

#include "local_flex_controller.h"

class CSceneEventInfo {
public:
    CChoreoEvent* m_pEvent;    // +0x00
    CChoreoScene* m_pScene;    // +0x08
    CChoreoActor* m_pActor;    // +0x10
    CBaseHandle m_hSceneEntity; // +0x18
    bool m_bStarted;           // +0x1c
    int32_t m_iLayer;          // +0x20
    int32_t m_iPriority;       // +0x24
    int32_t m_hSequence;       // +0x28
    bool m_bIsGesture;         // +0x2c
    float m_flWeight;          // +0x30
    CBaseHandle m_hTarget;     // +0x34
    bool m_bIsMoving;          // +0x38
    bool m_bHasArrived;        // +0x39
    float m_flInitialYaw;      // +0x3c
    float m_flTargetYaw;       // +0x40
    float m_flFacingYaw;       // +0x44
    int32_t m_nType;           // +0x48
    float m_flNext;            // +0x4c
    bool m_bClientSide;        // +0x50
    bool m_bShouldRemove;      // +0x51
    float UpdateWeight(class CBaseFlex* pActor);
    const void* m_pExpHdr;     // +0x58 public Alien Swarm SDK sceneentity_shared.h; server.dll:0x3afadf
};
static_assert(offsetof(CSceneEventInfo, m_hSceneEntity) == 0x18, "CSceneEventInfo::m_hSceneEntity");
static_assert(offsetof(CSceneEventInfo, m_bShouldRemove) == 0x51, "CSceneEventInfo::m_bShouldRemove");
static_assert(sizeof(CSceneEventInfo) == 0x60, "CSceneEventInfo size");

class CBaseFlex : public CBaseAnimatingOverlay {
public:
    typedef CBaseFlex ThisClass;
    CBaseFlex(); // server.dll:0x7e6de0 (schema class ops 0x43bc40, 0x44e870, 0x44e950)
    void OnRestore() override; // slot 17, server.dll:0x7e73d0; public Source SDK baseflex.h
    // own slots 261..274 (RTTI vtable of CBaseFlex has 275 slots; 232..259 are CBaseAnimating's, 260 CBaseAnimatingOverlay's).
    // The CBaseFlex class description builder server.dll:0x42e380 binds &CBaseFlex::ScriptPlayScene /
    // ScriptGetOldestScene / ScriptGetSceneByIndex as vcall thunks server.dll:0x43486c (+0x860), 0x434878 (+0x870),
    // 0x434848 (+0x878)
    virtual void SetViewtarget(const Vector& viewtarget); /* slot 261 (+0x828): server.dll:0x3aed40; public Source SDK baseflex.h */ virtual void FlexSlot262(); virtual void FlexSlot263();
    virtual bool ProcessSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event); // slot 264 (+0x840): server.dll:0x7e8840; public Source SDK baseflex.h
    virtual bool ClearSceneEvent(CSceneEventInfo* info, bool fastKill, bool canceled); // slot 265 (+0x848): server.dll:0x3af370; public Source SDK baseflex.h
    virtual bool CheckSceneEventCompletion(CSceneEventInfo* info, float currenttime, CChoreoScene* scene, CChoreoEvent* event); // slot 266 (+0x850): public Source SDK baseflex.h
    virtual void FlexSlot267();
    virtual float ScriptPlayScene(const char* pszScene, float flDelay); // slot 268 (+0x860)
    virtual void FlexSlot269();
    virtual HSCRIPT ScriptGetOldestScene();                             // slot 270 (+0x870)
    virtual HSCRIPT ScriptGetSceneByIndex(int index);                   // slot 271 (+0x878)
    virtual void FlexSlot272(); virtual void FlexSlot273(); virtual void FlexSlot274();

    // public Source SDK baseflex.h
    void StartChoreoScene(CChoreoScene* scene);                                    // server.dll:0x3af070
    bool HandleStartSequenceSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event, CChoreoActor* actor); // server.dll:0x7e7770
    bool HandleStartGestureSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event, CChoreoActor* actor);  // server.dll:0x7e7bc0
    bool ProcessGestureSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event);  // server.dll:0x7e9050
    bool ProcessSequenceSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event); // server.dll:0x7e9370
    int GetScenePriority(CChoreoScene* scene);
    bool ProcessFlexSettingSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event); // server.dll:0x3af920
    bool ProcessFlexAnimationSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event);
    bool ProcessFacingSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event);
    bool ProcessMoveToSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event);
    bool ProcessLookAtSceneEvent(CSceneEventInfo* info, CChoreoScene* scene, CChoreoEvent* event);
    bool EnterSceneSequence(CChoreoScene* scene, CChoreoEvent* event, bool bRestart = false);
    void FastRemoveLayer(int iLayer);
    void RemoveLayer(int iLayer, float flKillRate = 0.2f, float flKillDelay = 0.0f);
    void AddFlexAnimation(CSceneEventInfo* info); // server.dll:0x7e8a40
    void SetLayerNoRestore(int iLayer, bool bNoRestore);
    void SetLayerLooping(int iLayer, bool bLooping);
    void SetLayerDuration(int iLayer, float flDuration);
    void SetLayerPlaybackRate(int iLayer, float flPlaybackRate); // server.dll:0x7e9880
    void SetLayerCycle(int iLayer, float flCycle);
    void SetLayerCycle(int iLayer, float flCycle, float flPrevCycle);
    void SetLayerWeight(int iLayer, float flWeight);
    void SetLayerPriority(int iLayer, int iPriority);
    bool CheckSceneEvent(float currenttime, CChoreoScene* scene, CChoreoEvent* event); // inlined into CSceneEntity::CheckEvent; public Source SDK baseflex.h
    void ClearSceneEvents(CChoreoScene* scene, bool canceled);                     // inlined into CSceneEntity::ClearSceneEvents
    void RemoveChoreoScene(CChoreoScene* scene, bool canceled = false);            // inlined into CSceneEntity::OnSceneFinished
    int FlexControllerLocalToGlobal(const flexsettinghdr_t* pSettinghdr, int key); // server.dll:0x3aee90
    void ProcessSceneEvents(); // server.dll:0x7e8690
    const void* FindSceneFile(const char* filename);
    LocalFlexController_t GetNumFlexControllers();
    const char* GetFlexControllerName(LocalFlexController_t iFlexController);
    LocalFlexController_t FindFlexController(const char* szName);
    bool IsSuppressedFlexAnimation(CSceneEventInfo* info); // server.dll:0x7e99c0
    float GetFlexWeight(LocalFlexController_t index);
    void SetFlexWeight(LocalFlexController_t index, float value); // server.dll:0x3af530
    void SetFlexWeight(const struct mstudioflexcontroller_t* pflexcontroller, LocalFlexController_t index, float value);
    void AddFlexSetting(const char* expr, float scale, const flexsettinghdr_t* pSettinghdr, bool newexpression); // server.dll:0x3af1b0
    void EnsureTranslations(const flexsettinghdr_t* pSettinghdr);                  // server.dll:0x3af670

    // src: RTTI CNetworkUtlVectorBase<float, CBaseFlex::NetworkVar_m_flexWeight, -1>; server.dll:0x3af530
    struct NetworkVar_m_flexWeight : CUtlVector<float> {
        // The form of the public SDK macro CNetworkUtlVector, see server_networkutlvector.h
        static void NetworkStateChanged(void* pVar, int nArrayIndex) {
            CBaseFlex* pOuter = reinterpret_cast<CBaseFlex*>(static_cast<char*>(pVar) - offsetof(CBaseFlex, m_flexWeight));
            pOuter->NetworkStateChanged(offsetof(CBaseFlex, m_flexWeight), nArrayIndex, ChangeAccessorFieldPathIndex_t());
        }
        void Set(int index, const float& value) {
            if (memcmp(&(*this)[index], &value, sizeof(value)) != 0) {
                NetworkStateChanged(this, index);
                (*this)[index] = value;
            }
        }
    };
    NetworkVar_m_flexWeight m_flexWeight; // +0x7a0
    CNetworkVar(Vector, m_viewtarget); // +0x7b8
    bool m_blinktoggle; // +0x7c4
    CUtlVector<CSceneEventInfo*> m_SceneEvents; // +0x7c8 Source SDK baseflex.h; read by ScriptGetOldestScene / ScriptGetSceneByIndex
    FlexMap m_LocalToGlobal; // +0x7e0 public Source SDK baseflex.h; the tree as CUtlMap (string 0xe15410)
    CUtlVector<CChoreoScene*> m_ActiveChoreoScenes; // +0x808 public Source SDK baseflex.h; server.dll:0x3af070 adds a scene
    float m_flAllowResponsesEndTime; // +0x820
    float m_flLastFlexAnimationTime; // +0x824
    bool m_bUpdateLayerPriorities; // +0x828 one byte: server.dll:0x943ed0
    class IChoreoAnimNodeInstance* m_pChoreoAnimNode; // +0x830 guess: name; server.dll:0x7e7396
};
static_assert(offsetof(CBaseFlex, m_SceneEvents) == 0x7c8, "CBaseFlex::m_SceneEvents");
static_assert(offsetof(CBaseFlex, m_ActiveChoreoScenes) == 0x808, "CBaseFlex::m_ActiveChoreoScenes");
static_assert(offsetof(CBaseFlex, m_flAllowResponsesEndTime) == 0x820, "CBaseFlex::m_flAllowResponsesEndTime");
static_assert(sizeof(CBaseFlex) == 0x838, "CBaseFlex size");

// ---- Relationship_t (schema server.dll.json: sizeof 0x14) ----
// so6 2026-11-29 (so4's staged typing): defaults = the inline constructor in the schema class ops server.dll:0x427090
// (invalid handle, class 0, faction 0, D_NU, priority 0); op 0 registers the enum "Class_T" for classType.
class ISchemaSystemTypeScope; // schemasystem/schemasystem.h
enum Class_T : int32_t;        // src: schema enum name (str "Class_T")
enum Disposition_t : int32_t { // public SDK ai relationship dispositions
    D_ER = 0,
    D_HT = 1,
    D_FR = 2,
    D_LI = 3,
    D_NU = 4,
};

// src: public Source SDK util_shared.h; server_timers.h has the RTTI and schema sources
class IntervalTimer {
public:
    typedef IntervalTimer ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    IntervalTimer() : m_timestamp(-1.0f) {}

    void Start() { m_timestamp = Now(); } // public Source SDK util_shared.h

    CNetworkVar(float, m_timestamp); // +0x08

private:
    float Now() const {
        CGlobalVarsBase* pGlobals = gpGlobals;
        if (!pGlobals)
            return 0.0f;
        return pGlobals->m_bInSimulation ? pGlobals->m_flCurTime : pGlobals->m_flTimerTime;
    }
};
static_assert(sizeof(IntervalTimer) == 0x10, "IntervalTimer size");

// src: public Source SDK simtimer.h; str "CSimpleSimTimer" (data description server.dll:0x081420)
class CSimpleSimTimer {
public:
    CSimpleSimTimer() : m_next(-1) {}

    // Inline in server_simtimer.h.
    bool Expired() const;
    void Set(float interval);

protected:
    float m_next; // +0x00
};

enum { TEAM_INVALID = -1, MAX_DAMAGE_TEAMS = 4 }; // public Source SDK shareddefs.h, basecombatcharacter.h

struct DamageHistory { // public Source SDK CBaseCombatCharacter::DamageHistory
    int team;               // +0x00 which team hurt us (TEAM_INVALID if slot unused)
    IntervalTimer interval; // +0x08 how long has it been
};
static_assert(sizeof(DamageHistory) == 0x18, "DamageHistory size");

struct Relationship_t {
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into the class ops 0x427090 (op 0)

    CBaseHandle entity;                          // +0x00 (schema CHandle; default invalid)
    Class_T classType = static_cast<Class_T>(0); // +0x04
    int32_t faction = 0;                         // +0x08
    Disposition_t disposition = D_NU;            // +0x0c (server.dll:0x7bfa60)
    int32_t priority = 0;                        // +0x10
};
static_assert(sizeof(Relationship_t) == 0x14, "Relationship_t size");

// ---- CBaseCombatCharacter (schema server.dll.json: sizeof 0xa38, 31 fields) ----
// src: guess - server.dll:0x7c2930 and 0x7c29a0 invalidate an area from a different mesh.
class CNavArea;
class CNavMesh;
extern CNavMesh* g_pTheNavMesh; // server.dll:0x1259f68

struct CNavAreaReference
{
    CNavArea* area;
    CNavMesh* mesh;

    operator CNavArea*() const
    {
        return mesh != g_pTheNavMesh ? nullptr : area;
    }
};

class CBaseCombatCharacter : public CBaseFlex {
public:
    typedef CBaseCombatCharacter ThisClass;
    ~CBaseCombatCharacter(); // src: server.dll:0x7ba4f0; public Source SDK basecombatcharacter.cpp
    static datamap_t m_DataMap; // src: server.dll:0x118d3c0 (the map the recorded data description of CBaseCombatCharacter fills; named by its entity class info)
    void InputKilledNPC(inputdata_t& inputdata); // server.dll:0x7c1a80 (str "InputKilledNPC" / "KilledNPC" in the class data description; Source SDK basecombatcharacter.cpp)
    // own vtable slots start at 275 (261..274 are CBaseFlex's, see there)
    int Restore(class IRestore& restore) override; // slot 15, server.dll:0x7ba9e0
    void RemoveAllWeapons();                       // server.dll:0x7beca0; public Source SDK basecombatcharacter.cpp
    static void ResetVisibilityCache(CBaseCombatCharacter* pBCC = nullptr); // server.dll:0x7b9c40; public Source SDK basecombatcharacter.cpp
    virtual const struct impactdamagetable_t& GetPhysicsImpactDamageTable(); // slot 275 (+0x898): 0x7c102a; public Source SDK basecombatcharacter.h
    void VPhysicsShadowCollision(int index, struct gamevcollisionevent_t* pEvent) override; // slot 60, server.dll:0x7c0e90
    void VPhysicsCollision(int index, struct gamevcollisionevent_t* pEvent) override;       // slot 61, server.dll:0x7c0e40 (72 B)
    float CalculatePhysicsStressDamage(struct vphysics_objectstress_t* pStressOut, class IPhysicsObjectBody* pPhysics); // inline in 0x7c0be0; public Source SDK basecombatcharacter.cpp
    void ApplyStressDamage(class IPhysicsObjectBody* pPhysics, bool bRequireLargeObject);  // server.dll:0x7c0be0; public Source SDK basecombatcharacter.cpp
    virtual bool FVisibleUncached(CBaseEntity* pEntity, uint64_t traceMask, CBaseEntity** ppBlocker); // slot 276 (+0x8a0): 0x7b9c30; guess: name; FVisible calls it with its own arguments where the public SDK calls BaseClass::FVisible
    virtual void CCSlot277();

    // src: script binding names in the class description builder server.dll:0x4275e0 (#func strings)
    Vector ScriptWeapon_ShootPosition(int nHand, int nMuzzle); // server.dll:0x437000
    ScriptVariant_t ScriptGetEquippedWeapons();                // server.dll:0x7bee40 (stored return type FIELD_VARIANT)
    int WeaponCount();                                         // server.dll:0x436ff0
    int GetFaction();                                          // server.dll:0x436fe0
    // src: public Source SDK basecombatcharacter.h, the default relationship tables
    static void AllocateDefaultRelationships();        // server.dll:0x7c0370
    static void SetDefaultRelationship(Class_T nClass, Class_T nClassTarget, Disposition_t nDisposition, int nPriority); // inlined into 0x7c0370
    static void AllocateDefaultFactionRelationships(); // server.dll:0x7c04f0
    static void SetDefaultFactionRelationship(int nFaction, int nFactionTarget, Disposition_t nDisposition, int nPriority); // inlined into 0x7c04f0
    static Relationship_t** m_DefaultRelationship; // server.dll:0x12b4088
    static Relationship_t** m_FactionRelationship; // server.dll:0x12b4080
    static CUtlVector<CUtlVector<CHandle<CBaseCombatCharacter> > > m_aFactions; // server.dll:0x127bef8
    virtual bool FInViewConePoint(const Vector& vecSpot); // slot 278 (+0x8b0)
    virtual bool FInViewCone(CBaseEntity* pEntity); /* slot 279 (+0x8b8): server.dll:0x7c4790, caller 0x7057c0; public Source SDK basecombatcharacter.h */ virtual void CCSlot280();
    virtual bool FInAimConePoint(const Vector& vecSpot);  // slot 281 (+0x8c8)
    virtual void CCSlot282(); virtual void CCSlot283(); virtual void CCSlot284(); virtual void CCSlot285(); virtual void CCSlot286();
    virtual Vector EyeDirection3D(); // slot 287 (+0x8f8)
    virtual Vector BodyDirection3D(); // slot 288 (+0x900)
    virtual Vector HeadDirection3D(); // slot 289 (+0x908)
    virtual Vector EyeDirection2D(); // slot 290 (+0x910)
    virtual Vector BodyDirection2D(); // slot 291 (+0x918)
    virtual void CCSlot292();
    // MSVC gives the overloads of one name their slots in reverse order of declaration (public Source SDK basecombatcharacter.h).
    virtual bool IsHiddenByFog(const Vector& target); // slot 295 (+0x938)
    virtual bool IsHiddenByFog(CBaseEntity* target);  // slot 294 (+0x930): 0x7c20f0
    virtual bool IsHiddenByFog(float range);          // slot 293 (+0x928): 0x7c2190
    virtual float GetFogObscuredRatio(const Vector& target); // slot 298 (+0x950): 0x7c21b0
    virtual float GetFogObscuredRatio(CBaseEntity* target);  // slot 297 (+0x948)
    virtual float GetFogObscuredRatio(float range);          // slot 296 (+0x940): 0x7c22d0
    virtual void GetFogParams(CServerFogParams* pFogOut); // slot 299 (+0x958)
    virtual bool IsLookingTowards(CBaseEntity* target, float cosTolerance);   // slot 301 (+0x968): 0x7c3e00
    virtual bool IsLookingTowards(const Vector& target, float cosTolerance);  // slot 300 (+0x960): 0x7c3eb0
    virtual bool IsInFieldOfView(CBaseEntity* entity); // slot 303 (+0x978): 0x7c3f80
    virtual bool IsInFieldOfView(const Vector& pos);   // slot 302 (+0x970): 0x7c4180
    virtual void CCSlot304();
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 96, server.dll:0x7bf3b0 (473 B); public Source SDK CBaseCombatCharacter::OnTakeDamage
    virtual bool FVisiblePoint(const Vector& vecTarget, int traceMask, CBaseEntity* pTargetEnt); // slot 305 (+0x988)
    virtual bool FVisible(CBaseEntity* pEntity, int traceMask); // slot 306 (+0x990): server.dll:0x7c41f0, public Source SDK basecombatcharacter.h
    // Below slot 306: MSVC keeps overloads together at the first declaration, so before FVisiblePoint it would swap 305 and 306.
    bool FVisible(CBaseEntity* pEntity, uint64_t traceMask, CBaseEntity** ppBlocker) override; // slot 188, server.dll:0x7b98f0 (830 B)
    virtual void CCSlot307(); virtual void CCSlot308(); virtual void CCSlot309(); virtual void CCSlot310(); virtual void CCSlot311(); virtual void CCSlot312();
    int GetAmmoCount(int iAmmoIndex) const;     // public Source SDK basecombatcharacter.cpp; inline in server_combat_weapon.h
    CBaseCombatWeapon* GetActiveWeapon() const; // public Source SDK basecombatcharacter.h; inline in server_entity_handle_lookup.h
    virtual int GiveAmmo(int nCount, int nAmmoIndex, bool bSuppressSound); /* slot 313 (+0x9c8): 0x7c0ab0 */ virtual void RemoveAmmo(int nCount, int nAmmoIndex); /* slot 314 (+0x9d0): 0x7c3500; public Source SDK basecombatcharacter.cpp */ virtual int NPC_TranslateActivity(int nBaseActivity); /* slot 315 (+0x9d8): 0xc8d40 returns its argument; Weapon_CanUse 0x7beb71; public Source SDK basecombatcharacter.h (Activity there) */ virtual void CCSlot316(); virtual void CCSlot317(); virtual void CCSlot318(); virtual CBaseCombatWeapon* Weapon_OwnsThisType(const char* pszWeapon, int iSubType); /* slot 319 (+0x9f8): 0x7c35c0; public Source SDK basecombatcharacter.cpp */ virtual CBaseCombatWeapon* Weapon_GetSlot(int slot) const; /* slot 320 (+0xa00): 0x7c3380; public Source SDK basecombatcharacter.cpp */
    virtual int Weapon_FindIndexOfType(const char* pszWeapon, int iSubType); /* slot 321 (+0xa08): 0x7c3740, the m_hMyWeapons index of the same search, -1 when absent; guess: name */ virtual bool Weapon_CanUse(CBaseCombatWeapon* pWeapon); /* slot 322 (+0xa10): 0x7beb20; public Source SDK basecombatcharacter.h */ virtual void Weapon_Equip(CBaseCombatWeapon* pWeapon); /* slot 323 (+0xa18): 0x7be260; public Source SDK basecombatcharacter.h */
    // slots 324..326: public Source SDK basecombatcharacter.h order and bodies
    virtual bool Weapon_EquipAmmoOnly(CBaseCombatWeapon* pWeapon); // slot 324 (+0xa20): 0x7be8e0
    virtual void Weapon_Drop(CBaseCombatWeapon* pWeapon, const Vector* pvecTarget, const Vector* pVelocity); // slot 325 (+0xa28): 0x7bd940, CBasePlayer 0x8f05a0
    virtual bool Weapon_Switch(CBaseCombatWeapon* pWeapon, int nViewModelIndex); // slot 326 (+0xa30): 0x7c2ff0, CBasePlayer 0x7ebfe0
    virtual Vector Weapon_ShootPosition(int nArg1 = 0, int nArg2 = 0, int nHand = 0, int nMuzzle = 0); /* slot 327 (+0xa38): 0x7c0920; public Source SDK basecombatcharacter.h; ScriptWeapon_ShootPosition 0x437000 and GetAutoaimVectorParams 0x8ef240 pass 4 ints */ virtual QAngle Weapon_ShootAngles(int nHand = 0); /* slot 328 (+0xa40): 0x3808c0; guess: name */
    virtual bool Weapon_CanSwitchTo(CBaseCombatWeapon* pWeapon); /* slot 329 (+0xa48): 0x7c31f0; public Source SDK basecombatcharacter.cpp */ virtual void CCSlot330(); virtual void CCSlot331(); virtual bool RemovePlayerItem(CBaseCombatWeapon* pItem); /* slot 332 (+0xa60): CBasePlayer 0x8ee660; public Source SDK player.h */ virtual void CCSlot333(); virtual int OnTakeDamage_Alive(const CTakeDamageInfo& info); /* slot 334 (+0xa70): 0x7bf590; public Source SDK basecombatcharacter.h */ virtual int OnTakeDamage_Dying(const CTakeDamageInfo& info); /* slot 335 (+0xa78): the LIFE_DYING case of 0x7bf3b0; public Source SDK basecombatcharacter.h */ virtual int OnTakeDamage_Dead(const CTakeDamageInfo& info); /* slot 336 (+0xa80): 0x7bf780, the LIFE_DEAD case of 0x7bf3b0; public Source SDK basecombatcharacter.h */
    virtual void CCSlot337(); virtual void CCSlot338(); virtual void CCSlot339(); virtual void CCSlot340(); virtual void CCSlot341(); virtual void CCSlot342(); virtual Vector CalcDamageForceVector(const CTakeDamageInfo& info); /* slot 343 (+0xab8): 0x7bc8b0; public Source SDK basecombatcharacter.h */ virtual int GetDeathActivity(); /* slot 344 (+0xac0): 0x7bac00; SetAnimation 0x8e2284; public Source SDK basecombatcharacter.h (Activity there) */
    virtual bool CorpseGib(const CTakeDamageInfo& info); /* slot 345 (+0xac8): 0x7bc881; public Source SDK basecombatcharacter.h */ virtual void CorpseFade(); /* slot 346 (+0xad0): 0x7bc838; public Source SDK basecombatcharacter.h */ virtual bool HasHumanGibs(); /* slot 347 (+0xad8): Event_Gibbed 0x7bc65a (str "violence_hgibs"); public Source SDK basecombatcharacter.h */ virtual bool HasAlienGibs(); /* slot 348 (+0xae0): Event_Gibbed 0x7bc673 (str "violence_agibs"); public Source SDK basecombatcharacter.h */ virtual bool ShouldGib(const CTakeDamageInfo& info); /* slot 349 (+0xae8): 0x7bf3b0 asks it before CorpseGib; public Source SDK basecombatcharacter.h */ virtual void CCSlot350(); virtual void CCSlot351(); virtual void OnKilledNPC(CBaseCombatCharacter* pKilled); /* slot 352 (+0xb00): Source SDK basecombatcharacter.h; InputKilledNPC server.dll:0x7c1a80 tail-jumps to it */
    virtual bool Event_Gibbed(const CTakeDamageInfo& info); /* slot 353 (+0xb08): 0x7bc630 (ends in slot 345 CorpseGib); public Source SDK basecombatcharacter.h */ virtual void Event_Dying(); /* slot 354 (+0xb10): empty here, CBasePlayer 0x8e1fc0; 0x7bf3b0 and CommitSuicide 0x8eac75 call it without arguments; public Source SDK basecombatcharacter.h */ virtual void CCSlot355(); virtual void CCSlot356();
    // MSVC places overloaded virtuals in reverse order of declaration (public Source SDK basecombatcharacter.h).
    virtual CBaseEntity* CheckTraceHullAttack(float flDist, const Vector& mins, const Vector& maxs, float flDamage, int iDmgType, float forceScale = 1.0f, bool bDamageAnyNPC = false, CUtlVector<CBaseEntity*>* pHitEntities = nullptr, bool bUnknown = false); // slot 358 (+0xb30): server.dll:0x7bc480
    virtual CBaseEntity* CheckTraceHullAttack(const Vector& vStart, const Vector& vEnd, const Vector& mins, const Vector& maxs, float flDamage, int iDmgType, float flForceScale = 1.0f, bool bDamageAnyNPC = false, CUtlVector<CBaseEntity*>* pHitEntities = nullptr, bool bUnknown = false); // slot 357 (+0xb28): server.dll:0x7bbd50
    virtual void CCSlot359(); virtual void CCSlot360();
    virtual void CCSlot361(); virtual void CCSlot362();
    virtual bool IsInAVehicle();           // slot 363 (+0xb58)
    // Overloads take their slots in reverse order of declaration; CBasePlayer has one body (0x3806f0) for both.
    virtual IPlayerVehicle* GetVehicle() const; // slot 365 (+0xb68)
    virtual IPlayerVehicle* GetVehicle();       // slot 364 (+0xb60)
    virtual void CCSlot366(); virtual void CCSlot367(); virtual int CalcWeaponProficiency(CBaseCombatWeapon* pWeapon); /* slot 368 (+0xb80): Weapon_Equip 0x7be8b7 stores the result in m_CurrentWeaponProficiency; public Source SDK basecombatcharacter.h (WeaponProficiency_t there) */
    virtual void CCSlot369(); virtual void CCSlot370();
    virtual void DoMuzzleFlash(); // slot 371 (+0xb98): server.dll:0x7c1c00; public Source SDK basecombatcharacter.cpp
    virtual void AddEntityRelationship(CBaseEntity* pEntity, Disposition_t nDisposition, int nPriority); /* slot 372 (+0xba0): 0x7bfc60; public Source SDK basecombatcharacter.h */
    virtual bool RemoveEntityRelationship(CBaseEntity* pEntity); // slot 373 (+0xba8): 0x7bfed0; public Source SDK basecombatcharacter.cpp
    virtual void CCSlot374(); virtual void AddClassRelationship(Class_T nClass, Disposition_t nDisposition, int nPriority); /* slot 375 (+0xbb8): 0x7bffd0; public Source SDK basecombatcharacter.h */ virtual void ChangeFaction(int nNewFaction); /* slot 376 (+0xbc0): 0x7c01d0; public Source SDK basecombatcharacter.h */
    virtual void OnChangeActiveWeapon(CBaseCombatWeapon* pOldWeapon, CBaseCombatWeapon* pNewWeapon); /* slot 377 (+0xbc8): Weapon_Equip 0x7be800; public Source SDK basecombatcharacter.h */ virtual void CCSlot378(); virtual void CCSlot379(); virtual void CCSlot380();
    virtual void ClearVehicleState(); // slot 381 (+0xbe8)
    virtual void ClearLastKnownArea(); /* slot 382 (+0xbf0): 0x7c2930; Spawn 0x7ba95d; public Source SDK basecombatcharacter.h */ virtual void CCSlot383();
    virtual void NotifyVehicleLeave(void* pUnused, IPlayerVehicle* pVeh); // slot 384 (+0xc00)
    virtual void OnNavAreasRemoved(int count, CNavArea** areas); // slot 385 (+0xc08), server.dll:0x7c29a0; guess: name

    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x7ba7c0 (531 B); public Source SDK basecombatcharacter.cpp
    void BaseCombatCharacterBecomeRagdoll(const CTakeDamageInfo& info, bool bForce); // server.dll:0x7c0be0

    bool m_bForceServerRagdoll; // +0x838
    bool m_bPreventWeaponPickup; // +0x839
    bool m_bApplyStressDamage; // +0x83a
    CNetworkVar(float, m_flNextAttack); // +0x83c
    uint32_t m_eHull; // +0x840
    uint32_t m_navHullCategory; // +0x844
    int32_t m_bloodColor; // +0x848
    float m_flFieldOfView; // +0x84c
    Vector m_HackedGunPos; // +0x850
    CUtlSymbolLarge m_RelationshipString; // +0x860
    float m_impactEnergyScale; // +0x868
    int32_t m_LastHitGroup; // +0x86c
    float m_flDamageAccumulator; // +0x870
    int32_t m_iDamageCount; // +0x874
    int32_t m_CurrentWeaponProficiency; // +0x878 (WeaponProficiency_t)
    CUtlVector<Relationship_t> m_Relationship; // +0x880 (schema Relationship_t; inline AddToTail stores in server.dll:0x7bfa60)
    int32_t m_nFaction; // +0x898
    CUtlVector<CHandle<CBaseEntity>> m_hTriggerFogList; // +0x8a0 (datadesc 0x7b83d0: CUtlVector<CHandle<CBaseEntity>>; guess: elements are CFogTrigger handles)
    CBaseHandle m_hLastFogTrigger; // +0x8b8
    int32_t m_iAmmo[32]; // +0x8bc (datadesc 0x7b83d0: 32 x 4 B)
    CUtlVector<CHandle<CBaseCombatWeapon>> m_hMyWeapons; // +0x940 (24 B)
    CHandle<CBaseCombatWeapon> m_hActiveWeapon; // +0x958 (datadesc: EHANDLE, 4 B)
    IntervalTimer m_aliveTimer; // +0x960
    uint32_t m_hasBeenInjured; // +0x970 (datadesc: 4 B)
    DamageHistory m_damageHistory[MAX_DAMAGE_TEAMS]; // +0x978
    uint8_t m_aUnk9d8[0x10]; // +0x9d8 // RULE-EXCEPTION: filler-member, not in the schema, no reader found
    union {
        CNavAreaReference m_lastKnownArea; // +0x9e8
        // Keep the previous field names used by 0x380240_CBasePlayer.cpp.
        struct {
            IPlayerVehicle* m_pVehicle;
            void* m_pVehicleToken;
        };
    };
    int32_t m_registeredNavTeam; // +0x9f8
    int32_t m_navMeshID; // +0x9fc
    uint8_t m_footstepTimer[16]; // +0xa00
    int32_t m_spawnID; // +0xa10
    Vector m_vecSpawnOrigin; // +0xa14
    uint8_t m_hMyWearables[24]; // +0xa20
};
static_assert(offsetof(CBaseCombatCharacter, m_impactEnergyScale) == 0x868, "m_impactEnergyScale");
static_assert(offsetof(CBaseCombatCharacter, m_CurrentWeaponProficiency) == 0x878, "m_CurrentWeaponProficiency");
static_assert(offsetof(CBaseCombatCharacter, m_hMyWeapons) == 0x940, "m_hMyWeapons");
static_assert(offsetof(CBaseCombatCharacter, m_Relationship) == 0x880, "m_Relationship");
static_assert(offsetof(CBaseCombatCharacter, m_iAmmo) == 0x8bc, "m_iAmmo");
static_assert(offsetof(CBaseCombatCharacter, m_hActiveWeapon) == 0x958, "m_hActiveWeapon");
static_assert(offsetof(CBaseCombatCharacter, m_pVehicle) == 0x9e8, "m_pVehicle");
static_assert(sizeof(CBaseCombatCharacter) == 0xa38, "CBaseCombatCharacter size");

// ---- CBasePlayer (schema server.dll.json: sizeof 0x1510, 177 fields) ----
// ---- CPlayerLocalData (schema server.dll.json: sizeof 0x228, 26 fields; embedded in CBasePlayer at +0xa40) ----
class CSkyCamera;
class CTonemapController2;

class CPlayerLocalData {
public:
    typedef CPlayerLocalData ThisClass;
    virtual void LocalSlot0(); // guess: slot 0 of the embedded-struct vtable (nobody calls it)
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (+0x08): called with (field offset, -1, 0xffff) by server.dll:0x3803f0 / 0x380430

    uint8_t m_NetworkVar_PathIndex[16]; // +0x008
    uint8_t m_chAreaBits[32]; // +0x018
    uint8_t m_chAreaPortalBits[24]; // +0x038
    int32_t m_nStepside; // +0x050
    int32_t m_nOldButtons; // +0x054
    uint32_t m_iHideHUD; // +0x058
    float m_flFOVRate; // +0x05c
    Vector m_vecOverViewpoint; // +0x060
    bool m_bDucked; // +0x06c
    bool m_bDucking; // +0x06d
    bool m_bInDuckJump; // +0x06e
    uint32_t m_nDuckTimeMsecs; // +0x070
    uint32_t m_nDuckJumpTimeMsecs; // +0x074
    uint32_t m_nJumpTimeMsecs; // +0x078
    float m_flFallVelocity; // +0x07c
    CSkyCamera* m_pOldSkyCamera; // +0x080 guess: not in the schema; public SDK 2013 playerlocaldata.h has this pointer between m_flFallVelocity and m_vecPunchAngle
    QAngle m_vecPunchAngle; // +0x088
    QAngle m_vecPunchAngleVel; // +0x094
    bool m_bDrawViewmodel; // +0x0a0
    bool m_bWearingSuit; // +0x0a1
    bool m_bPoisoned; // +0x0a2
    float m_flStepSize; // +0x0a4 (StepMove server.dll:0x8538e0 reads it with movss)
    bool m_bAllowAutoMovement; // +0x0a8
    bool m_bSlowMovement; // +0x0a9
    CNetworkVar(bool, m_bAutoAimTarget); // +0x0aa
    alignas(8) uint8_t m_skybox3d[136]; // +0x0b0 (sky3dparams_t, sky_camera_g13.h; starts with a vtable pointer)
    audioparams_t m_audio; // +0x138
    alignas(8) uint8_t m_PostProcessingVolumes[24]; // +0x1b0 (networked vector of handles)
    fogparams_t m_fog; // +0x1c8
};
static_assert(sizeof(CPlayerLocalData) == 0x228, "CPlayerLocalData size");
static_assert(offsetof(CPlayerLocalData, m_pOldSkyCamera) == 0x80, "CPlayerLocalData::m_pOldSkyCamera");
static_assert(offsetof(CPlayerLocalData, m_bWearingSuit) == 0xa1, "CPlayerLocalData::m_bWearingSuit");
static_assert(offsetof(CPlayerLocalData, m_flStepSize) == 0xa4, "CPlayerLocalData::m_flStepSize");
static_assert(offsetof(CPlayerLocalData, m_skybox3d) == 0xb0, "CPlayerLocalData::m_skybox3d");
static_assert(offsetof(CPlayerLocalData, m_audio) == 0x138, "CPlayerLocalData::m_audio");
static_assert(offsetof(CPlayerLocalData, m_fog) == 0x1c8, "CPlayerLocalData::m_fog");

class CHintSystem;              // src: public SDK hintsystem.h
class IPhysicsPlayerController; // src: public SDK vphysics_interface.h
class IPhysicsObject;           // src: public SDK vphysics_interface.h
struct surfacedata_t;           // src: public SDK decals / surface props
template <int NUM_BITS> class CFixedBitVec; // src: tier1/bitvec_fixed.h

class CBasePlayer : public CBaseCombatCharacter {
public:
    typedef CBasePlayer ThisClass;
    // src: script binding names in the class description builder server.dll:0x442f30 (#func strings); return and
    //      parameter types from the stored field types (0x1f = HSCRIPT, 0x1d = no deducer: an enum)
    HSCRIPT ScriptGetHMDAvatar();                         // server.dll:0x8df6b0 (150 B): script instance of m_hPropHMDAvatar's entity
    int Save(ISaveFull& save) override; // slot 14, server.dll:0x8ea4f0
    int Restore(class IRestore& restore) override; // slot 15, server.dll:0x8ea5b0
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x8dfc20; public Source SDK player.cpp
    void Event_Killed(const CTakeDamageInfo& info) override; // slot 98, server.dll:0x8e1c10; public Source SDK player.cpp
    bool SetFOV(CBaseEntity* pRequester, int FOV, float zoomRate = 0.0f, int iZoomStart = 0); // server.dll:0x7ee930; public Source SDK player_shared.cpp
    bool RemovePlayerItem(CBaseCombatWeapon* pItem) override; // slot 332 (+0xa60): server.dll:0x8ee660; public Source SDK player.cpp
    void DoImpactEffect(const CGameTrace& tr, int nDamageType, const CTakeDamageInfo* pInfo, bool bUnk) override; // slot 137, server.dll:0x8f2910
    bool TraceAttack(const CTakeDamageInfo& info, const Vector& vecDir, class CGameTrace* ptr) override; // slot 142, server.dll:0x8dff10
    void MakeTracer(const Vector& vecTracerSrc, const CGameTrace& tr, int iTracerType) override; // slot 138, server.dll:0x7ee2f0
    bool Weapon_Switch(CBaseCombatWeapon* pWeapon, int nViewModelIndex) override; // slot 326, server.dll:0x7ebfe0
    void PhysicsSimulate() override; // slot 125, server.dll:0x8e58c0; profiler scope "CBasePlayer::PhysicsSimulate"
    void AdjustPlayerTimeBase(const CUtlLinkedList<CUserCmd, int>& commands); // server.dll:0x8e55b0; public Source SDK player.cpp, here with the list
    void UpdateVPhysicsPosition(const Vector& position, const Vector& velocity, float secondsToArrival); // server.dll:0x8e8870; public Source SDK player.cpp
    void SendSnapAngle(); // server.dll:0x8f4c60; guess: name
    void DoMuzzleFlash() override; // slot 371, server.dll:0x7ee120
    Vector BodyTarget(const Vector& posSrc, bool bNoisy) override; // slot 177 (+0x588), server.dll:0x8ee7b0
    Vector EyePosition() override;         // slot 172, server.dll:0x7eb170 (416 B)
    const QAngle& EyeAngles() override;    // slot 173, server.dll:0x7eafd0 (385 B)
    const QAngle& LocalEyeAngles() override; // slot 174, server.dll:0x7eb160
    int TakeHealth(float flHealth, int bitsDamageType) override; // slot 97, server.dll:0x8dfae0
    void CheckTimeBasedDamage(); // server.dll:0x8e66c0; public Source SDK player.h
    void InputSetHealth(inputdata_t& inputdata); // server.dll:0x8f29f0; public Source SDK player.cpp
    void CacheVehicleView();               // public Source SDK player.cpp; inlined into EyePosition
    bool SyncSplitScreenTeam(); // server.dll:0x8f4b40 guess: name; true when the player was moved to the team of its split screen owner
    void EyeVectors(Vector* pForward, Vector* pRight = nullptr, Vector* pUp = nullptr); // public Source SDK player.cpp; inlined at server.dll:0x89df73
    void Weapon_Drop(CBaseCombatWeapon* pWeapon, const Vector* pvecTarget, const Vector* pVelocity) override; // slot 325, server.dll:0x8f05a0
    HSCRIPT ScriptGetHMDAnchor();                         // server.dll:0x8df750
    bool ScriptIsVRControllerButtonPressed(int nButton);  // server.dll:0x8df850
    bool ScriptIsVRDashboardShowing();                    // server.dll:0x8df870
    VRControllerType_t GetVRControllerType();             // server.dll:0x8df8c0 guess: enum name (field type stays unknown)
    Vector ScriptGetPlayArea(int nPoint);                 // server.dll:0x8df8e0
    bool ScriptAreChaperoneBoundsVisible();               // server.dll:0x8dfa80
    bool ScriptIsUsePressed();                            // server.dll:0x8df8d0
    int FragCount() const { return m_iFrags; }            // public Source SDK player.h
    int ScriptGetUserID();                                // server.dll:0x3805e0
    bool ScriptIsPlayerNoclipping();                      // server.dll:0x4458d0
    virtual void PSlot386(); virtual void CreateViewModel(int iViewModel = 0); /* slot 387 (+0xc18): 0x8ddae0; public Source SDK player.h */ virtual void SetupVisibility(CBaseEntity* pViewEntity, struct vis_info_t* pVisInfo); /* slot 388 (+0xc20): 0x8df0e0; public Source SDK player.h */ virtual void PSlot389(); virtual bool IsRemovedOnDisconnect(); /* slot 390 (+0xc30): ClientDisconnect 0x84ee97, 0x84f181; guess: name */ virtual bool WantsLagCompensationOnEntity(CBaseEntity* pEntity, const CUserCmd* pCmd, const CFixedBitVec<16384>* pEntityTransmitBits) const; /* slot 391 (+0xc38): 0x8df4a0; public Source SDK player.h */
    virtual void OnPlayerStateReset(const CEntityKeyValues* pKeyValues); // slot 392 (+0xc40)
    virtual void PSlot393(); virtual void PSlot394(); virtual void PSlot395();
    virtual void ShowViewPortPanel(const char* pszName, bool bShow = true, KeyValues* pData = nullptr); // slot 396 (+0xc60) server.dll:0x8e2be0: public Source SDK player.h; CGameRules::GoToIntermission 0x89b090 passes "scores"
    virtual void PlayerDeathThink(); /* slot 397 (+0xc68): 0x8e2f70; public Source SDK player.h */ virtual void PSlot398(); virtual void PSlot399();
    virtual bool CanJump(); // slot 400 (+0xc80) server.dll:0x951f0 returns true; tested by CheckJumpButton 0x8555ce // guess: name
    virtual void PSlot401(); virtual void PSlot402(); virtual void PSlot403(); virtual void PSlot404(); virtual void DamageEffect(float flDamage, int fDamageType); /* slot 405 (+0xca8): 0x8e01d0; public Source SDK player.h */ virtual void PSlot406(); virtual void PSlot407(); virtual void PSlot408();
    virtual void PSlot409(); virtual void PSlot410(); virtual void PSlot411(); virtual void PSlot412();
    virtual bool IsFakeClient(); // slot 413 (+0xce8): public Source SDK player.h; tested at CServerAchievementManager::OnPlayerConnected (server.dll:0x997c0); 0x380230 tests FL_FAKECLIENT (1 << 8)
    virtual void PSlot414();
    virtual int GetConnectionState(); // slot 415 (+0xcf8)
    virtual const Vector GetPlayerMins() const; // slot 416 (+0xd00) server.dll:0x7eb310; Source SDK CBasePlayer::GetPlayerMins
    virtual const Vector GetPlayerMaxs() const; // slot 417 (+0xd08) server.dll:0x7eb400; Source SDK CBasePlayer::GetPlayerMaxs
    virtual void PSlot418(); virtual void ViewPunch(const QAngle& angleOffset); /* slot 419 (+0xd18): called by 0x8e01d0; public Source SDK player.h */ virtual void PSlot420(); virtual float CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed); /* slot 421 (+0xd28): CalcPlayerView 0x7edffe; public Source SDK player.h */ virtual void PackDeadPlayerItems(); /* slot 422 (+0xd30): 0x8e1520; public Source SDK player.h */
    virtual void RemoveAllItems(bool bRemoveSuit); // slot 423 (+0xd38)
    virtual void PSlot424();
    virtual void PSlot425(); virtual void Weapon_SetLast(CBaseCombatWeapon* pWeapon); /* slot 426 (+0xd50): 0x7ebe90 */ virtual bool Weapon_ShouldSetLast(CBaseCombatWeapon* pOldWeapon, CBaseCombatWeapon* pNewWeapon); /* slot 427 (+0xd58); public Source SDK player.h */ virtual bool Weapon_ShouldSelectItem(CBaseCombatWeapon* pWeapon); /* slot 428 (+0xd60): 0x7ec320; public Source SDK player.cpp */ virtual void PSlot429(); virtual void PSlot430(); virtual void PSlot431();
    virtual void UpdateClientData(); // slot 432 (+0xd80)
    virtual void RumbleEffect(unsigned char index, unsigned char rumbleData, unsigned char rumbleFlags); // slot 433 (+0xd88): public Source SDK player.h, declared after UpdateClientData; PlayerRoughLandingEffects 0x859b23 passes 18, 0, 0
    virtual void PSlot434(); virtual surfacedata_t* GetLadderSurface(const Vector& origin); /* slot 435 (+0xd98): 0x7eb5b0; UpdateStepSound 0x7eb773; public Source SDK player.h */ virtual void PSlot436(); virtual void PSlot437(); virtual int FlashlightIsOn(); /* slot 438 (+0xdb0) */ virtual bool FlashlightTurnOn(bool playSound); /* slot 439 (+0xdb8) */ virtual void FlashlightTurnOff(bool playSound); /* slot 440 (+0xdc0): these three by Event_Killed 0x8e1f08; public Source SDK player.h; guess: the parameter names */
    virtual void PSlot441();
    virtual void UpdatePlayerSound(); // slot 442 (+0xdd0) server.dll:0x8e69d0, public SDK name
    virtual void UpdateStepSound(surfacedata_t* psurface, const Vector& vecOrigin, const Vector& vecVelocity); // slot 443 (+0xdd8) server.dll:0x7eb5e0, public SDK name
    virtual void PlayStepSound(const Vector& vecOrigin, surfacedata_t* psurface, float fvol, bool force); // slot 444 (+0xde0) server.dll:0x7eb900, public SDK name
    virtual void GetStepSoundVelocities(float* velwalk, float* velrun); /* slot 445 (+0xde8): 0x7ebd00; UpdateStepSound 0x7eb6d0; public Source SDK player.h */ virtual void SetStepSoundTime(int iStepSoundTime, bool bWalking); /* slot 446 (+0xdf0): 0x7ebd50; UpdateStepSound 0x7eb793; public Source SDK player.h (stepsoundtimes_t there) */ virtual void DeathSound(const CTakeDamageInfo& info); /* slot 447 (+0xdf8): Event_Dying 0x8e20a1; public Source SDK player.h */ virtual CBaseEntity* GetSoundscapeListener(); /* slot 448 (+0xe00): public Source SDK player.h; CEnvSoundscape::DrawDebugGeometryOverlays 0x95ec64 */
    virtual void PSlot449();
    virtual void SetAnimation(int animation); // src: guess - player animation, slot 450 (+0xe10) via server.dll:0x897930
    virtual void PSlot451(); virtual void PSlot452(); virtual void PSlot453(); virtual void PSlot454(); virtual void PSlot455(); virtual void PSlot456();
    virtual bool StartObserverMode(int mode); /* slot 457 (+0xe48): 0x8e3620; public Source SDK player.h */ virtual void PSlot458(); virtual bool ModeWantsSpectatorGUI(int iMode); /* slot 459 (+0xe58): StartObserverMode 0x8e38f2; public Source SDK player.h */
    virtual bool SetObserverMode(int nMode); // slot 460 (+0xe60)
    virtual int GetObserverMode(); /* slot 461 (+0xe68): 0x8e41b0 returns m_iObserverMode; public Source SDK player.h */ virtual bool SetObserverTarget(CBaseEntity* pTarget); /* slot 462 (+0xe70): 0x8e49b0; public Source SDK player.h */ virtual void PSlot463();
    virtual CBaseEntity* GetObserverTarget(); // slot 464 (+0xe80)
    virtual void PSlot465(); /* slot 465 (+0xe88): FindNextObserverTarget(bool), 0x8e4fc0; not declared here because its recorded source declares it in a derived class */ virtual void PSlot466(); virtual bool CanObserveTarget(CBaseEntity* pTarget); /* slot 467 (+0xe98): 0x8e4fa0, asked by IsValidObserverTarget (slot 468); guess: name */ virtual bool IsValidObserverTarget(CBaseEntity* pTarget); /* slot 468 (+0xea0): 0x8e4d90; public Source SDK player.cpp */ virtual void PSlot469();
    virtual void OnInitialSpawn(const Vector* pPos, const QAngle* pAng); // slot 470 (+0xeb0)
    virtual void ForceObserverMode(int nMode); /* slot 471 (+0xeb8): 0x8e41c0; public Source SDK player.cpp */ virtual void PSlot472();
    virtual void ValidateCurrentObserverTarget(); /* slot 473 (+0xec8): 0x8e4670; public Source SDK player.cpp */ virtual void PSlot474(); virtual void PSlot475(); virtual bool StartReplayMode(float fDelay, float fDuration, int iEntity); /* slot 476 (+0xee0): 0x8e47c0; public Source SDK player.h */
    virtual void OnReplayEnded(); // slot 477 (+0xee8)
    virtual int GetDelayTicks(); // slot 478 (+0xef0) server.dll:0x8e4890: Source SDK player.cpp CBasePlayer::GetDelayTicks (m_fReplayEnd / m_fDelay, calls slot 477 = the SDK's StopReplayMode)
    virtual void PSlot479(); virtual void PSlot480();
    virtual CBaseEntity* EntSelectSpawnPoint(); /* slot 481 (+0xf08): 0x8e8b00; public Source SDK player.h */ virtual void PSlot482(); virtual void LeaveVehicle(const Vector& vecExitPoint, const QAngle& vecExitAngles); /* slot 483 (+0xf18): Event_Dying 0x8e20cb passes vec3_origin and vec3_angle; public Source SDK player.h */ virtual void PSlot484(); virtual void PSlot485();
    virtual bool BumpWeapon(CBaseCombatWeapon* pWeapon); // slot 486 (+0xf30)
    virtual void SelectLastItem(); // slot 487 (+0xf38) server.dll:0x7ec1a0: public Source SDK player.h (m_hLastWeapon / m_hActiveWeapon body)
    virtual void SelectWeapon(CBaseCombatWeapon* pWeapon); // slot 488 (+0xf40): 0x7ec3e0, the second half of the SDK SelectItem (slot 489 calls it); guess: name
    virtual void SelectItem(const char* pszItem, int iSubType = 0); // slot 489 (+0xf48) server.dll:0x7ec3a0: public Source SDK player.h; the "use" command 0x7ffd10 calls it
    virtual void PSlot490();
    virtual CBaseEntity* GiveNamedItem(const char* pszName, int iSubType = 0, bool bArg3 = true, void* pArg4 = nullptr, bool bArg5 = false); // slot 491 (+0xf58) server.dll:0x8ec320: public Source SDK player.h name; guess: the last three parameters
    virtual void PSlot492(); virtual void PSlot493(); virtual void PSlot494(); virtual void PSlot495(); virtual void PSlot496();
    virtual void PSlot497(); virtual void PSlot498(); virtual void PSlot499(); virtual void PSlot500(); virtual void PSlot501(); virtual void ClearUseEntity(CBaseEntity* pUseEntity); /* slot 502 (+0xfb0): 0x8f0a20, Event_Killed 0x8e1ca1; public Source SDK player.h */
    virtual bool IsObserver(); // slot 503 (+0xfb8)
    virtual void PickupObject(CBaseEntity* pObject, bool bLimitMassAndSize, int nValue); // slot 504 (+0xfc0): 0x95180 is empty; public Source SDK player.h; guess: third parameter, an int in r9d at server.dll:0x8d0aa5 and 0x926c2a
    virtual void PSlot505(); virtual void PSlot506(); virtual void PSlot507(); virtual void PSlot508(); virtual void PSlot509();
    virtual void UpdateGeigerCounter(); // slot 510 (+0xff0) server.dll:0x8e68f0: Source SDK player.cpp CBasePlayer::UpdateGeigerCounter (m_flgeigerDelay / m_flgeigerRange, GEIGERDELAY 0.25, random->RandomInt(0, 3))
    virtual void UpdateAutoaimTarget(); // slot 511 (+0xff8) server.dll:0x8f00e0; guess: name (the block of SDK CHL2_Player::UpdateWeaponPosture)
    virtual void GetAutoaimVectorParams(autoaim_params_t& params); // slot 512 (+0x1000)
    virtual void PSlot513(); virtual void PSlot514(); virtual void PSlot515(); virtual bool ShouldAutoaim(); /* slot 516 (+0x1020): 0x8eefe0; public Source SDK player.cpp */ virtual void ForceClientDllUpdate(); /* slot 517 (+0x1028) server.dll:0x8ec840: Source SDK player.cpp body (m_iTrain |= TRAIN_NEW, m_fWeapon, m_fInitHUD, UpdateClientData, UTIL_RestartAmbientSounds) */ virtual void ProcessUsercmds(class CUserCmd* cmds, int numcmds, bool paused); /* slot 518 (+0x1030): called at 0x85068e, message "CBasePlayer::ProcessUsercmds: too many cmds"; guess: parameter names */ virtual void PlayerRunCommand(class CUserCmd* ucmd, class IMoveHelper* moveHelper); /* slot 519 (+0x1038): 0x8f46ae in CPlayerInfo::RunPlayerMove; public Source SDK player.h */ virtual void ChangeTeam(int iTeamNum, bool bAutoTeam, bool bSilent); /* slot 520 (+0x1040): server.dll:0x8f07b0; str "CBasePlayer::ChangeTeam( %d ) - invalid team index.\n"; public Source SDK player.cpp */
    using CBaseEntity::ChangeTeam;
    virtual void PSlot521(); virtual void PSlot522(); virtual void ModifyOrAppendPlayerCriteria(class CResponseCriteriaSet& set); /* slot 523 (+0x1058): 0x8f23d0; public Source SDK player.h */ virtual void PSlot524(); virtual void CreateRagdollEntity(); /* slot 525 (+0x1068): empty here; HandleAnimEvent 0x8f3d99; public Source SDK player.h */ virtual void PSlot526(); virtual bool ShouldAnnounceAchievement(); /* slot 527 (+0x1078): called at 0x89bcca; public Source SDK player.h */ virtual void PSlot528();
    virtual void ForceSplitScreenTeam(int nTeam); /* slot 529 (+0x1088): empty here; 0x8f4b40 passes the team of the owner after "Forcing split screen player onto team"; guess: name */ virtual void PSlot530(); virtual void PSlot531();
    virtual CHintSystem* Hints(); // slot 532 (+0x10a0): public Source SDK player.h, base returns null (server.dll:0x95270); "sv_clearhinthistory" 0x867b20 calls it
    virtual void PSlot533(); virtual void PSlot534(); virtual void PSlot535(); virtual void PSlot536();
    virtual void PSlot537();
    virtual void EquipSuit(bool bPlayEffects); // slot 538 (+0x10d0)
    virtual void RemoveSuit(); /* slot 539 (+0x10d8): 0x3803f0 clears m_bWearingSuit; public Source SDK player.cpp */ virtual void PSlot540(); virtual void PSlot541(); virtual void PSlot542();
    virtual void PSlot543(); virtual void PSlot544(); virtual void PSlot545(); 
    virtual void CommitSuicide(bool bExplode, bool bForce); /* slot 547 (+0x1118): 0x8eab10; public Source SDK player.cpp */ virtual void CommitSuicide(const Vector& vecForce, bool bExplode, bool bForce); /* slot 546 (+0x1110): 0x8eacb0; the overloads take their slots in reverse order */ virtual bool IsHLTV(); // slot 548 (+0x1120), StartTrackPredictionErrors at 0x8527d0 mirrors client 0x8585d0
    virtual struct CMultiplayerExpresser* GetExpresser(); // slot 549 (+0x1128): public Source SDK player.h; CBasePlayer's body 0x95270 is replaced by CBaseMultiplayerPlayer 0x7e9b60
    virtual void SetGamePaused(bool bPaused); /* slot 550 (+0x1130): called last by 0x8e5140; guess: name */ virtual void PSlot551(); virtual void UpdateTonemapController(); /* slot 552 (+0x1140): 0x8e7470; public Source SDK player.h */ virtual void CalcPlayerView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); /* slot 553 (+0x1148): 0x7edf30; public Source SDK player.h */ virtual void PSlot554();
    virtual void PSlot555(); virtual void PSlot556(); virtual void PSlot557();
    virtual CBaseEntity* FindEntityClassForward(const char* pszClassname); // slot 558 (+0x1170): server.dll:0x7ef160; public Source SDK player.cpp; client twin slot 413
    virtual void PSlot559();
    virtual CBaseEntity* FindPickerEntityClass(const char* pszClassname); // slot 560 (+0x1180): server.dll:0x7ef710; public Source SDK player.cpp; client twin slot 415
    virtual CBaseEntity* FindPickerEntity(); // slot 561 (+0x1188): public Source SDK player.cpp FindPickerEntity(CBasePlayer*); ent_fire 0x7db2f9, ent_rotate 0x92b061, GetNextCommandEntity 0x790c6e // guess: name of the member
    virtual CBaseEntity* FindEntityClassForwardByBinding(const CSchemaClassBinding* pClassBinding); // slot 562 (+0x1190): server.dll:0x7efac0; distinct name avoids MSVC virtual overload grouping with slot 558
    virtual CBaseEntity* FindPickerEntityClassByBinding(const CSchemaClassBinding* pClassBinding); // slot 563 (+0x1198): server.dll:0x7efdb0; distinct name avoids MSVC virtual overload grouping with slot 560
    virtual int AvailableEntitySteadyState();   // slot 564 (+0x11a0): server.dll:0x8f3460; guess: name (pairs with m_availableEntitySteadyState)
    virtual void PSlot565();
    virtual void OnSpeak(CBasePlayer* pActor, const char* pszSound, float flDuration); // slot 566 (+0x11b0): empty; public Source SDK player.h
    virtual void OnVoiceTransmit(); // slot 567 (+0x11b8): empty; CSource2GameClients::ClientVoice 0x850c50; public Source SDK player.h
    virtual bool HasHaptics(); // slot 568 (+0x11c0): 0x380220 returns m_bhasHaptics; guess: name
    virtual void SetHasHaptics(bool bHasHaptics); // slot 569 (+0x11c8): 0x380210 writes m_bhasHaptics; guess: name
    virtual uint32_t GetAutoaimMask(); // slot 570 (+0x11d0): 0x39f480 returns 0x83011; guess: name
    virtual Vector AutoaimDeflection(Vector& vecSrc, autoaim_params_t& params); // slot 571 (+0x11d8): 0x8ef690; public Source SDK player.h

    CPlayerAmmoSlot* FindAmmoSlot(void* pItem);
    void FUN_3803f0();                                                // server.dll:0x3803f0: clears m_Local.m_bWearingSuit (networked)
    void FUN_380430();                                                // server.dll:0x380430: sets m_Local.m_bWearingSuit (networked)
    int IsObserverMode();                                             // server.dll:0x380240 (27 B)
    void UpdateOriginFrame();                                         // server.dll:0x380490 (72 B)
    Vector GetEyeDirection2D();                                       // server.dll:0x380860 (27 B)
    Vector GetHeadDirection3D();                                      // server.dll:0x380880 (27 B)
    Vector GetEyeDirection3D();                                       // server.dll:0x3808a0 (27 B)
    bool FInAimConeEntity(CBaseEntity* pEntity);                      // server.dll:0x7ba000 (98 B)
    void UpdateOnRemove() override;                                   // slot 10, server.dll:0x8dea10
    void RemoveSplitScreenPlayer(CBasePlayer* pOther);                // server.dll:0x7eef90; public Source SDK (Alien Swarm) baseplayer_shared.cpp
    CBaseEntity* GetPointHMDAnchor() const;                           // body in server_point_hmd_anchor.h; guess: name
    void HandleAnimEvent(struct animevent_t* pEvent) override;        // slot 240, server.dll:0x8f3d70
    int OnTakeDamage_Alive(const CTakeDamageInfo& info) override;     // slot 334, server.dll:0x8e1770
    void Event_Dying() override;                                      // slot 354, server.dll:0x8e1fc0
    void Weapon_Equip(CBaseCombatWeapon* pWeapon) override;           // slot 323, server.dll:0x8f0730 (76 B)
    int GetAmmoCountForItem(void* pItem);                             // server.dll:0x7c0900 (29 B)
    Vector GetAttackSpread(CBaseCombatWeapon* pWeapon);               // server.dll:0x7c13a0 (74 B)
    bool FInViewConeEntity(CBaseEntity* pEntity);                     // server.dll:0x7c4790 (59 B)
    void FillPlayerTransmitInfo(CPlayerTransmitInfo* pInfo, void* pClientInfo); // server.dll:0x8df190 (163 B)
    void SnapEyeAngles(void* pUnused, const QAngle& viewAngles);      // server.dll:0x8e4940 (105 B)
    Vector GetPlayerSmoothedVelocity();                               // server.dll:0x8e8a80 (116 B)
    void OnPlayerConnected();                                         // server.dll:0x8e9150 (115 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override;          // slot 7, server.dll:0x8e91d0 (72 B)
    void ClearPlayerState();                                          // server.dll:0x8ea4b0 (61 B)
    Vector GetAutoaimVectorDefault(float flScale);                    // server.dll:0x8ef0e0 (100 B)
    Vector GetAutoaimVectorDist(float flScale, float flMaxDist);      // server.dll:0x8ef150 (88 B)
    Vector GetAutoaimVectorFull(float flScale, float flMaxDist, float flMaxDeflect, int& nTargetState); // server.dll:0x8ef1b0 (131 B)
    void BecomeRagdollScaled(const CTakeDamageInfo& info);            // server.dll:0x8f2060 (68 B)
    int GetFOVForNetworking();                                        // server.dll:0x8f2280; public Source SDK player.cpp
    int GetDefaultFOV() const;                                        // public Source SDK player.cpp; inlined into 0x8f2280
    float GetFOV();                                                   // server.dll:0x8f20b0
    bool IsEnemyNavTeam(void* pNavArea);                              // server.dll:0x7c28d0 (50 B)
    bool FInAimConeSpot(const Vector& vecSpot);                       // server.dll:0x7ba070 (183 B)
    void UpdatePlayerCollisionBounds();                               // server.dll:0x7eb4f0 (186 B)
    void FixupCrouch();                                               // server.dll:0x8e6b70 (1592 B); guess: name (called by Restore when FL_DUCKING)

    int32_t m_StuckLast; // +0xa38
    CPlayerLocalData m_Local; // +0xa40
    fogplayerparams_t m_PlayerFog; // +0xc68
    // guess: names. Added by server.dll:0x8e71b0 and removed by 0x8e7340; the post processing volume 0x3bfe9a reads it.
    struct TonemapControllerEntry_t {
        CTonemapController2* m_pController; // +0x00
        int m_nCount;                       // +0x08
    };
    CUtlVector<TonemapControllerEntry_t> m_TonemapControllers; // +0xca8
    CBaseHandle m_hPostProcessCtrl; // +0xcc0
    CBaseHandle m_hColorCorrectionCtrl; // +0xcc4
    uint8_t m_hTriggerSoundscapeList[24]; // +0xcc8
    CPlayerState m_pl; // +0xce0 (56 B)
    int32_t m_nSnapFixAngle; // +0xd18
    uint32_t m_nPlayerStateReserved[3]; // +0xd1c..+0xd28
    uint64_t m_nButtons; // +0xd28
    uint64_t m_afButtonPressed; // +0xd30
    uint64_t m_afButtonReleased; // +0xd38
    uint64_t m_afButtonLast; // +0xd40
    uint64_t m_afButtonDisabled; // +0xd48
    uint64_t m_afButtonForced; // +0xd50
    CNetworkVar(bool, m_fOnTarget); // +0xd58
    char m_szAnimExtension[35]; // +0xd59
    int32_t m_nUpdateRate; // +0xd7c
    float m_fLerpTime; // +0xd80
    bool m_bLagCompensation; // +0xd84
    bool m_bPredictWeapons; // +0xd85
    uint32_t m_Activity; // +0xd88
    Vector m_vecAdditionalPVSOrigin; // +0xd8c
    Vector m_vecCameraPVSOrigin; // +0xd98
    CBaseHandle m_hUseEntity; // +0xda4
    CBaseHandle m_hHeldEntity; // +0xda8
    float m_flPreventUseTime; // +0xdac
    int32_t m_iTrain; // +0xdb0
    float m_iRespawnFrames; // +0xdb4
    uint32_t m_afPhysicsFlags; // +0xdb8
    CBaseHandle m_hVehicle; // +0xdbc
    int32_t m_iVehicleAnalogBias; // +0xdc0
    bool m_bPauseBonusProgress; // +0xdc4
    int32_t m_iBonusProgress; // +0xdc8
    int32_t m_iBonusChallenge; // +0xdcc
    int32_t m_lastDamageAmount; // +0xdd0
    float m_fTimeLastHurt; // +0xdd4
    Vector m_DmgOrigin; // +0xdd8
    float m_DmgTake; // +0xde4
    float m_DmgSave; // +0xde8
    int32_t m_bitsDamageType; // +0xdec
    int32_t m_bitsHUDDamage; // +0xdf0
    float m_flDeathTime; // +0xdf4
    float m_flDeathAnimTime; // +0xdf8
    uint8_t m_iObserverMode; // +0xdfc
    int32_t m_iFOV; // +0xe00
    int32_t m_iDefaultFOV; // +0xe04
    int32_t m_iFOVStart; // +0xe08
    float m_flFOVTime; // +0xe0c
    int32_t m_iObserverLastMode; // +0xe10
    CBaseHandle m_hObserverTarget; // +0xe14
    bool m_bForcedObserverMode; // +0xe18
    CBaseHandle m_hZoomOwner; // +0xe1c
    float m_tbdPrev; // +0xe20
    int32_t m_idrowndmg; // +0xe24
    int32_t m_idrownrestored; // +0xe28
    int32_t m_nPoisonDmg; // +0xe2c
    int32_t m_nPoisonRestored; // +0xe30
    int32_t m_nPoisonAmtFXIndex; // +0xe34
    int32_t m_nPoisonPulseFXIndex; // +0xe38
    uint8_t m_rgbTimeBasedDamage[8]; // +0xe3c
    int32_t m_vphysicsCollisionState; // +0xe44
    float m_fNextSuicideTime; // +0xe48
    int32_t m_iSuicideCustomKillFlags; // +0xe4c
    float m_fDelay; // +0xe50
    float m_fReplayEnd; // +0xe54
    int32_t m_iReplayEntity; // +0xe58
    CBaseHandle m_hTonemapController; // +0xe5c (server.dll:0x3bff1f)
    CUtlLinkedList<CUserCmd, int> m_PendingUserCmds; // +0xe60; guess: name (0x8e5140 adds the commands, 0x8e55b0 reads them)
    int32_t m_nHighestCommandNumberReceived; // +0xe90
    IPhysicsPlayerController* m_pPhysicsController; // +0xe98
    IPhysicsObject* m_pShadowStand; // +0xea0 guess: not in the schema; public SDK 2013 player.h order m_pPhysicsController, m_pShadowStand, m_pShadowCrouch, m_oldOrigin
    IPhysicsObject* m_pShadowCrouch; // +0xea8 guess: see m_pShadowStand
    Vector m_oldOrigin; // +0xeb0
    Vector m_vecSmoothedVelocity; // +0xebc
    bool m_touchedPhysObject; // +0xec8
    bool m_bPhysicsWasFrozen; // +0xec9
    int32_t m_iPlayerSound; // +0xecc
    int32_t m_iTargetVolume; // +0xed0
    uint8_t m_rgItems[20]; // +0xed4
    uint8_t m_lastHeldVoteTimer[16]; // +0xee8
    float m_flgeigerRange; // +0xef8
    float m_flgeigerDelay; // +0xefc
    int32_t m_igeigerRangePrev; // +0xf00
    bool m_fInitHUD; // +0xf04
    bool m_fGameHUDInitialized; // +0xf05
    bool m_fWeapon; // +0xf06
    uint8_t m_fWeaponReserved; // +0xf07
    int32_t m_iUpdateTime; // +0xf08
    int32_t m_iFrags; // +0xf0c
    int32_t m_iDeaths; // +0xf10
    float m_flNextDecalTime; // +0xf14
    float m_flNextTauntTime; // +0xf18
    int32_t m_iConnected; // +0xf1c
    bool m_bIsLowViolence; // +0xf20
    int32_t m_ArmorValue; // +0xf24
    float m_AirFinished; // +0xf28
    float m_PainFinished; // +0xf2c
    int32_t m_iPlayerLocked; // +0xf30
    CSimpleSimTimer m_AutoaimTimer; // +0xf34
    QAngle m_vecAutoAim; // +0xf38
    CBaseHandle m_hViewModel[2]; // +0xf44 (datadesc 0x8d8d20: EHANDLE x 2)
    CBaseHandle m_hPropHMDAvatar; // +0xf4c
    CHandle<CBaseEntity> m_hPointHMDAnchor; // +0xf50
    int32_t m_nHMDAnchorFrame; // +0xf54 not in the schema; 0x8df680 stores the frame count here; guess: name
    Vector m_vecLastAnchorPosition; // +0xf58
    bool m_bReceivedInitialAnchorPos; // +0xf64
    Vector m_vPausedPos; // +0xf68
    QAngle m_qPausedAngles; // +0xf74
    Vector m_vTransitionPosition; // +0xf80
    QAngle m_qTransitionAngles; // +0xf8c
    bool m_bSaveLoad; // +0xf98
    Vector m_vSaveLoadPosition; // +0xf9c
    QAngle m_qSaveLoadAngles; // +0xfa8
    int32_t m_VRControllerType; // +0xfb4
    CUserCmd m_LastCmd; // +0xfb8
    void* m_pCurrentCommand; // +0x1300
    uint8_t m_timeSinceCommandSimulated[16]; // +0x1308
    float m_flStepSoundTime; // +0x1318
    bool m_bAllowInstantSpawn; // +0x131c
    float m_flMaxspeed; // +0x1320
    uint32_t m_ladderSurfaceProps; // +0x1324 (schema CUtlStringToken, 4 B here; tier1_containers.h CUtlStringToken is the 16-byte form)
    Vector m_vecLadderNormal; // +0x1328
    float m_flWaterJumpTime; // +0x1334
    Vector m_vecWaterJumpVel; // +0x1338
    int32_t m_nImpulse; // +0x1344
    float m_flSwimSoundTime; // +0x1348
    float m_flFlashTime; // +0x134c
    int32_t m_nDrownDmgRate; // +0x1350
    int32_t m_nNumCrouches; // +0x1354
    bool m_bDuckToggled; // +0x1358
    float m_flForwardMove; // +0x135c
    float m_flSideMove; // +0x1360
    int32_t m_nNumCrateHudHints; // +0x1364
    bool m_bGamePaused; // +0x1368
    Vector m_vForcedOrigin; // +0x136c
    bool m_bForceOrigin; // +0x1378
    CNetworkVar(uint32_t, m_nTickBase); // +0x137c
    int32_t m_nOldTickBase; // +0x1380
    float m_fLastPlayerTalkTime; // +0x1384
    CBaseHandle m_hLastWeapon; // +0x1388
    float m_flOldPlayerZ; // +0x138c
    float m_flOldPlayerViewOffsetZ; // +0x1390
    bool m_bPlayerUnderwater; // +0x1394
    float m_flLastAttackTime; // +0x1398
    CBaseHandle m_hViewEntity; // +0x139c
    CBaseHandle m_hConstraintEntity; // +0x13a0
    Vector m_vecConstraintCenter; // +0x13a4
    float m_flConstraintRadius; // +0x13b0
    float m_flConstraintWidth; // +0x13b4
    float m_flConstraintSpeedFactor; // +0x13b8
    bool m_bConstraintPastRadius; // +0x13bc
    char m_szNetname[35]; // +0x13bd
    float m_flLaggedMovementValue; // +0x13e0
    Vector m_vNewVPhysicsPosition; // +0x13e4
    Vector m_vNewVPhysicsVelocity; // +0x13f0
    Vector m_vecVehicleViewOrigin; // +0x13fc
    QAngle m_vecVehicleViewAngles; // +0x1408
    float m_flVehicleViewFOV; // +0x1414
    int32_t m_nVehicleViewSavedFrame; // +0x1418
    Vector m_vecPreviouslyPredictedOrigin; // +0x141c
    int32_t m_nBodyPitchPoseParam; // +0x1428
    char m_szLastPlaceName[18]; // +0x142c
    char m_szNetworkIDString[66]; // +0x143e
    uint8_t m_PlayerInfo[24]; // +0x1480
    uint32_t m_surfaceProps; // +0x1498 (schema CUtlStringToken, 4 B)
    surfacedata_t* m_pSurfaceData; // +0x14a0 guess: not in the schema; public SDK 2013 player.h has it between m_surfaceProps and m_surfaceFriction
    float m_surfaceFriction; // +0x14a8
    char m_chTextureType; // +0x14ac
    char m_chPreviousTextureType; // +0x14ad
    bool m_bSinglePlayerGameEnding; // +0x14ae
    CBaseHandle m_hPlayerProxy; // +0x14b0
    bool m_bhasHaptics; // +0x14b4
    bool m_autoKickDisabled; // +0x14b5
    Vector m_movementCollisionNormal; // +0x14b8
    Vector m_groundNormal; // +0x14c4
    uint32_t m_stuckCharacter; // +0x14d0
    float m_lastEntitySteadyState; // +0x14d4
    int32_t m_availableEntitySteadyState; // +0x14d8
    uint8_t m_playerInPVS[8]; // +0x14dc
    bool m_hasAnySteadyStateEnts; // +0x14e4
    bool m_bSplitScreenPlayer; // +0x14e5
    CHandle<CBasePlayer> m_hSplitOwner; // +0x14e8
    CUtlVector<CHandle<CBasePlayer>> m_hSplitScreenPlayers; // +0x14f0
    int64_t m_nUnHoldableButtons; // +0x1508
};
static_assert(offsetof(CBasePlayer, m_pl) == 0xce0, "CBasePlayer::m_pl");
static_assert(offsetof(CBasePlayer, m_nSnapFixAngle) == 0xd18, "CBasePlayer::m_nSnapFixAngle");
static_assert(offsetof(CBasePlayer, m_bitsDamageType) == 0xdec, "CBasePlayer::m_bitsDamageType");
static_assert(offsetof(CBasePlayer, m_iObserverMode) == 0xdfc, "CBasePlayer::m_iObserverMode");
static_assert(offsetof(CBasePlayer, m_bForcedObserverMode) == 0xe18, "CBasePlayer::m_bForcedObserverMode");
static_assert(offsetof(CBasePlayer, m_bIsLowViolence) == 0xf20, "CBasePlayer::m_bIsLowViolence");
static_assert(offsetof(CBasePlayer, m_bSaveLoad) == 0xf98, "CBasePlayer::m_bSaveLoad");
static_assert(offsetof(CBasePlayer, m_nTickBase) == 0x137c, "CBasePlayer::m_nTickBase");
static_assert(offsetof(CBasePlayer, m_PlayerFog) == 0xc68 && offsetof(CBasePlayer, m_TonemapControllers) == 0xca8, "CBasePlayer fog and tonemap members");
static_assert(sizeof(CBasePlayer) == 0x1510, "CBasePlayer size");

// ---- CDACPlayer (schema server.dll.json: sizeof 0x1510, base CBasePlayer 0x1510; RTTI vtable server.dll:0xdf6588) ----
extern void CEntityInstance_OnPostCreate(CEntityInstance* pSelf); // src: guess - server.dll:0xb182e0 (CEntityInstance slot 4)
class CDACPlayer : public CBasePlayer {
public:
    void OnPostCreate() override; // slot 4 (+0x20): server.dll:0x2eee30 (113 B)
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7 (+0x38): server.dll:0x2eeeb0
};
static_assert(sizeof(CDACPlayer) == 0x1510, "CDACPlayer size");

// ---- CBaseCombatWeapon (schema server.dll.json: sizeof 0x908, 48 fields, MI IAttachmentOverride @ +0x7a0) ----
class CBaseCombatWeapon : public CBaseAnimating, public IAttachmentOverride {
public:
    void MakeTracer(const Vector& vecTracerSrc, const CGameTrace& tr, int iTracerType) override; // slot 138 (+0x450): 0x7c8000
    int GetTracerAttachment() override; // slot 139 (+0x458): 0x7c92d0; public Source SDK basecombatweapon_shared.h
    typedef CBaseCombatWeapon ThisClass;
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7, server.dll:0x7c6a60
    void Activate(int nActivateType) override; // slot 9, server.dll:0x7c5f50
    void HandleAnimEvent(struct animevent_t* pEvent) override; // slot 240, server.dll:0x7c4f10
    // own vtable slots start at 260 (CBaseAnimating has 260 slots)
    virtual void WSlot260();
    virtual bool CanPerformSecondaryAttack(); /* slot 261 (+0x828): 0x7ca8f0 asks it before the IN_ATTACK2 test; guess: name */ virtual int GetSubType(); /* slot 262 (+0x830): public Source SDK basecombatweapon_shared.h */ virtual void SetSubType(int iType); /* slot 263 (+0x838): 0x7e6740; public Source SDK basecombatweapon_shared.h */ virtual void Equip(CBaseCombatCharacter* pOwner); /* slot 264 (+0x840): 0x7c8920; public Source SDK basecombatweapon_shared.h */ virtual void Drop(const Vector& vecVelocity); /* slot 265 (+0x848): 0x7c77c0; public Source SDK basecombatweapon_shared.h */ virtual int UpdateClientData(CBasePlayer* pPlayer); /* slot 266 (+0x850): 0x7c8eb0; public Source SDK basecombatweapon_shared.h */ virtual bool IsAllowedToSwitch(); /* slot 267 (+0x858): order of public Source SDK basecombatweapon_shared.h */
    // slots 268..270 and 289: public Source SDK basecombatweapon_shared.h order between the known slots 271, 274, 287, 288 and 290
    virtual bool CanBeSelected();            // slot 268 (+0x860): 0x7c7510 `VisibleInWeaponSelection() && HasAmmo()`
    virtual bool VisibleInWeaponSelection(); // slot 269 (+0x868)
    virtual bool HasAmmo();                  // slot 270 (+0x870)
    virtual void SetPickupTouch(); // slot 271 (+0x878)
    virtual void DefaultTouch(CBaseEntity* pOther); /* slot 272 (+0x880): 0x7c8230; public Source SDK basecombatweapon_shared.h */ virtual bool ShouldDisplayAltFireHUDHint(); /* slot 273 (+0x888): 0x7c8300; public Source SDK basecombatweapon_shared.h */
    virtual void DisplayAltFireHudHint(); // slot 274 (+0x890): server.dll:0x7c8360, str "#valve_hint_alt_%s" (Source SDK)
    virtual void RescindAltFireHudHint(); /* slot 275 (+0x898): 0x7c84a0; Holster 0x7ca6ad; public Source SDK basecombatweapon_shared.h */ virtual bool ShouldDisplayReloadHUDHint(); /* slot 276 (+0x8a0): 0x7c8550; public Source SDK basecombatweapon_shared.h */
    virtual void DisplayReloadHudHint(); /* slot 277 (+0x8a8): 0x7c86c0; public Source SDK basecombatweapon_shared.h */ virtual void RescindReloadHudHint(); /* slot 278 (+0x8b0): 0x7c87b0; Holster 0x7ca6c2; public Source SDK basecombatweapon_shared.h */ virtual void SetViewModelIndex(int index = 0); /* slot 279 (+0x8b8): 0x7c8f70; public Source SDK basecombatweapon_shared.h */
    virtual bool SendWeaponAnim(int iActivity); // slot 280 (+0x8c0): 0x7c9600; public Source SDK basecombatweapon_shared.h
    virtual void SendViewModelAnim(int nSequence); /* slot 281 (+0x8c8): 0x7c8fc0; public Source SDK basecombatweapon_shared.h */ virtual void SetViewModel(); /* slot 282 (+0x8d0): 0x7c93c0; DefaultDeploy 0x7c9faf, ItemPostFrame 0x7ca9c9; public Source SDK basecombatweapon_shared.h */ virtual bool HasWeaponIdleTimeElapsed(); /* slot 283 (+0x8d8): 0x7c7700; public Source SDK basecombatweapon_shared.h */ virtual void SetWeaponIdleTime(float time); /* slot 284 (+0x8e0): 0x7c7760; public Source SDK basecombatweapon_shared.h */ virtual float GetWeaponIdleTime(); /* slot 285 (+0x8e8): 0x7c77b0; public Source SDK basecombatweapon_shared.h */ virtual bool HasAnyAmmo(); /* slot 286 (+0x8f0): 0x7c9610; public Source SDK basecombatweapon_shared.cpp */
    virtual bool HasPrimaryAmmo(); // slot 287 (+0x8f8)
    virtual bool HasSecondaryAmmo(); // slot 288 (+0x900)
    virtual bool CanHolster(); // slot 289 (+0x908): asked by CBasePlayer slot 488 before the switch
    virtual bool DefaultDeploy(const char* szViewModel, const char* szWeaponModel, int iActivity, const char* szAnimExt); // slot 290 (+0x910): 0x7c9e80; public Source SDK basecombatweapon_shared.h
    virtual bool CanDeploy(); /* slot 291 (+0x918) */ virtual bool Deploy(); /* slot 292 (+0x920): 0x7ca2f0; public Source SDK basecombatweapon_shared.h */ virtual bool Holster(CBaseCombatWeapon* pSwitchingTo); /* slot 293 (+0x928) */ virtual CBaseCombatWeapon* GetLastWeapon(); /* slot 294 (+0x930); 291..294: public Source SDK basecombatweapon_shared.h order after DefaultDeploy (290) */ virtual void SetWeaponVisible(bool bVisible); /* slot 295 (+0x938): 0x7c98b0; public Source SDK basecombatweapon_shared.h */ virtual bool IsWeaponVisible(); /* slot 296 (+0x940): 0x7c9a80; public Source SDK basecombatweapon_shared.h */
    virtual bool ReloadOrSwitchWeapons(); // slot 297 (+0x948): 0x7c9bb0; ItemPostFrame 0x7cb0b2; public Source SDK basecombatweapon_shared.h
    virtual void WSlot298(); virtual void ItemPreFrame(); /* slot 299 (+0x958): 0x7ca870; public Source SDK basecombatweapon_shared.h */ virtual void ItemPostFrame(); /* slot 300 (+0x960): 0x7ca8f0; public Source SDK basecombatweapon_shared.h */ virtual void ItemBusyFrame(); /* slot 301 (+0x968): 0x7cb1e0; public Source SDK basecombatweapon_shared.h */ virtual void ItemHolsterFrame(); /* slot 302 (+0x970): order of public Source SDK basecombatweapon_shared.h */ virtual void WeaponIdle(); /* slot 303 (+0x978): 0x7cbf80; ItemPostFrame 0x7cb0c2; public Source SDK basecombatweapon_shared.h */ virtual void HandleFireOnEmpty(); /* slot 304 (+0x980): 0x7cb100; ItemPostFrame 0x7cae59; public Source SDK basecombatweapon_shared.h */
    virtual void WSlot305(); virtual void CheckReload(); /* slot 306 (+0x990): 0x7cbfd0; ItemPostFrame 0x7caa12; public Source SDK basecombatweapon_shared.h */ virtual void FinishReload(); /* slot 307 (+0x998): 0x7cc4f0; CheckReload 0x7cc1cc; public Source SDK basecombatweapon_shared.h */ virtual void AbortReload(); /* slot 308 (+0x9a0): 0x7cc890; CheckReload 0x7cc0d2; public Source SDK basecombatweapon_shared.h */ virtual bool Reload(); /* slot 309 (+0x9a8): 0x7cbf10; PrimaryAttack 0x7cc8fe; public Source SDK basecombatweapon_shared.h */ virtual void PrimaryAttack(); /* slot 310 (+0x9b0): 0x7cc8d0; ItemPostFrame 0x7cafc7; public Source SDK basecombatweapon_shared.h */ virtual void SecondaryAttack(); /* slot 311 (+0x9b8): ItemPostFrame 0x7cacea; public Source SDK basecombatweapon_shared.h */ virtual void WSlot312();
    virtual void WSlot313(); virtual int GetPrimaryAttackActivity(); /* slot 314 (+0x9d0): 0x7cbf90; PrimaryAttack 0x7cc9f3; public Source SDK basecombatweapon_shared.h */ virtual int GetSecondaryAttackActivity(); /* slot 315 (+0x9d8): 0x7cbfa0; public Source SDK basecombatweapon_shared.h */
    virtual int GetDrawActivity(); // slot 316 (+0x9e0)
    virtual void WSlot317(); virtual void WSlot318(); virtual void WSlot319();
    virtual Vector GetBulletSpread(int nProficiency); // slot 320 (+0xa00)
    virtual void WSlot321(); virtual void WSlot322(); virtual float GetFireRate(); /* slot 323 (+0xa18): PrimaryAttack 0x7ccaba; public Source SDK basecombatweapon_shared.h */
    virtual int GetMinBurst(); // slot 324 (+0xa20): returns 1; public Source SDK basecombatweapon_shared.h
    virtual int GetMaxBurst(); // slot 325 (+0xa28): returns 1; public Source SDK basecombatweapon_shared.h
    virtual float GetMinRestTime(); /* slot 326 (+0xa30): 0x7e6730 returns 0.3; public Source SDK basecombatweapon_shared.h */ virtual float GetMaxRestTime(); /* slot 327 (+0xa38): 0x7e6720 returns 0.6; public Source SDK basecombatweapon_shared.h */ virtual int GetRandomBurst(); /* slot 328 (+0xa40): 0x7e66c0; public Source SDK basecombatweapon_shared.h */
    virtual void WeaponSound(int nSoundType, float flSoundTime); // slot 329 (+0xa48)
    virtual void WSlot330(); virtual void WSlot331(); virtual void WSlot332(); virtual void WSlot333(); virtual void WSlot334(); virtual float GetDamage(float flDistance, int iLocation); /* slot 335 (+0xa78): order of public Source SDK basecombatweapon_shared.h */ virtual void SetActivity(int32_t act, float duration); /* slot 336 (+0xa80): 0x7c8bb0; public Source SDK basecombatweapon_shared.h */ virtual void AddViewKick(); /* slot 337 (+0xa88): PrimaryAttack 0x7ccdce; public Source SDK basecombatweapon_shared.h */ virtual const char* GetDeathNoticeName(); /* slot 338 (+0xa90): 0x7cbfb0; CMultiplayRules::DeathNotice 0x89a6f0 */
    virtual void OnPickedUp(CBasePlayer* pNewOwner); // slot 339 (+0xa98)
    virtual void WSlot340(); virtual void WSlot341(); virtual void WSlot342(); virtual void WSlot343();
    virtual const class FileWeaponInfo_t& GetWpnData() const; // slot 344 (+0xac0): server.dll:0x7c6de0; public Source SDK basecombatweapon_shared.h
    virtual const char* GetViewModel(int nIndex); // slot 345 (+0xac8)
    virtual const char* GetWorldModel();          // slot 346 (+0xad0)
    virtual const char* GetAnimPrefix();          // slot 347 (+0xad8)
    virtual int GetMaxClip1() const; /* slot 348 (+0xae0): 0x7c7010; public Source SDK basecombatweapon_shared.h */ virtual int GetMaxClip2() const; /* slot 349 (+0xae8): 0x7c7030; public Source SDK basecombatweapon_shared.h */ virtual int GetDefaultClip1() const; /* slot 350 (+0xaf0): 0x7c7050; public Source SDK basecombatweapon_shared.h */ virtual int GetDefaultClip2() const; /* slot 351 (+0xaf8): 0x7c7070; public Source SDK basecombatweapon_shared.h */ virtual int GetWeight() const; /* slot 352 (+0xb00): 0x7c70f0 */ virtual bool AllowsAutoSwitchTo() const; /* slot 353 (+0xb08): 0x7c7110 */ virtual bool AllowsAutoSwitchFrom() const; /* slot 354 (+0xb10): 0x7c7130; recorded names */
    virtual int GetWeaponFlags(); // slot 355 (+0xb18)
    virtual int GetSlot() const; /* slot 356 (+0xb20): 0x7c7170 */ virtual void WSlot357();
    virtual const char* GetName() const; // slot 358 (+0xb30) server.dll:0x7c71b0: public Source SDK basecombatweapon_shared.h
    virtual void WSlot359(); virtual void WSlot360(); virtual void WSlot361(); virtual bool UsesClipsForAmmo1() const; /* slot 362 (+0xb50): 0x7c7090 */ virtual bool UsesClipsForAmmo2() const; /* slot 363 (+0xb58): 0x7c70d0; public Source SDK basecombatweapon_shared.h */
    virtual bool IsMeleeWeapon() const; /* slot 364 (+0xb60): 0x7c70b0; ItemPostFrame 0x7cad94; public Source SDK basecombatweapon_shared.h */ virtual void WSlot365(); virtual void WSlot366(); virtual void WSlot367(); virtual void WSlot368(); virtual void WSlot369(); virtual int GetPrimaryAmmoType() const; /* slot 370 (+0xb90): 0x7e6b80 returns m_iPrimaryAmmoType; public Source SDK basecombatweapon_shared.h */ virtual int GetSecondaryAmmoType() const; /* slot 371 (+0xb98): 0x7e6b70 returns m_iSecondaryAmmoType; public Source SDK basecombatweapon_shared.h */
    virtual void WSlot372(); virtual void WSlot373(); virtual void WSlot374(); virtual void WSlot375(); virtual void WSlot376(); virtual void WSlot377(); virtual void WSlot378(); virtual void WSlot379();
    virtual void WSlot380(); virtual void WSlot381(); virtual void WSlot382(); virtual int ActivityOverride(int nBaseAct, bool* pRequired); /* slot 383 (+0xbf8): 0x7cda70; public Source SDK basecombatweapon_shared.h */
    virtual acttable_t* ActivityList();  // slot 384 (+0xc00)
    virtual int ActivityListCount();     // slot 385 (+0xc08)
    virtual void WSlot386(); virtual void WSlot387(); virtual void FallInit(); /* slot 388 (+0xc20): 0x7c5300; public Source SDK basecombatweapon_shared.h */ virtual void FallThink(); /* slot 389 (+0xc28): 0x7c53e0; public Source SDK basecombatweapon_shared.h */
    virtual void Materialize(); // slot 390 (+0xc30): server.dll:0x7c5520 (Source SDK CBaseCombatWeapon::Materialize)
    virtual void CheckRespawn(); /* slot 391 (+0xc38): 0x7c56c0; public Source SDK basecombatweapon_shared.h */ virtual void Delete(); /* slot 392 (+0xc40): 0x7c51d0; public Source SDK basecombatweapon_shared.h */ virtual void Kill(); /* slot 393 (+0xc48): 0x7c51d0, the same body as Delete; public Source SDK basecombatweapon_shared.h */
    virtual void WSlot394(); virtual void Operator_FrameUpdate(CBaseCombatCharacter* pOperator); /* slot 395 (+0xc58): 0x7c4ab0; public Source SDK basecombatweapon_shared.h */ virtual void Operator_HandleAnimEvent(struct animevent_t* pEvent, CBaseCombatCharacter* pOperator); /* slot 396 (+0xc60): 0x7c4db0; public Source SDK basecombatweapon_shared.h */ virtual void Operator_ForceNPCFire(CBaseCombatCharacter* pOperator, bool bSecondary, bool bArg3); /* slot 397 (+0xc68): Operator_HandleAnimEvent 0x7c4e22 passes 0 last; public Source SDK basecombatweapon_shared.h; guess: third parameter */ virtual void WSlot398(); virtual void SetNameFromOwner(CBaseEntity* pOwner); /* slot 399 (+0xc78): 0x7c5880 names the weapon "%s_weapon" after the entity; guess: name */ virtual void WSlot400(); virtual void WSlot401();
    virtual void WSlot402(); virtual void WSlot403(); virtual void HideThink(); /* slot 404 (+0xca0): 0x7ca6e0; public Source SDK basecombatweapon_shared.cpp */
    virtual void LoadWeaponData(); // slot 405 (+0xca8)

    CBaseCombatCharacter* GetOwner() const; // public Source SDK basecombatweapon_shared.cpp; inline in server_combat_weapon.h
    bool IsWeaponIdle();
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller);        // server.dll:0x7c57a0 (211 B)
    CBaseEntity* Respawn();       // server.dll:0x7c4fe0 (491 B)
    void AttemptToMaterialize();  // server.dll:0x7c5620; public Source SDK basecombatweapon.cpp

    CBaseHandle m_hOwner; // +0x7a8
    CNetworkVar(uint32_t, m_nViewModelIndex); // +0x7ac
    CNetworkVar(float, m_flNextPrimaryAttack); // +0x7b0
    CNetworkVar(float, m_flNextSecondaryAttack); // +0x7b4
    CNetworkVar(int32_t, m_nQueuedAttack); // +0x7b8
    CNetworkVar(float, m_flTimeAttackQueued); // +0x7bc
    int64_t m_iViewModelIndex; // +0x7c0
    int64_t m_iWorldModelIndex; // +0x7c8
    CNetworkVar(int32_t, m_iState); // +0x7d0
    int32_t m_iPrimaryAmmoType; // +0x7d4
    int32_t m_iSecondaryAmmoType; // +0x7d8
    CNetworkVar(int32_t, m_iClip1); // +0x7dc
    CNetworkVar(int32_t, m_iClip2); // +0x7e0
    bool m_bOnlyPump; // +0x7e4
    CNetworkVar(float, m_flTimeWeaponIdle); // +0x7e8
    float m_flNextEmptySoundTime; // +0x7ec
    float m_fMinRange1; // +0x7f0
    float m_fMinRange2; // +0x7f4
    float m_fMaxRange1; // +0x7f8
    float m_fMaxRange2; // +0x7fc
    float m_fFireDuration; // +0x800
    float m_fMinAdvanceToRange1; // +0x804
    int32_t m_Activity; // +0x808
    int32_t m_iPrimaryAmmoCount; // +0x80c
    int32_t m_iSecondaryAmmoCount; // +0x810
    CUtlSymbolLarge m_iszName; // +0x818
    bool m_bRemoveable; // +0x820
    CNetworkVar(bool, m_bInReload); // +0x821
    bool m_bFireOnEmpty; // +0x822
    bool m_bFiresUnderwater; // +0x823
    bool m_bAltFiresUnderwater; // +0x824
    bool m_bReloadsSingly; // +0x825
    int32_t m_hIdealSequence; // +0x828
    int32_t m_IdealActivity; // +0x82c
    int32_t m_iSubType; // +0x830
    float m_flUnlockTime; // +0x834
    CBaseHandle m_hLocker; // +0x838
    int32_t m_nTracerAttachmentIndex; // +0x83c
    void* m_pWeaponInfo;              // +0x840
    uint64_t m_nWeaponInfoReserved;   // +0x848
    int32_t m_iAltFireHudHintCount; // +0x850
    int32_t m_iReloadHudHintCount; // +0x854
    bool m_bAltFireHudHintDisplayed; // +0x858
    bool m_bReloadHudHintDisplayed;  // +0x859
    float m_flHudHintPollTime; // +0x85c
    float m_flHudHintMinDisplayTime; // +0x860
    uint32_t m_nHudHintReserved;     // +0x864
    CEntityOutput m_OnPlayerUse; // +0x868
    CEntityOutput m_OnPlayerPickup; // +0x890
    CEntityOutput m_OnNPCPickup; // +0x8b8
    CEntityOutput m_OnCacheInteraction; // +0x8e0
};
static_assert(offsetof(CBaseCombatWeapon, m_iPrimaryAmmoType) == 0x7d4, "CBaseCombatWeapon::m_iPrimaryAmmoType");
static_assert(offsetof(CBaseCombatWeapon, m_flTimeWeaponIdle) == 0x7e8, "CBaseCombatWeapon::m_flTimeWeaponIdle");
static_assert(offsetof(CBaseCombatWeapon, m_Activity) == 0x808, "CBaseCombatWeapon::m_Activity");
static_assert(offsetof(CBaseCombatWeapon, m_hIdealSequence) == 0x828, "CBaseCombatWeapon::m_hIdealSequence");
static_assert(offsetof(CBaseCombatWeapon, m_IdealActivity) == 0x82c, "CBaseCombatWeapon::m_IdealActivity");
static_assert(offsetof(CBaseCombatWeapon, m_pWeaponInfo) == 0x840, "CBaseCombatWeapon::m_pWeaponInfo");
static_assert(offsetof(CBaseCombatWeapon, m_bReloadHudHintDisplayed) == 0x859, "CBaseCombatWeapon::m_bReloadHudHintDisplayed");
static_assert(offsetof(CBaseCombatWeapon, m_flHudHintMinDisplayTime) == 0x860, "CBaseCombatWeapon::m_flHudHintMinDisplayTime");
static_assert(offsetof(CBaseCombatWeapon, m_OnPlayerUse) == 0x868, "CBaseCombatWeapon::m_OnPlayerUse");
static_assert(offsetof(CBaseCombatWeapon, m_OnCacheInteraction) == 0x8e0, "CBaseCombatWeapon::m_OnCacheInteraction");
static_assert(sizeof(CBaseCombatWeapon) == 0x908, "CBaseCombatWeapon size");

// ---- Source 2 KeyValues (0x14 B: server.dll:0xbdfb60 Alloc / 0xbdfa00 ctor / 0xbe8220 SetString / 0xbdfeb0 AddSubKey) ----
class KeyValuesRules {
public:
    uint32_t m_iKeyName;
    int32_t m_iValue;
    int32_t m_iDataType;
    int32_t m_nFlags;
    int32_t m_nNext;

    static void* operator new(size_t nSize);
    KeyValuesRules(const char* pszName);
    void SetString(const char* pszKeyName, const char* pszValue);
    void AddSubKey(KeyValuesRules* pSubKey);
};
static_assert(sizeof(KeyValuesRules) == 0x14, "KeyValuesRules size");

extern CGameEntitySystem* g_pGameEntitySystem;
void Server_RemoveEntity(CGameEntitySystem* pEntitySystem, CBaseEntity* pEntity); // src: server.dll:0xb2b7e0
static_assert(offsetof(CGameEntitySystem, m_nNumNetworkedEntities) == 0x2064, "CGameEntitySystem::m_nNumNetworkedEntities");

// ---- CGameRules (schema server.dll.json: sizeof 0x90, 2 fields) ----
class CGameRules {
public:
    CGameRules(); // server.dll:0x85ca00

    virtual void RuleSlot0();

    virtual void RuleSlot1(); virtual void GameInit(const struct EventGameInit_t& msg); /* slot 2 (+0x10): CGameRulesGameSystem::GameInit (0x85c3a0) passes its own argument */ virtual void RuleSlot3(); virtual void RuleSlot4(const struct EventGameActivate_t& msg); /* slot 4 (+0x20): CGameRulesGameSystem passes its own argument (server.dll:0x85c680); guess: the reference type */ virtual void RuleSlot5(); virtual void RuleSlot6(); virtual void RuleSlot7(); virtual void RuleSlot8();
    virtual void RuleSlot9(); virtual void RuleSlot10();
    virtual void ShutdownEntities(void* pEvent); // src: guess - slot 11 (+0x58), forwarded by CGameRulesGameSystem at 0x85c8fb
    virtual void RuleSlot12(); virtual void RuleSlot13(); virtual void RuleSlot14(); virtual void BuildGameSessionManifest(const struct EventBuildGameSessionManifest_t& msg); /* slot 15 (+0x78): 0x85cb60 */ virtual void RuleSlot16();
    virtual void RuleSlot17(); virtual void RuleSlot18();
    // src: RTTI CGameRules vtable 0xf2b2e8, slot 19 (server.dll:0x85cae0).
    virtual ~CGameRules();
    virtual bool Init(); /* slot 20 (+0xa0): CMultiplayRules 0x899990; called after the rules are made at 0x85c3a0; public Source SDK gamerules.h */ virtual void RuleSlot21(); virtual bool Damage_IsTimeBased(int iDmgType); /* slot 22 (+0xb0): 0x899620; public Source SDK gamerules.h */ virtual bool Damage_ShouldGibCorpse(int iDmgType); /* slot 23 (+0xb8): 0x899640; public Source SDK gamerules.h */ virtual bool Damage_ShowOnHUD(int iDmgType); /* slot 24 (+0xc0): 0x899660; public Source SDK gamerules.h */
    virtual bool Damage_NoPhysicsForce(int iDmgType); /* slot 25 (+0xc8): 0x899680; public Source SDK gamerules.h */ virtual bool Damage_ShouldNotBleed(int iDmgType); /* slot 26 (+0xd0): 0x8996a0; public Source SDK gamerules.h */
    virtual int Damage_GetTimeBased();         // slot 27 (+0xd8)
    virtual int Damage_GetShouldGibCorpse();   // slot 28 (+0xe0)
    virtual int Damage_GetShowOnHud();         // slot 29 (+0xe8)
    virtual int Damage_GetNoPhysicsForce();    // slot 30 (+0xf0)
    virtual int Damage_GetShouldNotBleed();    // slot 31 (+0xf8)
    virtual bool SwitchToNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon); /* slot 32 (+0x100): 0x89a0a0; public Source SDK gamerules.h */ virtual CBaseCombatWeapon* GetNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon); /* slot 33 (+0x108): 0x899ed0; Weapon_Drop (0x8f05a0) switches to the result; public Source SDK multiplay_gamerules.cpp */ virtual void InitCollisionRules(class IPhysicsCollisionGroups* pGroups); /* slot 34 (+0x110): CPhysicsGameSystem::GameInit (0x3f67d0) passes the world's collision groups; guess: name */ virtual int DefaultFOV(); /* slot 35 (+0x118): 0x209a90 returns 90; public Source SDK gamerules.h */
    virtual const CViewVectors* GetViewVectors() const; // slot 36 (+0x120)
    virtual float GetAmmoDamage(CBaseEntity* pAttacker, CBaseEntity* pVictim, int nAmmoType); /* slot 37 (+0x128): 0x85f200; public Source SDK gamerules.h */ virtual void RuleSlot38();
    virtual bool IsMultiplayer(); // slot 39 (+0x138): CLogicAuto::Think 0x87dac0, CMultiplayRules returns true; public Source SDK gamerules.h
    virtual bool InRoundRestart(); /* slot 40 (+0x140): CLogicAuto::Think 0x87dac0; public Source SDK gamerules.h */ virtual void RuleSlot41(); virtual void RuleSlot42(); virtual void RuleSlot43(); virtual void RuleSlot44(); virtual void RuleSlot45(); virtual void RuleSlot46(); virtual void RuleSlot47();
    virtual void RuleSlot48(); virtual void RefreshSkillData(bool forceUpdate); /* slot 49 (+0x188): 0x8999c0; public Source SDK gamerules.h */ virtual void Think(); /* slot 50 (+0x190): 0x899b20; public Source SDK gamerules.h */
    virtual bool IsAllowedToSpawn(CBaseEntity* pEntity); // slot 51 (+0x198): CBaseCombatWeapon::Activate 0x7c5fe4; public Source SDK gamerules.h
    virtual void EndGameFrame(); /* slot 52 (+0x1a0): 0x85ef40, str "Unapplied multidamage left in the system"; public Source SDK gamerules.h */ virtual bool IsSkillLevel(int iLevel); /* slot 53 (+0x1a8): 0x209a60; public Source SDK gamerules.h */
    virtual int GetSkillLevel(); // slot 54 (+0x1b0): 0x209a50; public Source SDK gamerules.h
    virtual void RuleSlot55(); virtual void SetSkillLevel(int iLevel); /* slot 56 (+0x1c0): 0x209a10; public Source SDK gamerules.h */ virtual void RuleSlot57(); virtual bool FShouldSwitchWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pWeapon); /* slot 58 (+0x1d0): CBasePlayer::Weapon_Equip 0x8f0730; public Source SDK gamerules.h */
    virtual bool IsDeathmatch(); // slot 59 (+0x1d8): public Source SDK gamerules.h order (IsDeathmatch, IsTeamplay, IsCoOp, GetGameDescription, ClientConnected = slot 63); CMultiplayRules 0x951f0 returns true, CDACGameRules 0x95290 returns false
    virtual void RuleSlot60(); virtual void RuleSlot61(); virtual void RuleSlot62();
    virtual bool ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, int nArg5); // slot 63 (+0x1f8)
    virtual void RuleSlot64(); virtual void ClientDisconnected(CEntityIndex nClient, int nReason); /* slot 65 (+0x208): 0x89a130; public Source SDK gamerules.h (edict_t* there); guess: the index type */ virtual void RuleSlot66();
    virtual float FlPlayerFallDamage(CBasePlayer* pPlayer); // slot 67 (+0x218), Source SDK gamerules.h
    virtual bool FPlayerCanTakeDamage(CBasePlayer* pPlayer, CBaseEntity* pAttacker); // slot 68 (+0x220): called by 0x8dff10 with these two; public Source SDK gamerules.h
    virtual void RuleSlot69(); virtual void RuleSlot70();
    virtual int GetAutoAimMode(); /* slot 71 (+0x238): 0x70c390 compares it with 2; public Source SDK gamerules.h */ virtual void RuleSlot72(); virtual void RuleSlot73(); virtual bool FlPlayerFallDeathDoesScreenFade(CBasePlayer* pPlayer); /* slot 74 (+0x250): 0x8978cf; public Source SDK gamerules.h */ virtual bool AllowDamage(CBaseEntity* pVictim, const CTakeDamageInfo& info); /* slot 75 (+0x258): 0x7d1022; public Source SDK gamerules.h */
    virtual void PlayerSpawn(CBasePlayer* pPlayer); // slot 76 (+0x260), inferred from game_player_equip
    virtual void RuleSlot77(); virtual void RuleSlot78();
    virtual void RuleSlot79(); virtual CBaseEntity* GetPlayerSpawnSpot(CBasePlayer* pPlayer); /* slot 80 (+0x280): 0x85ce70; public Source SDK gamerules.h */ virtual bool IsSpawnPointValid(CBaseEntity* pSpot, CBasePlayer* pPlayer); /* slot 81 (+0x288): 0x85d090; public Source SDK gamerules.h */ virtual bool AllowAutoTargetCrosshair(); /* slot 82 (+0x290): CGameRules 0x951f0, CMultiplayRules 0x89a450; public Source SDK gamerules.h */ virtual bool ClientCommand(CBaseEntity* pEdict, const class CCommand& args); /* slot 83 (+0x298): 0x80222d; public Source SDK gamerules.h */ virtual void ClientSettingsChanged(CBasePlayer* pPlayer); /* slot 84 (+0x2a0): 0x84fcce; public Source SDK gamerules.h */ virtual int IPointsForKill(CBasePlayer* pAttacker, CBasePlayer* pKilled); /* slot 85 (+0x2a8): 0x89a510; public Source SDK gamerules.h */
    virtual void PlayerKilled(CBasePlayer* pVictim, const CTakeDamageInfo& info); /* slot 86 (+0x2b0): 0x89a510; public Source SDK gamerules.h */
    virtual void DeathNotice(CBasePlayer* pVictim, const CTakeDamageInfo& info); /* slot 87 (+0x2b8): 0x89a6f0; public Source SDK gamerules.h */
    virtual const char* GetDamageCustomString(const CTakeDamageInfo& info); /* slot 88 (+0x2c0): 0x89a6f0; public Source SDK gamerules.h */ virtual void RuleSlot89(); virtual void RuleSlot90();
    virtual bool CanHavePlayerItem(CBasePlayer* pPlayer, CBaseCombatWeapon* pWeapon); // slot 91 (+0x2d8): CMultiplayRules override server.dll:0x89ab50 (Source SDK gamerules.h)
    virtual int WeaponShouldRespawn(CBaseCombatWeapon* pWeapon); /* slot 92 (+0x2e0): 0x89ab30; CBaseCombatWeapon::CheckRespawn 0x7c56c0; public Source SDK gamerules.h */
    virtual float FlWeaponRespawnTime(CBaseCombatWeapon* pWeapon); // slot 93 (+0x2e8)
    virtual float FlWeaponTryRespawn(CBaseCombatWeapon* pWeapon); // slot 94 (+0x2f0), inferred from Source SDK
    virtual Vector VecWeaponRespawnSpot(CBaseCombatWeapon* pWeapon); // slot 95 (+0x2f8): 0x7c4fe0; public Source SDK gamerules.h
    virtual bool CanHaveItem(CBasePlayer* pPlayer, class CItem* pItem); /* slot 96 (+0x300): 0x87393a; public Source SDK gamerules.h */ virtual void RuleSlot97(); virtual void RuleSlot98(); virtual void RuleSlot99(); virtual void RuleSlot100(); virtual void RuleSlot101();
    virtual bool CanHaveAmmo(CBaseCombatCharacter* pPlayer, int nAmmoIndex); // slot 103, server.dll:0x85cd20
    // MSVC emits the overloads in reverse declaration order.
    virtual bool CanHaveAmmo(CBaseCombatCharacter* pPlayer, const char* pszAmmoName); // slot 102, server.dll:0x85cdd0
    virtual void RuleSlot104(); virtual void RuleSlot105(); virtual void InitDefaultAIRelationships(); /* slot 106 (+0x350): called at 0x85c680 */ virtual const char* AIClassText(int classType); /* slot 107 (+0x358): both public Source SDK gamerules.h, directly before NumEntityClasses */ virtual int NumEntityClasses(); /* slot 108 (+0x360): 0x7b95b0; returns 4; public Source SDK gamerules.h */ virtual int NumFactions(); /* slot 109 (+0x368): 0x7c04f0; returns 0; public Source SDK gamerules.h */ virtual void RuleSlot110();
    virtual void RuleSlot111();
    virtual int DeadPlayerWeapons(CBasePlayer* pPlayer); // slot 112 (+0x380): PackDeadPlayerItems 0x8e1520; public Source SDK gamerules.h
    virtual int DeadPlayerAmmo(CBasePlayer* pPlayer); // slot 113 (+0x388): PackDeadPlayerItems 0x8e1520; public Source SDK gamerules.h
    virtual int GetGameType();                 // slot 114 (+0x390)
    virtual void RuleSlot115(); virtual void RuleSlot116(); virtual void RuleSlot117(); virtual void RuleSlot118(); virtual void RuleSlot119(); virtual void RuleSlot120(); virtual void RuleSlot121(); virtual void RuleSlot122();
    virtual void RuleSlot123(); virtual void RuleSlot124();
    virtual bool PlayFootstepSounds(CBasePlayer* pPlayer); // slot 125 (+0x3e8), inferred from ladder and speed tests
    virtual bool AllowSoundscapes(); /* slot 126 (+0x3f0): Source SDK gamerules.h; CEnvSoundscape::IsEnabled calls it (server.dll:0x95df67) */ virtual void RuleSlot127(); virtual void RuleSlot128(); virtual void WeaponTraceEntity(CBaseEntity* pEntity, const Vector& vecStart, const Vector& vecEnd, uint64_t mask, CGameTrace* ptr); /* slot 129 (+0x408): 0x85f0f0; 0x8b56e0; public Source SDK gamerules.h */ virtual void CreateStandardEntities(); /* slot 130 (+0x410): called at 0x85c680; public Source SDK gamerules.h, after WeaponTraceEntity */
    virtual void RuleSlot131(); virtual void RuleSlot132(); virtual void RuleSlot133(); virtual void RuleSlot134(); virtual bool ShouldBurningPropsEmitLight(); /* slot 135 (+0x438): CBreakableProp::Ignite 0x709790; public Source SDK gamerules.h */ virtual void RuleSlot136(); virtual void CreateCustomNetworkStringTables(); /* slot 137 (+0x448): 0x85c3a0; public Source SDK gamerules.h */ virtual void MarkAchievement(class IRecipientFilter& filter, const char* pchAchievementName); /* slot 138 (+0x450): 0x85f120; public Source SDK gamerules.h */
    virtual void RuleSlot139(); virtual void RuleSlot140(); virtual void RuleSlot141(); virtual void RuleSlot142(); virtual void RuleSlot143(); virtual void RuleSlot144(); virtual bool ForcesSplitScreenPlayersOntoOwnerTeam(); /* slot 145 (+0x488): 0x8f4b40 asks it before "Forcing split screen player onto team"; guess: name */ virtual void RuleSlot146();
    virtual void RuleSlot147(); virtual void RuleSlot148(); virtual bool IsEntityCountNotEqual(int nExpected); /* slot 149 (+0x4a8): 0x85f1e0; guess: name */ virtual void RuleSlot150(); virtual CBasePlayer* PlayerFromEntity(CBaseEntity* pEntity); /* slot 151 (+0x4b8): 0x85f1b0 returns dynamic_cast<CBasePlayer*>(pEntity); guess: name */ virtual CBaseEntity* FindNamedEntity(CBaseEntity* pStart, const char* pszName, CBaseEntity* pSearching, CBaseEntity* pActivator, CBaseEntity* pCaller); /* slot 152 (+0x4c0): 0x763d4c asks it when the entity iterator by name finds nothing; guess: name */ virtual void RuleSlot153(); virtual void RuleSlot154();
    virtual CUtlStringOwned GetSaveComment(); /* slot 155 (+0x4d8): 0x85f6f0; guess: name */ virtual void RuleSlot156(); // the last slot of CGameRules (vtable 0xf2b2e8)

    char m_szQuestName[128]; // +0x8
    int32_t m_nQuestPhase; // +0x88 (schema type id of int32_t; the constructor clears 32 bits, server.dll:0x85ca9b)
};
static_assert(sizeof(CGameRules) == 0x90, "CGameRules size");
extern CGameRules* g_pGameRules;

// src: RTTI (.?AVCMemZeroOnNew@@ in server.dll, base of CMultiplayRules at +0x90);
//      zeroing allocator mixin whose operator delete frees through tier0 g_pMemAlloc.
class CMemZeroOnNew {
public:
    static void operator delete(void* pMem) {
        g_pMemAlloc->Free(pMem);
    }
};

// src: public Source SDK multiplay_gamerules.h; server.dll:0x89b7b0 (LoadVoiceCommandScript)
struct VoiceCommandMenuItem_t {
    int32_t m_iConcept;
    bool m_bShowSubtitle;
    bool m_bDistanceBasedSubtitle;
    char m_szGestureActivity[64];
};
static_assert(sizeof(VoiceCommandMenuItem_t) == 0x48, "VoiceCommandMenuItem_t size");

// ---- CMultiplayRules (schema server.dll.json: sizeof 0xc8; RTTI bases CGameRules +0x00, CMemZeroOnNew +0x90) ----
class CMultiplayRules : public CGameRules, public CMemZeroOnNew {
public:
    CUtlVector<CUtlVector<int32_t>> m_vecRuleSystems;                   // +0x90..+0xa8 (nested vector destroyed by server.dll:0x1f0ff0)
    float m_flIntermissionEndTime;                                      // +0xa8
    CUtlVector<CUtlVector<VoiceCommandMenuItem_t>> m_VoiceCommandMenus; // +0xb0..+0xc8 (nested vector destroyed by server.dll:0x1f0ff0)

    bool Init() override; // slot 20, server.dll:0x899990 (40 B)
    bool SwitchToNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) override; // slot 32, server.dll:0x89a0a0 (53 B)
    ~CMultiplayRules() override; // server.dll:0x899460 (194 B, scalar deleting dtor, slot 19)
    void PlayerSpawn(CBasePlayer* pPlayer) override; // server.dll:0x89a3d0 (126 B)
    bool PlayFootstepSounds(CBasePlayer* pPlayer) override; // server.dll:0x89af10
    float FlWeaponTryRespawn(CBaseCombatWeapon* pWeapon) override; // server.dll:0x89aa80 (109 B, slot 94)
    float FlPlayerFallDamage(CBasePlayer* pPlayer) override; // server.dll:0x89a310
    CBaseCombatWeapon* GetNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) override; // slot 33, server.dll:0x899ed0
    bool CanHavePlayerItem(CBasePlayer* pPlayer, CBaseCombatWeapon* pWeapon) override; // server.dll:0x89ab50 (175 B, slot 91; SDK multiplay_gamerules.cpp)
    // Own virtuals from slot 157 on, public Source SDK multiplay_gamerules.h.
    virtual CBasePlayer* GetDeathScorer(CBaseEntity* pKiller, CBaseEntity* pInflictor, CBaseEntity* pVictim); // slot 157 (+0x4e8), server.dll:0x89a460 (169 B)
    virtual VoiceCommandMenuItem_t* VoiceCommand(class CBaseMultiplayerPlayer* pPlayer, int iMenu, int iItem); /* slot 158 (+0x4f0): called at 0x89bea0; public Source SDK multiplay_gamerules.h */ virtual void RuleSlot159(); virtual void InitCustomResponseRulesDicts(); /* slot 160 (+0x500): empty here; called by Init (0x899990); public Source SDK multiplay_gamerules.h */ virtual void RuleSlot161();
    virtual bool UseSuicidePenalty(); // slot 162 (+0x510): 0x89a510
    virtual void GetNextLevelName(char* pszNextMap, int nBufSize, bool bForce); // slot 163 (+0x518)
    virtual void ChangeLevel();                                       // slot 164, server.dll:0x89b690; public Source SDK multiplay_gamerules.cpp
    bool FShouldSwitchWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pWeapon) override; // slot 58, server.dll:0x899cf0 (470 B); public Source SDK multiplay_gamerules.cpp
    CBaseEntity* GetPlayerSpawnSpot(CBasePlayer* pPlayer) override; // slot 80, server.dll:0x89acd0 (533 B); public Source SDK multiplay_gamerules.cpp
    bool ClientCommand(CBaseEntity* pEdict, const CCommand& args) override; // slot 83, server.dll:0x89bbf0 (729 B); public Source SDK multiplay_gamerules.cpp
    void RefreshSkillData(bool forceUpdate) override;                 // slot 49, server.dll:0x8999c0 (348 B); public Source SDK multiplay_gamerules.cpp
    void Think() override;                                            // slot 50, server.dll:0x899b20 (457 B)
    void ClientDisconnected(CEntityIndex nClient, int nReason) override;           // slot 65, server.dll:0x89a130 (467 B)
    void PlayerKilled(CBasePlayer* pVictim, const CTakeDamageInfo& info) override; // slot 86, server.dll:0x89a510 (478 B)
    void DeathNotice(CBasePlayer* pVictim, const CTakeDamageInfo& info) override;  // slot 87, server.dll:0x89a6f0 (749 B)
    bool IsSkillLevel(int iLevel) override;                           // server.dll:0x209a60 (28 B)
    void WeaponTraceEntity(CBaseEntity* pEntity, const Vector& vecStart, const Vector& vecEnd, uint64_t mask, CGameTrace* ptr) override; // server.dll:0x85f0f0 (38 B)
    bool IsEntityCountNotEqual(int nExpected);                        // server.dll:0x85f1e0 (31 B)
    float GetAmmoDamage(CBaseEntity* pAttacker, CBaseEntity* pVictim, int nAmmoType); // server.dll:0x85f200 (145 B)
    const char* GetChatPrefix(bool bTeamOnly, CBaseEntity* pPlayer);  // server.dll:0x85f2a0 (73 B)
    CUtlStringOwned GetSaveComment();                                 // server.dll:0x85f6f0 (138 B)
    int Damage_GetTimeBasedExtended();                                // server.dll:0x8995f0 (23 B)
    bool Damage_IsTimeBased(int iDmgType);                            // server.dll:0x899620 (28 B)
    bool Damage_ShouldGibCorpse(int iDmgType);                        // server.dll:0x899640 (28 B)
    bool Damage_ShowOnHUD(int iDmgType);                              // server.dll:0x899660 (28 B)
    bool Damage_NoPhysicsForce(int iDmgType);                         // server.dll:0x899680 (28 B)
    bool Damage_ShouldNotBleed(int iDmgType);                         // server.dll:0x8996a0 (28 B)
    Vector VecWeaponRespawnSpot(CBaseCombatWeapon* pWeapon) override;                // server.dll:0x89aaf0 (63 B)
    float FlItemRespawnTime();                                        // server.dll:0x89ac20 (82 B)
    QAngle VecItemRespawnSpotAngles(CBaseEntity* pItem);              // server.dll:0x89ac80 (63 B)
    bool IsMultiplayer();                                             // server.dll:0x89aef0 (24 B)
    virtual void GoToIntermission();                                  // server.dll:0x89af90 (289 B), slot 165; public Source SDK multiplay_gamerules.cpp
    void GetTaggedConVarList(KeyValuesRules* pCvarTagList);           // server.dll:0x89c5d0 (115 B)
};
static_assert(offsetof(CMultiplayRules, m_vecRuleSystems) == 0x90, "CMultiplayRules::m_vecRuleSystems");
static_assert(offsetof(CMultiplayRules, m_flIntermissionEndTime) == 0xa8, "CMultiplayRules::m_flIntermissionEndTime");
static_assert(offsetof(CMultiplayRules, m_VoiceCommandMenus) == 0xb0, "CMultiplayRules::m_VoiceCommandMenus");
static_assert(sizeof(CMultiplayRules) == 0xc8, "CMultiplayRules size");

// ---- CBaseProp (server layout; RTTI .?AVCBaseProp@@. client.dll has its own CBaseProp in client_props.h: never include both in one TU) ----
// src: schema (work/schemas/server.dll.json: CBaseProp 0x7e0, 4 fields)
class CBaseProp : public CBaseAnimating {
public:
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x708bf0; public Source SDK props.cpp
    virtual void PropSlot260(); virtual void PropSlot261(); virtual bool PropSlot262(); /* slot 262 (+0x830): 0x925930 tests the result */
    static datamap_t m_DataMap; // src: server.dll:0x117c7b0 (the map the recorded data description of CBaseProp fills; named by its entity class info)
    uint32_t m_bModelOverrodeBlockLOS;      // +0x7a0
    int32_t m_iShapeType;                   // +0x7a4
    uint32_t m_bConformToCollisionBounds;   // +0x7a8
    uint8_t m_mPreferredCatchTransform[52]; // +0x7ac..+0x7e0
};
static_assert(offsetof(CBaseProp, m_bModelOverrodeBlockLOS) == 0x7a0, "CBaseProp::m_bModelOverrodeBlockLOS");
static_assert(sizeof(CBaseProp) == 0x7e0, "CBaseProp size");
typedef CBaseProp CBasePropServer; // older spelling of this header, kept for existing sources

// src: RTTI .?AVIBreakableWithPropData@@ (16 slots: CBreakableProp vtable 0xedf418 at +0x7e0)
class IBreakableWithPropData {
public:
    // names: public Source SDK props.h; members of the bodies of CBreakableProp (0x437e40..0x437f20), uses in 0x708fa0 and 0x6e4b90
    virtual void SetDmgModBullet(float flDmgMod);    // slot 0
    virtual void SetDmgModClub(float flDmgMod);      // slot 1 (+0x08)
    virtual void SetDmgModExplosive(float flDmgMod); // slot 2 (+0x10)
    virtual void SetDmgModFire(float flDmgMod);      // slot 3 (+0x18)
    virtual float GetDmgModBullet();    // slot 4 (+0x20)
    virtual float GetDmgModClub();      // slot 5 (+0x28)
    virtual float GetDmgModExplosive(); // slot 6 (+0x30)
    virtual float GetDmgModFire();      // slot 7 (+0x38)
    virtual void SetPhysicsDamageTable(CUtlSymbolLarge iszTableName); // slot 8 (+0x40): m_iszPhysicsDamageTableName
    virtual CUtlSymbolLarge GetPhysicsDamageTable();                  // slot 9 (+0x48): 0x842f05
    virtual void SetInteraction(int nInteraction);                    // slot 10 (+0x50): sets the bit that HasInteraction tests
    virtual bool HasInteraction(int nInteraction); // slot 11 (+0x58)
    virtual void SetBasePropData(CUtlSymbolLarge iszBase); // slot 12 (+0x60): m_iszBasePropData
    virtual CUtlSymbolLarge GetBasePropData();             // slot 13 (+0x68)
    virtual void BrkSlot14();
    virtual void SetSpawnFlag8(); // src: guess - slot 15, CPhysicsPropAlias_physics_prop vtable 0xf6a5b0
};
static_assert(sizeof(IBreakableWithPropData) == 0x08, "IBreakableWithPropData size");
typedef IBreakableWithPropData IBreakableWithPropDataServer; // older spelling of this header, kept for existing sources

// src: RTTI .?AVIPlayerPickupVPhysics@@ / .?AVCDefaultPlayerPickupVPhysics@@ (11 slots: CBreakableProp vtable 0xedf3b8 at
//      +0x7e8, CRagdollProp 0xf47168 at +0x7a0). Slots 0..9 follow the Source SDK 2013 IPlayerPickupVPhysics order
//      (slot 7 returns a Vector = SDK PhysGunLaunchAngularImpulse; kept under the name its recorded override uses,
//      CBreakableProp::GetPuntImpulse 0x70f400). guess: SDK names / argument lists of the other slots.
class IPlayerPickupVPhysics {
public:
    virtual bool OnAttemptPhysGunPickup(CBasePlayer* pPhysGunUser, int reason);      // slot 0: CBreakableProp 0x70e660
    virtual CBaseEntity* OnFailedPhysGunPickup(CBasePlayer* pPhysGunUser, Vector vPhysgunPos); // slot 1
    virtual void OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason);             // slot 2: CBreakableProp 0x70f0d0, CRagdollProp 0x8c0740
    virtual void OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason);               // slot 3: CBreakableProp 0x70f2a0, CRagdollProp 0x8c08a0
    virtual bool HasPreferredCarryAnglesForPlayer(CBasePlayer* pPlayer);             // slot 4
    virtual QAngle PreferredCarryAngles();                                           // slot 5
    virtual bool ForcePhysgunOpenCone();                                             // slot 6
    virtual Vector GetPuntImpulse();                                                 // slot 7: server.dll:0x70f400 (114 B)
    virtual bool ShouldPuntUseLaunchForces(int reason);                              // slot 8
    virtual Vector PhysGunLaunchVelocity(const Vector& vecForward, float flMass);    // slot 9
    virtual bool OnPlayerPickup(CBasePlayer* pPlayer); // slot 10, src: guess - CPhysicsProp fires m_OnPlayerPickup with the player as activator
};
static_assert(sizeof(IPlayerPickupVPhysics) == 0x08, "IPlayerPickupVPhysics size");

// src: RTTI .?AVCDefaultPlayerPickupVPhysics@@ (the default bodies; the direct base of CBreakableProp / CRagdollProp / CItem)
class CDefaultPlayerPickupVPhysics : public IPlayerPickupVPhysics {
};
static_assert(sizeof(CDefaultPlayerPickupVPhysics) == 0x08, "CDefaultPlayerPickupVPhysics size");

// ---- CBreakableProp (schema server.dll.json: sizeof 0x9d8, 40 fields) ----
class CBreakableProp : public CBaseProp, public IBreakableWithPropData, public CDefaultPlayerPickupVPhysics {
public:
    virtual void PlayPuntSound(); // slot 263 (+0x838): server.dll:0x70f700; public Source SDK props.h
    virtual void PropSlot264(); virtual void PropSlot265(); virtual void PropSlot266(); virtual void PropSlot267();
    void OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason) override; // server.dll:0x70f0d0
    void OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason) override;   // server.dll:0x70f2a0
    void Ignite(float flFlameLifetime, bool bNPCOnly, float flSize, bool bCalledByLevelDesigner) override; // slot 254, server.dll:0x709790; public Source SDK props.cpp
    void Event_Killed(const CTakeDamageInfo& info) override; // slot 98, server.dll:0x70df70; public Source SDK props.cpp
    void RampToDefaultFadeScale();              // server.dll:0x70ef70 (data description name)
    void InputBreak(inputdata_t& inputdata);                     // server.dll:0x70e100; public Source SDK props.cpp
    void BreakThink();                                           // server.dll:0x70f540; public Source SDK props.cpp
    bool UpdateHealth(int iNewHealth, CBaseEntity* pActivator);  // server.dll:0x70e3d0; public Source SDK props.cpp
    void Break(CBaseEntity* pBreaker, const CTakeDamageInfo& info);                  // public Source SDK props.cpp; expanded at every call
    void Break(CBaseEntity* pBreaker, const CTakeDamageInfo& info, int nMotionType); // server.dll:0x70fa50; guess: the overload; last argument = ideal motion type of the model state (+0x39a)
    Vector GetPuntImpulse() override;           // server.dll:0x70f400 (114 B)
    CBasePlayer* HasPhysicsAttacker(float dt) override; // server.dll:0x70f480 (186 B, slot 198): m_hPhysicsAttacker if influenced within dt
    void InputSetNavIgnore(inputdata_t& inputdata); // server.dll:0x70e310 (str "InputSetNavIgnore" / "SetNavIgnore" in the class data description)

    CEntityOutput m_OnBreak;                           // +0x7f0
    CEntityOutput m_OnHealthChanged;                   // +0x818
    CEntityOutput m_OnTakeDamage;                      // +0x840
    float m_impactEnergyScale;                         // +0x868
    int32_t m_iMinHealthDmg;                           // +0x86c
    QAngle m_preferredCarryAngles;                     // +0x870
    float m_flPressureDelay;                           // +0x87c
    CBaseHandle m_hBreaker;                            // +0x880
    uint32_t m_PerformanceMode;                        // +0x884
    float m_flDmgModBullet;                            // +0x888
    float m_flDmgModClub;                              // +0x88c
    float m_flDmgModExplosive;                         // +0x890
    float m_flDmgModFire;                              // +0x894
    CUtlSymbolLarge m_iszPhysicsDamageTableName;       // +0x898
    CUtlSymbolLarge m_iszBasePropData;                 // +0x8a0
    int32_t m_iInteractions;                           // +0x8a8
    float m_flPreventDamageBeforeTime;                 // +0x8ac
    bool m_bHasBreakPiecesOrCommands;              // +0x8b0
    float m_explodeDamage;                             // +0x8b4
    uint64_t m_explodeRadius;                          // +0x8b8
    float m_explosionDelay;                         // +0x8c0
    CUtlSymbolLarge m_explosionBuildupSound;           // +0x8c8
    CUtlSymbolLarge m_explosionCustomEffect;           // +0x8d0
    CUtlSymbolLarge m_explosionCustomSound;            // +0x8d8
    CBaseHandle m_hPhysicsAttacker;                    // +0x8e0
    float m_flLastPhysicsInfluenceTime;                // +0x8e4
    bool m_bOriginalBlockLOS;                          // +0x8e8
    uint8_t m_nPhysgunState;                           // +0x8e9
    CEntityOutput m_OnPhysCannonDetach;                // +0x8f0
    CEntityOutput m_OnPhysCannonAnimatePreStarted;     // +0x918
    CEntityOutput m_OnPhysCannonAnimatePullStarted;    // +0x940
    CEntityOutput m_OnPhysCannonAnimatePostStarted;    // +0x968
    CEntityOutput m_OnPhysCannonPullAnimFinished;      // +0x990
    float m_flDefaultFadeScale;                        // +0x9b8
    CBaseHandle m_hLastAttacker;                       // +0x9bc
    CBaseHandle m_hFlareEnt;                           // +0x9c0
    bool m_bUsePuntSound;                              // +0x9c4
    CUtlSymbolLarge m_iszPuntSound;                    // +0x9c8
    bool m_noGhostCollision;                        // +0x9d0
    float m_flClothScale;                              // +0x9d4
};
static_assert(offsetof(CBreakableProp, m_OnBreak) == 0x7f0, "CBreakableProp::m_OnBreak");
static_assert(offsetof(CBreakableProp, m_bUsePuntSound) == 0x9c4, "CBreakableProp::m_bUsePuntSound");
static_assert(offsetof(CBreakableProp, m_iszPuntSound) == 0x9c8, "CBreakableProp::m_iszPuntSound");
static_assert(sizeof(CBreakableProp) == 0x9d8, "CBreakableProp size");

// src: RTTI .?AVINavObstacle@@ (10 slots: CPhysicsProp vtable 0xf6d198 at +0x9d8, CFuncNavObstruction 0xfac518 at +0x638)
class INavObstacle {
public:
    virtual int64_t GetNavObstacleEntIndex();                                                      // slot 0: CPhysicsProp 0x922080 (29 B)
    virtual void NavObstacleSlot1();                                                               // slot 1: 0xa2830 in both vtables
    virtual void NavObstacleSlot2();                                                               // slot 2: 0xb2c80 in both vtables
    virtual void GetObstacleExtent(Vector* pMins, Vector* pMaxs);                                  // slot 3 (+0x18): CPhysicsProp 0x927710, CFuncNavObstruction 0xa02500 go on to the collision property's WorldSpaceAABB (0x721740); guess: name
    virtual void GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng);   // slot 4: CPhysicsProp 0x927720, CFuncNavObstruction 0xa02520 (236 B)
    virtual void NavObstacleSlot5();                                                               // slot 5: 0x95180 (empty)
    virtual int GetObstacleType();                                                                // slot 6 (+0x30): CPhysicsProp 0x9220a0 returns the int at +0x1fc of the interface, CFuncNavObstruction 0xa1640 returns 1; 0xa1b850 branches on 1 to 4. guess: name
    virtual void NavObstacleSlot7();                                                               // slot 7: 0x95290
    virtual bool IsNavObstructionEnabled();                                                        // slot 8 (+0x40): called by CFuncNavObstruction::GetObstacleBounds; CPhysicsProp 0x927640, CFuncNavObstruction 0xa024e0
    virtual float GetObstacleHeight();                                                             // slot 9: CPhysicsProp 0x9275f0, CFuncNavObstruction 0xa024f0
};
static_assert(sizeof(INavObstacle) == 0x08, "INavObstacle size");

// ---- CPhysicsProp (schema server.dll.json: sizeof 0xbe0, 35 fields) ----
class CPhysicsProp : public CBreakableProp, public INavObstacle {
public:
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x9287b0; public Source SDK props.cpp
    int32_t DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags); // slot 84, server.dll:0x9289b0; public Source SDK props.cpp
    void UseInput(void* pInputData) override; // slot 115, server.dll:0x926ae0 (366 B); public Source SDK props.cpp CPhysicsProp::Use
    void UpdateOnRemove() override; // slot 10, server.dll:0x924750
    void OnRestore() override; // slot 17, server.dll:0x925250
    int CalculateObstacleType(); // server.dll:0x927490; guess: name
    static datamap_t m_DataMap; // src: server.dll:0x11d6130 (the map the recorded data description of CPhysicsProp fills; named by its entity class info)
    void ClearFlagsThink(); // server.dll:0x927810 (data description 0x9231c0); public Source SDK props.cpp
    bool OnPlayerPickup(CBasePlayer* pPlayer) override; // server.dll:0x926c50, secondary vtable 0xf6d1f0 slot 10
    void SetSpawnFlag8() override; // server.dll:0x925b10
    void InputSetAutoConvertBackFromDebris(inputdata_t& inputdata); // server.dll:0x925930 (data description name)
    CPhysicsProp(); // server.dll:0x924330 (schema class ops 0x92b310, 0x92b400)
    // src: script binding names in the class description builder server.dll:0x445e00 (#func strings)
    void EnableMotion();                                                              // server.dll:0x925d60
    void CheckRemoveRagdolls();                                                       // server.dll:0x709fa0; public Source SDK props.cpp
    void ScriptDisableMotion();                                                       // server.dll:0x8d0e20
    void ScriptSetDynamicVsDynamicContinuous(bool bIsDynamicVsDynamicContinuousEnabled); // server.dll:0x095180
    bool IsRestingOnMotionDisabledProps(); // server.dll:0x926cd0 guess: name

    int64_t GetNavObstacleEntIndex() override;                                                     // server.dll:0x922080 (29 B)
    void GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng) override;  // server.dll:0x927720 (236 B)
    float GetObstacleHeight() override; // src: guess - server.dll:0x9275f0, world-space Z span

    CEntityOutput m_MotionEnabled;                     // +0x9e0
    CEntityOutput m_OnAwakened;                        // +0xa08
    CEntityOutput m_OnAwake;                           // +0xa30
    CEntityOutput m_OnAsleep;                          // +0xa58
    CEntityOutput m_OnPhysGunPickup;                   // +0xa80
    CEntityOutput m_OnPhysGunPunt;                     // +0xaa8
    CEntityOutput m_OnPhysGunOnlyPickup;               // +0xad0
    CEntityOutput m_OnPhysGunDrop;                     // +0xaf8
    CEntityOutput m_OnPlayerUse;                       // +0xb20
    CEntityOutput m_OnPlayerPickup;                    // +0xb48
    CEntityOutput m_OnOutOfWorld;                      // +0xb70
    float m_massScale;                                 // +0xb98
    float m_inertiaScale;                              // +0xb9c
    int32_t m_damageType;                              // +0xba0
    int32_t m_damageToEnableMotion;                    // +0xba4
    float m_flForceToEnableMotion;                     // +0xba8
    uint32_t m_breakableType;                          // +0xbac
    bool m_bThrownByPlayer;                            // +0xbb0
    bool m_bDroppedByPlayer;                           // +0xbb1
    bool m_bTouchedByPlayer;                           // +0xbb2
    bool m_bFirstCollisionAfterLaunch;                 // +0xbb3
    int32_t m_iExploitableByPlayer;                    // +0xbb4
    bool m_bHasBeenAwakened;                           // +0xbb8
    uint8_t m_bIsOverrideProp[3];                      // +0xbb9
    float m_fNextCheckDisableMotionContactsTime;       // +0xbbc
    int32_t m_iInitialGlowState;                       // +0xbc0
    int32_t m_nGlowRange;                              // +0xbc4
    int32_t m_nGlowRangeMin;                           // +0xbc8
    uint32_t m_glowColor;                              // +0xbcc
    bool m_bForceNavIgnore;                            // +0xbd0
    bool m_bShouldAutoConvertBackFromDebris;           // +0xbd1
    bool m_bMuteImpactEffects;                         // +0xbd2
    int32_t m_nImpactEffectFlags;                      // +0xbd4
    bool m_bAcceptDamageFromHeldObjects;               // +0xbd8
    bool m_bAwake;                                     // +0xbd9
    int32_t m_nCollisionGroupOverride;                 // +0xbdc
};
static_assert(offsetof(CPhysicsProp, m_MotionEnabled) == 0x9e0, "CPhysicsProp::m_MotionEnabled");
static_assert(offsetof(CPhysicsProp, m_OnPlayerPickup) == 0xb48, "CPhysicsProp::m_OnPlayerPickup");
static_assert(offsetof(CPhysicsProp, m_bTouchedByPlayer) == 0xbb2, "CPhysicsProp::m_bTouchedByPlayer");
static_assert(sizeof(CPhysicsProp) == 0xbe0, "CPhysicsProp size");
DECLARE_ENTITY_CLASS_ALIAS(physics_prop, CPhysicsProp); // RTTI; schema class ops 0x92b310
// src: RTTI .?AVCPhysicsPropOverride@@; schema (sizeof 0xbe0, no fields); schema class ops 0x92b400
class CPhysicsPropOverride : public CPhysicsProp {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
};

// src: guess - server.dll:0x865140 tears down the embedded glow property.
void RagdollGlowDestroy(void* pGlow, bool bImmediate);

// ---- CRagdollProp (schema server.dll.json: sizeof 0x960, 28 fields) ----
class CRagdollProp : public CBaseAnimating, public CDefaultPlayerPickupVPhysics {
public:
    static datamap_t m_DataMap; // src: server.dll:0x11bf8e0 (the map the recorded data description of CRagdollProp fills; named by its entity class info)
    CRagdollProp(); // server.dll:0x8bfda0 (schema class ops 0x8c8c40, 0x441890)
    void DrawDebugGeometryOverlays(uint64_t nDebugBits) override; // slot 13, server.dll:0x8c3ef0; public Source SDK physics_prop_ragdoll.cpp
    int32_t DrawDebugTextOverlays(uint64_t nDebugBits, uint32_t nFlags); // slot 84, server.dll:0x8c3d70; public Source SDK physics_prop_ragdoll.cpp
    int OnTakeDamage(const CTakeDamageInfo& info) override; // slot 96, server.dll:0x8c1f80; public Source SDK physics_prop_ragdoll.cpp
    void Teleport(const Vector* newPosition, const QAngle* newAngles, const Vector* newVelocity) override; // slot 134, server.dll:0x8c2140; public Source SDK physics_prop_ragdoll.cpp
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // guess: name (inlined into op 0 of the class ops)
    void UpdateOnRemove() override;               // server.dll:0x8bfd40
    void InputEnableMotion(inputdata_t& inputdata);  // server.dll:0x8c7570 (data description 0x8bd640)
    void InputDisableMotion(inputdata_t& inputdata); // server.dll:0x8c7600 (data description 0x8bd640)
    void SetDebrisThink();                           // server.dll:0x8c1cb0 (data description 0x8bd640); public Source SDK physics_prop_ragdoll.cpp
    void ClearFlagsThink();                          // server.dll:0x8c1b10 (data description 0x8bd640); public Source SDK physics_prop_ragdoll.cpp
    void ClearPrimaryActivationState();           // src: guess - server.dll:0x8c7640 clears flag at +0x8b0
    void ClearSecondaryActivationState();         // src: guess - server.dll:0x8c7ff0 clears flag at +0x8c8
    void PreSave();                                // server.dll:0x8bf910 (72 B)
    void OnPhysGunPickup(CBasePlayer* pPhysGunUser, int reason) override; // server.dll:0x8c0740
    void OnPhysGunDrop(CBasePlayer* pPhysGunUser, int reason) override;   // server.dll:0x8c08a0
    Vector GetPuntImpulse() override;              // server.dll:0x8c1bb0
    void Spawn();                                  // server.dll:0x8bf3d0 (93 B)
    void ModifyOrAppendCriteria(void* pSet);       // server.dll:0x8c06b0 (131 B)

    void InitRagdollFromRecord(void* pRecord);     // server.dll:0x8bf510
    void ActivateRagdoll();                        // server.dll:0x8c34a0
    void SetupRagdollCollisions();                 // server.dll:0x8c2bc0

    ragdoll_t m_ragdoll;                           // +0x7a8
    uint64_t m_bStartDisabled;                     // +0x7e0
    CUtlVectorRaw m_ragPos;                        // +0x7e8
    CUtlVectorRaw m_ragAngles;                     // +0x800
    CBaseHandle m_hRagdollSource;                  // +0x818
    uint32_t m_lastUpdateTickCount;                // +0x81c
    bool m_allAsleep;                              // +0x820
    uint8_t m_bFirstCollisionAfterLaunch[3];       // +0x821
    CBaseHandle m_hDamageEntity;                   // +0x824
    CBaseHandle m_hKiller;                         // +0x828
    CBaseHandle m_hPhysicsAttacker;                // +0x82c
    float m_flLastPhysicsInfluenceTime;            // +0x830
    float m_flFadeOutStartTime;                    // +0x834
    float m_flFadeTime;                            // +0x838
    Vector m_vecLastOrigin;                        // +0x83c
    float m_flAwakeTime;                           // +0x848
    float m_flLastOriginChangeTime;                // +0x84c
    int64_t m_nBloodColor;                         // +0x850
    CUtlSymbolLarge m_strSourceClassName;          // +0x858
    uint32_t m_bHasBeenPhysgunned;                 // +0x860
    float m_flBlendWeight;                         // +0x864
    uint32_t m_bDiscoverable;                      // +0x868
    float m_flDefaultFadeScale;                    // +0x86c
    CUtlVectorRaw m_ragdollMins;                   // +0x870
    CUtlVectorRaw m_ragdollMaxs;                   // +0x888
    bool m_bShouldDeleteActivationRecord;          // +0x8a0
    uint8_t m_bDeleteRecordAlign[7];               // +0x8a1
    void* m_pActivationRecord;                     // +0x8a8
    uint8_t m_ActivationRecordRest[96];            // +0x8b0..+0x910
    uint8_t m_bValidatePoweredRagdollPose[64];     // +0x910..+0x950
    uint8_t m_sUniqueHammerID[16];                 // +0x950..+0x960
};
static_assert(offsetof(CRagdollProp, m_ragdoll) == 0x7a8, "CRagdollProp::m_ragdoll");
static_assert(offsetof(CRagdollProp, m_strSourceClassName) == 0x858, "CRagdollProp::m_strSourceClassName");
static_assert(offsetof(CRagdollProp, m_bShouldDeleteActivationRecord) == 0x8a0, "CRagdollProp::m_bShouldDeleteActivationRecord");
static_assert(offsetof(CRagdollProp, m_pActivationRecord) == 0x8a8, "CRagdollProp::m_pActivationRecord");
static_assert(sizeof(CRagdollProp) == 0x960, "CRagdollProp size");
DECLARE_ENTITY_CLASS_ALIAS(physics_prop_ragdoll, CRagdollProp); // RTTI; schema class ops 0x8c8c40

// ---- CConstraintAnchor (schema server.dll.json: sizeof 0x7a8, 1 field; RTTI vtable 0xf4c488) ----
class CConstraintAnchor : public CBaseAnimating {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0

    float m_massScale = 1.0f; // +0x7a0 (1.0 from the inline constructor in the schema class ops 0x8afb00)
};
static_assert(offsetof(CConstraintAnchor, m_massScale) == 0x7a0, "CConstraintAnchor::m_massScale");
static_assert(sizeof(CConstraintAnchor) == 0x7a8, "CConstraintAnchor size");

// ---- CAISound (schema server.dll.json: sizeof 0x460, 6 fields; RTTI vtable 0xf7c448) ----
class CAISound : public CPointEntity {
public:
    // guess: constructor body with assignments (the shipped inline constructor in the schema class ops 0x956850 stores the
    //        string member first, then context/volume, duration, index)
    CAISound() {
        m_iszProxyEntityName = CUtlSymbolLarge(); // the shared CUtlSymbolLarge has no zeroing default constructor (the SDK one has)
        m_iSoundContext = 0;
        m_iVolume = 0;
        m_flDuration = 0.3f;
        m_iSoundIndex = -1;
    }
    CSchemaClassBinding* Schema_DynamicBinding() override; // slot 0
    void InputInsertSound(inputdata_t& inputdata); // server.dll:0x9562f0 (data description 0x955e70)
    void InputEmitAISound(inputdata_t& inputdata); // server.dll:0x956460
    void InputStopAISound(inputdata_t& inputdata); // server.dll:0x9566f0

    int32_t m_iSoundType;                    // +0x440 (not initialised by the constructor)
    int32_t m_iSoundContext;                 // +0x444
    int32_t m_iVolume;                       // +0x448
    int32_t m_iSoundIndex;                   // +0x44c
    float m_flDuration;                      // +0x450
    CUtlSymbolLarge m_iszProxyEntityName;    // +0x458
};
static_assert(offsetof(CAISound, m_flDuration) == 0x450, "CAISound::m_flDuration");
static_assert(sizeof(CAISound) == 0x460, "CAISound size");
