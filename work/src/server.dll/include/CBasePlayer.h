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

#include "../../../include/source2/client_entities.h"
#include "../../../include/source2/gameentitysystem.h"
#include "../../../include/source2/server_fog.h"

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
    void* m_pReserved20;      // +0x20
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInSimulation;     // +0x30
    bool m_bTimeValid;        // +0x31
    const char* m_pszMapName; // +0x38
    void* m_pReserved40;      // +0x40
    void* m_pReserved48;      // +0x48
    int32_t m_nPaused;        // +0x50
    int32_t m_nReserved54;    // +0x54
    int32_t m_nMaxEdicts;     // +0x58

    float GetCurTime() const {
        if (!m_bTimeValid && !m_bInSimulation && m_pfnInit) {
            m_pfnInit(1);
        }
        return m_flCurTime;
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

// ---- Source 2 Entity I/O variant_t (16 B) & CEntityOutput (40 B) ----
struct variant_t {
    union {
        void* m_pData;
        const char* m_pszString;
        uint64_t m_u64;
    };
    uint16_t m_type;
    uint16_t m_flags;
    uint32_t m_nReserved;

    variant_t() {
        m_type = 0;
        m_flags = 0;
        m_u64 = 0;
    }
    ~variant_t() {
        if (m_flags & 1u) {
            g_pMemAlloc->Free(m_pData);
        }
    }
};
static_assert(offsetof(variant_t, m_type) == 0x08, "variant_t::m_type");
static_assert(offsetof(variant_t, m_flags) == 0x0a, "variant_t::m_flags");
static_assert(sizeof(variant_t) == 0x10, "variant_t size");

class CEntityOutput {
public:
    void FireOutput(CBaseEntity* pActivator, CBaseEntity* pCaller, const variant_t* pValue, float flDelay); // server.dll:0xb34c20

    uint64_t m_OutputActions[5];
};
static_assert(sizeof(CEntityOutput) == 40, "CEntityOutput size");

// ---- Source 2 CEntityByClassnameIterator (server.dll:0xb1c8f0 ctor / 0xb2a3f0 Next) ----
class CEntityByClassnameIterator {
public:
    CEntityByClassnameIterator(CBaseEntity* pStart, const char* pszClassname, int nArg3, int nArg4);
    CBaseEntity* Next();

    uint64_t m_aIterFields[6];
};
static_assert(sizeof(CEntityByClassnameIterator) == 0x30, "CEntityByClassnameIterator size");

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
};
static_assert(offsetof(CViewVectors, m_vHullMin) == 0x0c, "CViewVectors::m_vHullMin");
static_assert(offsetof(CViewVectors, m_vDuckHullMin) == 0x24, "CViewVectors::m_vDuckHullMin");
static_assert(offsetof(CViewVectors, m_vObsHullMin) == 0x48, "CViewVectors::m_vObsHullMin");
static_assert(sizeof(CViewVectors) == 0x60, "CViewVectors size");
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
void CollisionProp_SetSolidParams(CCollisionProperty* pProp, int nSolid, int nFlags, int nExtra); // server.dll:0x8044c0
bool CollisionProp_UpdateCollision(CCollisionProperty* pProp);                                     // server.dll:0x804db0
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
class IPlayerEquipItem {
public:
    virtual void ItemSlot0(); virtual void ItemSlot1(); virtual void ItemSlot2(); virtual void ItemSlot3();
    virtual int GetItemType(); // slot 4 (+0x20)
};

class IPlayerVehicle {
public:
    virtual void VSlot0(); virtual void VSlot1(); virtual void VSlot2(); virtual void VSlot3();
    virtual void VSlot4(); virtual void VSlot5(); virtual void VSlot6(); virtual void VSlot7();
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

class IChoreoEventCallback {
public:
    virtual ~IChoreoEventCallback() {}
};
static_assert(sizeof(IChoreoEventCallback) == 0x08, "IChoreoEventCallback size");

struct CTakeDamageInfo {
    uint64_t m_pVTable;       // +0x00
    Vector m_vecDamageForce;  // +0x08
    Vector m_vecDamagePos;    // +0x14
    Vector m_vecReportedPos;  // +0x20
    Vector m_vecDamageDir;    // +0x2c
    CBaseHandle m_hInflictor; // +0x38
    CBaseHandle m_hAttacker;  // +0x3c
    CBaseHandle m_hWeapon;    // +0x40
    float m_flDamage;         // +0x44
};
static_assert(offsetof(CTakeDamageInfo, m_flDamage) == 0x44, "CTakeDamageInfo::m_flDamage");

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
class CBasePlayer;
class CTriggerCamera;
class CChoreoScene;
class CChoreoEvent;
class CBaseFlex;
class CDAC_ModifierManager;

// ---- Source 2 ConVar (tier1/convar.h — verified in server.dll:0x85f270, 0x89af20, 0x89b6c3, 0x8ef110) ----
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
};
static_assert(offsetof(ConVar, m_pParent) == 0x38, "ConVar::m_pParent");
static_assert(offsetof(ConVar, m_pszString) == 0x48, "ConVar::m_pszString");
static_assert(offsetof(ConVar, m_fValue) == 0x54, "ConVar::m_fValue");
static_assert(offsetof(ConVar, m_nValue) == 0x58, "ConVar::m_nValue");

// ---- CBaseEntity (schema server.dll.json: sizeof 0x440, 81 fields) ----
class CBaseEntity : public CGameEntity {
public:
    virtual void EntSlot1(); virtual void EntSlot2(); virtual void EntSlot3(); virtual void EntSlot4(); virtual void EntSlot5(); virtual void EntSlot6(); virtual void EntSlot7(); virtual void EntSlot8();
    virtual void EntSlot9(); virtual void EntSlot10(); virtual void EntSlot11(); virtual void EntSlot12(); virtual void EntSlot13(); virtual void EntSlot14(); virtual void EntSlot15(); virtual void EntSlot16();
    virtual void EntSlot17();
    virtual uint32_t GetHierarchyTransmitFlags(); // slot 18 (+0x90)
    virtual void EntSlot19();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 20 (+0xa0)
    virtual void EntSlot21(); virtual void EntSlot22(); virtual void EntSlot23(); virtual void EntSlot24();
    virtual void EntSlot25(); virtual void EntSlot26();
    virtual CCollisionProperty* GetCollisionProp(); // slot 27 (+0xd8)
    virtual void EntSlot28(); virtual void EntSlot29(); virtual void EntSlot30(); virtual void EntSlot31(); virtual void EntSlot32();
    virtual void EntSlot33(); virtual void EntSlot34(); virtual void EntSlot35(); virtual void EntSlot36(); virtual void EntSlot37(); virtual void EntSlot38(); virtual void EntSlot39(); virtual void EntSlot40();
    virtual void EntSlot41(); virtual void EntSlot42(); virtual void EntSlot43(); virtual void EntSlot44(); virtual void EntSlot45(); virtual void EntSlot46();
    virtual bool IsAnimatingModel(); // slot 47 (+0x178)
    virtual void EntSlot48();
    virtual void EntSlot49(); virtual void EntSlot50();
    virtual int Classify(); // slot 51 (+0x198)
    virtual void EntSlot52(); virtual void EntSlot53(); virtual void EntSlot54();
    virtual void SetObjectCollisionBox(); // slot 55 (+0x1b8)
    virtual void EntSlot56();
    virtual void EntSlot57(); virtual void EntSlot58(); virtual void EntSlot59();
    virtual void OnItemSelected(int nIdx, IPlayerEquipItem** ppItems); // slot 60 (+0x1e0)
    virtual void EntSlot61(); virtual void EntSlot62(); virtual void EntSlot63(); virtual void EntSlot64();
    virtual Vector WorldSpaceCenter(); // slot 65 (+0x208)
    virtual void EntSlot66();
    virtual void UpdateTransmitState(); // slot 67 (+0x218)
    virtual void EntSlot68();
    virtual void MarkForTransmit(void* pInfo, bool bForce); // slot 69 (+0x228)
    virtual void EntSlot70(); virtual void EntSlot71(); virtual void EntSlot72(); virtual void EntSlot73();
    virtual void EntSlot74(); virtual void EntSlot75(); virtual void EntSlot76(); virtual void EntSlot77(); virtual void EntSlot78(); virtual void EntSlot79(); virtual void EntSlot80(); virtual void EntSlot81();
    virtual void EntSlot82(); virtual void EntSlot83(); virtual void EntSlot84(); virtual void EntSlot85(); virtual void EntSlot86(); virtual void EntSlot87(); virtual void EntSlot88(); virtual void EntSlot89();
    virtual void EntSlot90(); virtual void EntSlot91(); virtual void EntSlot92(); virtual void EntSlot93(); virtual void EntSlot94(); virtual void EntSlot95(); virtual void EntSlot96(); virtual void EntSlot97();
    virtual void EntSlot98(); virtual void EntSlot99(); virtual void EntSlot100(); virtual void EntSlot101(); virtual void EntSlot102(); virtual void EntSlot103(); virtual void EntSlot104(); virtual void EntSlot105();
    virtual void OnTargetTriggered(void* pArg); // slot 106 (+0x350)
    virtual void EntSlot107(); virtual void EntSlot108(); virtual void EntSlot109(); virtual void EntSlot110(); virtual void EntSlot111(); virtual void EntSlot112(); virtual void EntSlot113();
    virtual void Use(CBaseEntity* pActivator, CBaseEntity* pCaller, int useType, float value); // slot 114 (+0x390)
    virtual void UseInput(void* pInputData);                                                   // slot 115 (+0x398)
    virtual void EntSlot116(); virtual void EntSlot117();
    virtual void Touch(CBaseEntity* pOther); // slot 118 (+0x3b0)
    virtual void EntSlot119(); virtual void EntSlot120();
    virtual void Blocked(CBaseEntity* pOther); // slot 121 (+0x3c8)
    virtual void EntSlot122(); virtual void EntSlot123(); virtual void EntSlot124();
    virtual void PhysicsSimulate(); // slot 125 (+0x3e8)
    virtual void EntSlot126();
    virtual void PrePhysicsSimulate(); // slot 127 (+0x3f8)
    virtual void EntSlot128(); virtual void EntSlot129();
    virtual void EntSlot130(); virtual void EntSlot131(); virtual void EntSlot132(); virtual void EntSlot133(); virtual void EntSlot134(); virtual void EntSlot135(); virtual void EntSlot136(); virtual void EntSlot137();
    virtual void EntSlot138();
    virtual int BloodColor();                  // slot 139 (+0x458)
    virtual const char* GetBloodEffectName();  // slot 140 (+0x460)
    virtual void EntSlot141(); virtual void EntSlot142(); virtual void EntSlot143(); virtual void EntSlot144(); virtual void EntSlot145();
    virtual bool IsAlive(); // slot 146 (+0x490)
    virtual bool IsPlayer(); // slot 147 (+0x498)
    virtual void EntSlot148(); virtual void EntSlot149();
    virtual bool IsMarkedForDeletion(); // slot 150 (+0x4b0)
    virtual void EntSlot151(); virtual void EntSlot152(); virtual void EntSlot153(); virtual void EntSlot154(); virtual void EntSlot155();
    virtual CBasePlayer* MyCombatCharacterPointer(); // slot 156 (+0x4e0)
    virtual void EntSlot157(); virtual void EntSlot158(); virtual void EntSlot159(); virtual void EntSlot160(); virtual void EntSlot161(); virtual void EntSlot162(); virtual void EntSlot163();
    virtual void EntSlot164();
    virtual void SetHealth(int nHealth); // slot 165 (+0x528)
    virtual void EntSlot166(); virtual void EntSlot167(); virtual void EntSlot168(); virtual void EntSlot169(); virtual void EntSlot170(); virtual void EntSlot171();
    virtual Vector EyePosition(); // slot 172 (+0x560)
    virtual const QAngle& EyeAngles(); // slot 173 (+0x568)
    virtual void EntSlot174(); virtual void EntSlot175(); virtual void EntSlot176();
    virtual Vector BodyTarget(const Vector& posSrc, bool bNoisy); // slot 177 (+0x588)
    virtual void EntSlot178();
    virtual const Vector& GetViewOffset(); // slot 179 (+0x598)
    virtual Vector GetSmoothedVelocity(); // slot 180 (+0x5a0)
    virtual Vector GetVelocityAt(bool bFlag); // slot 181 (+0x5a8)
    virtual void EntSlot182(); virtual void EntSlot183(); virtual void EntSlot184(); virtual void EntSlot185(); virtual void EntSlot186(); virtual void EntSlot187(); virtual void EntSlot188();
    virtual void EntSlot189(); virtual void EntSlot190(); virtual void EntSlot191(); virtual void EntSlot192(); virtual void EntSlot193(); virtual void EntSlot194(); virtual void EntSlot195();
    virtual void SetEffects(int nEffects); // slot 196 (+0x620)
    virtual void EntSlot197(); virtual void EntSlot198(); virtual void EntSlot199(); virtual void EntSlot200(); virtual void EntSlot201(); virtual void EntSlot202(); virtual void EntSlot203(); virtual void EntSlot204();
    virtual void EntSlot205(); virtual void EntSlot206(); virtual void EntSlot207(); virtual void EntSlot208(); virtual void EntSlot209(); virtual void EntSlot210();
    virtual void SendSoundUpdate(); // slot 211 (+0x698)

    void CalcAbsoluteVelocity();                                                        // server.dll:0x7dcf30
    void SetThink(void (*pfnThink)(), float flNextThink, const char* pszContext, void* pCtx); // server.dll:0x3a5850
    void SetNextThink(float flThinkTime, const char* pszContext);                       // server.dll:0x3a5ac0
    void SetAbsVelocity(const Vector& vecVel);                                          // server.dll:0x3acbb0
    void BaseSpawn();                                                                   // server.dll:0x7d06f0
    void BasePostSpawn(CEntityKeyValues* pKV);                                          // server.dll:0x7d94a0
    void BaseUpdateTransmitState();                                                     // server.dll:0x3a40a0
    int32_t* QueryEntIndex(int32_t* pOutIndex);                                         // server.dll:0xb18d20
    void BaseModifyOrAppendCriteria(void* pSet);                                        // server.dll:0x3ad490

    Vector GetEyePositionCopy();                                                        // server.dll:0x0a2230 (27 B)
    Vector GetWorldSpaceCenterCopy();                                                   // server.dll:0x0a2400 (27 B)
    Vector GetBaseVelocityCopy();                                                       // server.dll:0x0a21f0 (30 B)
    void* GetTransmitComponentData(void* pOut, void* pArg);                             // server.dll:0x0a2770 (33 B)
    const QAngle& GetAbsAnglesRef();                                                    // server.dll:0x0a2260 (34 B)
    void NotifyNetworkStateChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain);    // server.dll:0x0a3ba0 (36 B)
    bool HasNonZeroVelocity();                                                          // server.dll:0x3a96d0 (43 B)
    int GetDefaultBloodColor();                                                         // server.dll:0x3aba90 (45 B)
    void PreSaveHierarchy();                                                            // server.dll:0x3ad1f0 (70 B)
    void DispatchTouch(CBaseEntity* pOther);                                            // server.dll:0x3a41c0 (78 B)
    void DispatchBlocked(CBaseEntity* pOther);                                          // server.dll:0x7d6050 (78 B)
    void WakePhysics(float flWakeTime);                                                 // server.dll:0x7d7510 (78 B)
    void* GetPhysicsObject();                                                           // server.dll:0x70f930 (80 B)
    void FireOnBreakScript(void* pUnused1, void* pUnused2, CBaseEntity* pBreaker);      // server.dll:0x437f30 (90 B)
    void DispatchUseInput(void* pInputData);                                            // server.dll:0x7d60e0 (93 B)
    uint32_t GetHierarchyTransmitFlagsImpl();                                           // server.dll:0x380a80 (106 B)
    Vector WorldSpaceCenterImpl();                                                      // server.dll:0x0a26f0 (117 B)
    void PhysicsSimulateProfiled();                                                     // server.dll:0x8baa00 (148 B)
    bool ShouldCollideWith(CBaseEntity* pOther);                                        // server.dll:0x0a2350 (168 B)

    CBodyComponentServer* m_CBodyComponent; // +0x38
    CNetworkTransmitComponent m_NetworkTransmitComponent; // +0x40 (320 B)
    CUtlVectorRaw m_aThinkFunctions; // +0x180
    int32_t m_iCurrentThinkContext; // +0x198
    int32_t m_nLastThinkTick; // +0x19c
    CGameSceneNode* m_pGameSceneNode; // +0x1a0
    int64_t m_isSteadyState; // +0x1a8
    float m_flLastNetworkChangeTime; // +0x1b0
    uint8_t m_lastNetworkChangeRest[12]; // +0x1b4
    CUtlVectorRaw m_ResponseContexts; // +0x1c0
    CUtlSymbolLarge m_iszResponseContext; // +0x1d8
    void (*m_pfnTouch)(CBaseEntity*, CBaseEntity*); // +0x1e0
    void* m_pfnThink; // +0x1e8
    void (*m_pfnBlocked)(CBaseEntity*, CBaseEntity*); // +0x1f0
    void* m_pfnUse; // +0x1f8
    int32_t m_iHealth; // +0x200
    int32_t m_iMaxHealth; // +0x204
    uint8_t m_lifeState; // +0x208
    uint8_t m_takedamage; // +0x209
    bool m_bIsNPC; // +0x20a
    bool m_bIsDACNPC; // +0x20b
    uint8_t m_MoveCollide; // +0x20c
    uint8_t m_MoveType; // +0x20d
    int8_t m_nWaterTouch; // +0x20e
    int8_t m_nSlimeTouch; // +0x20f
    bool m_bRestoreInHierarchy; // +0x210
    uint64_t m_target; // +0x218
    float m_flMoveDoneTime; // +0x220
    CBaseHandle m_hDamageFilter; // +0x224
    int64_t m_iszDamageFilterName; // +0x228
    float m_flAnimTime; // +0x230
    float m_flSimulationTime; // +0x234
    float m_flCreateTime; // +0x238
    bool m_bClientSideRagdoll; // +0x23c
    uint8_t m_ubInterpolationFrame; // +0x23d
    uint8_t m_PreStasisMoveType; // +0x23e
    uint8_t m_iTeamNum; // +0x23f
    int64_t m_iGlobalname; // +0x240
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
    int8_t m_nWaterLevel; // +0x331
    bool m_bSimulatedEveryTick; // +0x332
    bool m_bAnimatedEveryTick; // +0x333
    int8_t m_nMinCPULevel; // +0x334
    int8_t m_nMaxCPULevel; // +0x335
    int8_t m_nMinGPULevel; // +0x336
    int8_t m_nMaxGPULevel; // +0x337
    int8_t m_iTextureFrameIndex; // +0x338
    bool m_bSessionPersister; // +0x339
    bool m_bDisableLowViolence; // +0x33a
    int8_t m_nWaterType; // +0x33b
    int32_t m_iEFlags; // +0x33c
    uint8_t m_DamageModifiers[48]; // +0x340
    CEntityOutput m_OnUser1; // +0x370
    CEntityOutput m_OnUser2; // +0x398
    CEntityOutput m_OnUser3; // +0x3c0
    CEntityOutput m_OnUser4; // +0x3e8
    int32_t m_iInitialTeamNum; // +0x410
    float m_flNavIgnoreUntilTime; // +0x414
    Vector m_vecAngVelocity; // +0x418
    float m_flGroundChangeTime; // +0x424
    float m_flGravity; // +0x428
    bool m_bNetworkQuantizeOriginAndAngles; // +0x42c
    uint8_t m_bLagCompensate[3]; // +0x42d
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

class CPointEntity : public CBaseEntity {};
static_assert(sizeof(CPointEntity) == 0x440, "CPointEntity size");

class CServerOnlyEntity : public CBaseEntity {};
static_assert(sizeof(CServerOnlyEntity) == 0x440, "CServerOnlyEntity size");

class CLogicalEntity : public CServerOnlyEntity {};
static_assert(sizeof(CLogicalEntity) == 0x440, "CLogicalEntity size");

// ---- CAmbientGeneric (schema server.dll.json: sizeof 0x4d8, 11 fields) ----
class CAmbientGeneric : public CPointEntity {
public:
    uint32_t m_radius;              // +0x440
    float m_flMaxRadius;            // +0x444
    int32_t m_iSoundLevel;          // +0x448
    uint8_t m_dpv[100];             // +0x44c
    uint8_t m_fActive;              // +0x4b0
    uint8_t m_fLooping[7];          // +0x4b1
    CUtlSymbolLarge m_iszSound;     // +0x4b8
    uint64_t m_sSourceEntName;      // +0x4c0
    CBaseHandle m_hSoundSource;     // +0x4c8
    int32_t m_nSoundSourceEntIndex; // +0x4cc
    int64_t m_nGUID;                // +0x4d0
};
static_assert(offsetof(CAmbientGeneric, m_fActive) == 0x4b0, "CAmbientGeneric::m_fActive");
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
    uint8_t m_bUnloadingStarted[59];              // +0x505..+0x540
};
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_iszSpawnGroupName) == 0x4e0, "CInfoSpawnGroupLoadUnload::m_iszSpawnGroupName");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_sFixedSpawnGroupName) == 0x4f8, "CInfoSpawnGroupLoadUnload::m_sFixedSpawnGroupName");
static_assert(offsetof(CInfoSpawnGroupLoadUnload, m_flTimeoutInterval) == 0x500, "CInfoSpawnGroupLoadUnload::m_flTimeoutInterval");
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

// ---- CDAC_Ability (schema server.dll.json: sizeof 0x538, 26 fields) ----
class CDAC_Ability : public CBaseEntity {
public:
    virtual bool IsAbilityReady(); // slot 212 (+0x6a0)
    virtual void AbSlot213();
    virtual bool IsPassive();      // slot 214 (+0x6b0)

    int32_t m_iAbilityIndex;          // +0x440
    bool m_bHidden;                   // +0x444
    bool m_bActivated;                // +0x445
    bool m_bToggleState;              // +0x446
    bool m_bRefCountsModifiers;       // +0x447
    int32_t m_iModifierRefCount;      // +0x448
    uint32_t m_bIsEnabled;            // +0x44c
    uint32_t m_fCooldown;             // +0x450
    int32_t m_iCastRange;             // +0x454
    float m_flCooldownLength;         // +0x458
    int32_t m_iManaCost;              // +0x45c
    float m_flOverrideCastPoint;      // +0x460
    uint32_t m_bAutoCastState;        // +0x464
    float m_flCastStartTime;          // +0x468
    bool m_bInIndefiniteCooldown;     // +0x46c
    uint8_t m_bFrozenCooldown[3];     // +0x46d
    int32_t m_nCastTimes;             // +0x470
    uint8_t m_bIsStolen[12];          // +0x474
    bool m_bInAbilityPhase;           // +0x480
    uint8_t m_bChanneling[3];         // +0x481
    float m_flChannelStartTime;       // +0x484
    int32_t m_iLevel;                 // +0x488
    uint8_t m_nOverrideManaCost[124]; // +0x48c
    CBaseHandle m_hCastTarget;        // +0x508
    Vector m_vCastPosition;           // +0x50c
    uint8_t m_pIntrinsicBuff[32];     // +0x518
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// ---- CSceneEntity (schema server.dll.json: sizeof 0x8e0, 81 fields, MI IChoreoEventCallback @ +0x440) ----
class CSceneEntity : public CPointEntity, public IChoreoEventCallback {
public:
    struct SpeakEventSound_t {
        uint16_t m_nSymbol;
        float m_flTime;
        SpeakEventSound_t() : m_nSymbol(0xFFFF) {}
        SpeakEventSound_t(const SpeakEventSound_t& other)
            : m_nSymbol(other.m_nSymbol), m_flTime(other.m_flTime) {}
    };

    virtual void SceneSlot212(); virtual void SceneSlot213(); virtual void SceneSlot214(); virtual void SceneSlot215();
    virtual void SceneSlot216(); virtual void SceneSlot217(); virtual void SceneSlot218();
    virtual void PausePlayback(); // slot 219 (+0x6d8)
    virtual void SceneSlot220();
    virtual void CancelPlayback(); // slot 221 (+0x6e8)
    virtual void SceneSlot222(); virtual void SceneSlot223();
    virtual void SceneSlot224(); virtual void SceneSlot225(); virtual void SceneSlot226(); virtual void SceneSlot227();
    virtual void SceneSlot228(); virtual void SceneSlot229(); virtual void SceneSlot230(); virtual void SceneSlot231();
    virtual void SceneSlot232(); virtual void SceneSlot233(); virtual void SceneSlot234(); virtual void SceneSlot235();
    virtual void SceneSlot236(); virtual void SceneSlot237(); virtual void SceneSlot238(); virtual void SceneSlot239();
    virtual void SceneSlot240(); virtual void SceneSlot241(); virtual void SceneSlot242(); virtual void SceneSlot243();
    virtual void SceneSlot244(); virtual void SceneSlot245(); virtual void SceneSlot246(); virtual void SceneSlot247();
    virtual void SceneSlot248(); virtual void SceneSlot249(); virtual void SceneSlot250(); virtual void SceneSlot251();
    virtual void SceneSlot252(); virtual void SceneSlot253(); virtual void SceneSlot254();
    virtual CBaseFlex* FindActorForChoreo(void* pChoreoActor); // slot 255 (+0x7f8)
    virtual void SceneSlot256();
    virtual CBaseEntity* FindNamedEntity(const char* pszName, CBaseEntity* pSearchingEntity, bool bAllowWildcard, bool bForceFind); // slot 257 (+0x808)
    virtual void SceneSlot258(); virtual void SceneSlot259();
    virtual void SetCamera(CBaseEntity* pCam); // slot 260 (+0x820)

    void Precache();                                                                   // server.dll:0x93bbc0 (89 B)
    void DispatchStartStopPoint();                                                     // server.dll:0x93c350 (178 B)
    void DispatchStartFireTrigger(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93c4e0 (31 B)
    void DispatchStartSpeak(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent, void* pExtra); // server.dll:0x93c690 (30 B)
    void DispatchStartAnimGraphController(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93c6b0 (117 B)
    void DispatchStartPermitResponses(CChoreoScene* pScene, CBaseFlex* pActor, CChoreoEvent* pEvent); // server.dll:0x93dd70 (120 B)
    CBaseFlex* FindNamedActor(const char* pszName);                                    // server.dll:0x9417f0 (73 B)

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
    bool m_bIsPlayingBack;                   // +0x4b8
    bool m_bPaused;                          // +0x4b9
    bool m_bMultiplayer;                     // +0x4ba
    bool m_bAutogenerated;                   // +0x4bb
    float m_flForceClientTime;               // +0x4bc
    float m_flCurrentTime;                   // +0x4c0
    float m_flFrameTime;                     // +0x4c4
    bool m_bCancelAtNextInterrupt;           // +0x4c8
    uint32_t m_fPitch;                       // +0x4cc
    uint32_t m_bAutomated;                   // +0x4d0
    int32_t m_nAutomatedAction;              // +0x4d4
    float m_flAutomationDelay;               // +0x4d8
    float m_flAutomationTime;                // +0x4dc
    CBaseHandle m_hWaitingForThisResumeScene;// +0x4e0
    bool m_bWaitingForResumeScene;           // +0x4e4
    bool m_bPausedViaInput;                  // +0x4e5
    bool m_bPauseAtNextInterrupt;            // +0x4e6
    bool m_bWaitingForActor;                 // +0x4e7
    bool m_bWaitingForInterrupt;             // +0x4e8
    bool m_bInterruptedActorsScenes;         // +0x4e9
    uint8_t m_bBreakOnNonIdle[6];            // +0x4ea
    CUtlVectorRaw m_hActorList;              // +0x4f0
    CUtlVectorRaw m_hRemoveActorList;        // +0x508
    CChoreoScene* m_pScene;                  // +0x520 (within m_hRemoveActorList 32B span)
    int32_t m_nSceneFlushCounter;            // +0x528
    int32_t m_nSceneStringIndex;             // +0x52c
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
    int32_t m_nInterruptCount;               // +0x87c
    bool m_bSceneMissing;                    // +0x880
    bool m_bInterrupted;                     // +0x881
    bool m_bCompletedEarly;                  // +0x882
    bool m_bInterruptSceneFinished;          // +0x883
    bool m_bRestoring;                       // +0x884
    bool m_bGenerated;                       // +0x885
    CUtlVectorRaw m_hNotifySceneCompletion;  // +0x888
    CUtlVectorRaw m_hListManagers;           // +0x8a0
    CUtlSymbolLarge m_iszSoundName;          // +0x8b8
    CBaseHandle m_hActor;                    // +0x8c0
    CBaseHandle m_hActivator;                // +0x8c4
    CBaseHandle m_hCamera;                   // +0x8c8
    uint32_t m_BusyActor;                    // +0x8cc
    int64_t m_iPlayerDeathBehavior;          // +0x8d0
    void* m_pRecipientFilter;                // +0x8d8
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

// ---- CDAC_NPC (schema server.dll.json: sizeof 0x8a0, 61 fields) ----
class CDAC_NPC : public CBaseEntity {
public:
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
    uint64_t m_flBaseMaxHealth;               // +0x498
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
    uint8_t m_vecParticleAttachments[192];    // +0x5a8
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
    uint32_t m_fUnderlordPower;               // +0x86c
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
    void AddSpawnpoint(CTeamSpawnPoint* pSpawnPoint); // server.dll:0x96bb30

    CUtlVector<CTeamSpawnPoint*> m_aSpawnPoints; // +0x440
    CUtlVectorRaw m_aPlayers; // +0x458
    int32_t m_iScore; // +0x470
    int32_t m_iRoundsWon; // +0x474
    char m_szTeamname[132]; // +0x478
    int32_t m_iDeaths; // +0x4fc
    int64_t m_iLastSpawn; // +0x500
};
static_assert(offsetof(CTeam, m_aSpawnPoints) == 0x440, "CTeam::m_aSpawnPoints");
static_assert(sizeof(CTeam) == 0x508, "CTeam size");

// ---- CBaseModelEntity (schema server.dll.json: sizeof 0x638, 22 fields) ----
class CBaseModelEntity : public CBaseEntity {
public:
    void SetModel(const char* pszModelName); // server.dll:0x7043b0

    uint64_t m_CRenderComponent; // +0x440
    int8_t m_nRenderMode; // +0x448
    int8_t m_nRenderFX; // +0x449
    bool m_bAllowFadeInView; // +0x44a
    uint8_t m_clrRender[5]; // +0x44b
    uint8_t m_RenderAttributeIDs[16]; // +0x450
    uint8_t m_RenderAttributeValues[64]; // +0x460
    uint32_t m_LightGroup; // +0x4a0
    uint32_t m_bRenderToCubemaps; // +0x4a4
    CCollisionProperty m_Collision; // +0x4a8 (168 B)
    uint8_t m_Glow[72]; // +0x550
    float m_flGlowBackfaceMult; // +0x598
    uint32_t m_fadeMinDist; // +0x59c
    uint32_t m_fadeMaxDist; // +0x5a0
    float m_flFadeScale; // +0x5a4
    float m_flShadowStrength; // +0x5a8
    int32_t m_nAddDecal; // +0x5ac
    uint8_t m_vDecalPosition[12]; // +0x5b0
    uint8_t m_vDecalForwardAxis[12]; // +0x5bc
    float m_flDecalHealBloodRate; // +0x5c8
    float m_flDecalHealHeightRate; // +0x5cc
    uint8_t m_vecViewOffset[104]; // +0x5d0
};
static_assert(offsetof(CBaseModelEntity, m_Collision) == 0x4a8, "CBaseModelEntity::m_Collision");
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

// ---- CBaseAnimating (schema server.dll.json: sizeof 0x7a0, 10 fields) ----
class CBaseAnimating : public CBaseModelEntity {
public:
    virtual void AnimSlot212(); virtual void AnimSlot213(); virtual void AnimSlot214(); virtual void AnimSlot215();
    virtual void AnimSlot216(); virtual void AnimSlot217(); virtual void AnimSlot218(); virtual void AnimSlot219();
    virtual void AnimSlot220(); virtual void AnimSlot221(); virtual void AnimSlot222(); virtual void AnimSlot223();
    virtual void AnimSlot224(); virtual void AnimSlot225(); virtual void AnimSlot226(); virtual void AnimSlot227();
    virtual void AnimSlot228(); virtual void AnimSlot229(); virtual void AnimSlot230();
    virtual float GetIdealSpeed(); // slot 231 (+0x738)

    void BaseAnimatingSpawn(); // server.dll:0x6f2ea0
    void* GetModelPtr();       // server.dll:0x6f31a0

    float GetIdealSpeedWithBonus();                                        // server.dll:0x6f69a0 (26 B)
    float GetGroundSpeed();                                                // server.dll:0x6f6960 (49 B)
    void SetSequenceFlag(bool bFlag, void* pArg);                          // server.dll:0x6f44c0 (54 B)
    float GetFadeScale();                                                  // server.dll:0x6f32f0 (56 B)
    void ResetAnimationController();                                       // server.dll:0x380990 (59 B)
    bool HasAnimGraph();                                                   // server.dll:0x6f50b0 (61 B)
    Vector GetOriginWithZOffset();                                         // server.dll:0x6f8a60 (82 B)

    uint8_t m_CHitboxComponent[24]; // +0x638
    Vector m_vecForce; // +0x650
    int32_t m_nForceBone; // +0x65c
    uint8_t m_HandPoses[24]; // +0x660
    bool m_bHasAnimGraphCache; // +0x678
    bool m_bShouldAnimateDuringGameplayPause; // +0x679
    bool m_bAnimGraphUpdateEnabled; // +0x67a
    int8_t m_nMuzzleFlashParity; // +0x67b
    float m_flDissolveStartTime; // +0x67c
    uint8_t m_OnIgnite[232]; // +0x680
    uint8_t m_Easings[56]; // +0x768
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class CBaseAnimatingOverlay : public CBaseAnimating {};
static_assert(sizeof(CBaseAnimatingOverlay) == 0x7a0, "CBaseAnimatingOverlay size");

// ---- CBaseFlex (schema server.dll.json: sizeof 0x838, 6 fields) ----
class CBaseFlex : public CBaseAnimatingOverlay {
public:
    uint8_t m_flexWeight[24]; // +0x7a0
    uint8_t m_viewtarget[12]; // +0x7b8
    uint8_t m_blinktoggle[92]; // +0x7c4
    float m_flAllowResponsesEndTime; // +0x820
    float m_flLastFlexAnimationTime; // +0x824
    uint8_t m_bUpdateLayerPriorities[16]; // +0x828
};
static_assert(offsetof(CBaseFlex, m_flAllowResponsesEndTime) == 0x820, "CBaseFlex::m_flAllowResponsesEndTime");
static_assert(sizeof(CBaseFlex) == 0x838, "CBaseFlex size");

// ---- CBaseCombatCharacter (schema server.dll.json: sizeof 0xa38, 31 fields) ----
class CBaseCombatCharacter : public CBaseFlex {
public:
    virtual void CCSlot232(); virtual void CCSlot233(); virtual void CCSlot234(); virtual void CCSlot235(); virtual void CCSlot236();
    virtual void CCSlot237(); virtual void CCSlot238(); virtual void CCSlot239(); virtual void CCSlot240(); virtual void CCSlot241(); virtual void CCSlot242(); virtual void CCSlot243(); virtual void CCSlot244();
    virtual void CCSlot245(); virtual void CCSlot246(); virtual void CCSlot247(); virtual void CCSlot248(); virtual void CCSlot249(); virtual void CCSlot250(); virtual void CCSlot251(); virtual void CCSlot252();
    virtual void CCSlot253(); virtual void CCSlot254(); virtual void CCSlot255(); virtual void CCSlot256(); virtual void CCSlot257(); virtual void CCSlot258(); virtual void CCSlot259(); virtual void CCSlot260();
    virtual void CCSlot261(); virtual void CCSlot262(); virtual void CCSlot263(); virtual void CCSlot264(); virtual void CCSlot265(); virtual void CCSlot266(); virtual void CCSlot267(); virtual void CCSlot268();
    virtual void CCSlot269(); virtual void CCSlot270(); virtual void CCSlot271(); virtual void CCSlot272(); virtual void CCSlot273(); virtual void CCSlot274(); virtual void CCSlot275(); virtual void CCSlot276();
    virtual void CCSlot277();
    virtual bool FInViewConePoint(const Vector& vecSpot); // slot 278 (+0x8b0)
    virtual void CCSlot279(); virtual void CCSlot280();
    virtual bool FInAimConePoint(const Vector& vecSpot);  // slot 281 (+0x8c8)
    virtual void CCSlot282(); virtual void CCSlot283(); virtual void CCSlot284(); virtual void CCSlot285(); virtual void CCSlot286();
    virtual Vector EyeDirection3D(); // slot 287 (+0x8f8)
    virtual Vector BodyDirection3D(); // slot 288 (+0x900)
    virtual Vector HeadDirection3D(); // slot 289 (+0x908)
    virtual Vector EyeDirection2D(); // slot 290 (+0x910)
    virtual Vector BodyDirection2D(); // slot 291 (+0x918)
    virtual void CCSlot292();
    virtual bool IsInVisibilityRange(float flDist); // slot 293 (+0x928)
    virtual void CCSlot294(); virtual void IsInVisibilityRange2(float flDist); // src: guess: slot 295 (+0x940), sibling of IsInVisibilityRange
    virtual float GetVisibilityFactor(); // slot 296 (+0x940)
    virtual void CCSlot297(); virtual void CCSlot298();
    virtual void GetFogParams(CServerFogParams* pFogOut); // slot 299 (+0x958)
    virtual bool FInViewConeCos(const Vector& vecSpot, float flTolerance); // slot 300 (+0x960)
    virtual void CCSlot301(); virtual void CCSlot302(); virtual void CCSlot303(); virtual void CCSlot304();
    virtual bool FVisiblePoint(const Vector& vecTarget, int traceMask, CBaseEntity* pTargetEnt); // slot 305 (+0x988)
    virtual void CCSlot306(); virtual void CCSlot307(); virtual void CCSlot308(); virtual void CCSlot309(); virtual void CCSlot310(); virtual void CCSlot311(); virtual void CCSlot312();
    virtual void CCSlot313(); virtual void CCSlot314(); virtual void CCSlot315(); virtual void CCSlot316(); virtual void CCSlot317(); virtual void CCSlot318(); virtual void CCSlot319(); virtual void CCSlot320();
    virtual void CCSlot321(); virtual void CCSlot322(); virtual void CCSlot323(); virtual void CCSlot324(); virtual void CCSlot325(); virtual void CCSlot326(); virtual void CCSlot327(); virtual void CCSlot328();
    virtual void CCSlot329(); virtual void CCSlot330(); virtual void CCSlot331(); virtual void CCSlot332(); virtual void CCSlot333(); virtual void CCSlot334(); virtual void CCSlot335(); virtual void CCSlot336();
    virtual void CCSlot337(); virtual void CCSlot338(); virtual void CCSlot339(); virtual void CCSlot340(); virtual void CCSlot341(); virtual void CCSlot342(); virtual void CCSlot343(); virtual void CCSlot344();
    virtual void CCSlot345(); virtual void CCSlot346(); virtual void CCSlot347(); virtual void CCSlot348(); virtual void CCSlot349(); virtual void CCSlot350(); virtual void CCSlot351(); virtual void CCSlot352();
    virtual void CCSlot353(); virtual void CCSlot354(); virtual void CCSlot355(); virtual void CCSlot356(); virtual void CCSlot357(); virtual void CCSlot358(); virtual void CCSlot359(); virtual void CCSlot360();
    virtual void CCSlot361(); virtual void CCSlot362();
    virtual bool IsInAVehicle();           // slot 363 (+0xb58)
    virtual void CCSlot364();
    virtual IPlayerVehicle* GetVehicle();  // slot 365 (+0xb68)
    virtual void CCSlot366(); virtual void CCSlot367(); virtual void CCSlot368();
    virtual void CCSlot369(); virtual void CCSlot370(); virtual void CCSlot371(); virtual void CCSlot372(); virtual void CCSlot373(); virtual void CCSlot374(); virtual void CCSlot375(); virtual void CCSlot376();
    virtual void CCSlot377(); virtual void CCSlot378(); virtual void CCSlot379(); virtual void CCSlot380();
    virtual void ClearVehicleState(); // slot 381 (+0xbe8)
    virtual void CCSlot382(); virtual void CCSlot383();
    virtual void NotifyVehicleLeave(void* pUnused, IPlayerVehicle* pVeh); // slot 384 (+0xc00)

    void SetTeamNumberNotify(int32_t iTeamNum);                     // server.dll:0x7c2a50 (80 B)
    void BaseCombatCharacterOnRestore(void* pRestore);             // server.dll:0x7ba7c0
    void BaseCombatCharacterBecomeRagdoll(const CTakeDamageInfo& info, bool bForce); // server.dll:0x7c0be0

    bool m_bForceServerRagdoll; // +0x838
    bool m_bPreventWeaponPickup; // +0x839
    uint16_t m_bApplyStressDamage; // +0x83a
    float m_flNextAttack; // +0x83c
    uint32_t m_eHull; // +0x840
    int32_t m_navHullCategory; // +0x844
    uint32_t m_bloodColor; // +0x848
    float m_flFieldOfView; // +0x84c
    uint8_t m_HackedGunPos[16]; // +0x850
    uint64_t m_RelationshipString; // +0x860
    float m_impactEnergyScale; // +0x868
    uint32_t m_LastHitGroup; // +0x86c
    float m_flDamageAccumulator; // +0x870
    int32_t m_iDamageCount; // +0x874
    int32_t m_CurrentWeaponProficiency; // +0x878
    int32_t m_nProficiencyReserved; // +0x87c
    uint8_t m_Relationship[24]; // +0x880
    int64_t m_nFaction; // +0x898
    uint8_t m_hTriggerFogList[24]; // +0x8a0
    CBaseHandle m_hLastFogTrigger; // +0x8b8
    uint8_t m_iAmmo[132]; // +0x8bc
    CUtlVector<CHandle<CBaseCombatWeapon>> m_hMyWeapons; // +0x940 (24 B)
    uint64_t m_hActiveWeapon; // +0x958
    uint8_t m_aliveTimer[16]; // +0x960
    uint64_t m_hasBeenInjured; // +0x970
    uint8_t m_damageHistory[0x70]; // +0x978
    IPlayerVehicle* m_pVehicle; // +0x9e8
    void* m_pVehicleToken; // +0x9f0
    uint32_t m_registeredNavTeam; // +0x9f8
    int32_t m_navMeshID; // +0x9fc
    uint8_t m_footstepTimer[16]; // +0xa00
    uint32_t m_spawnID; // +0xa10
    Vector m_vecSpawnOrigin; // +0xa14
    uint8_t m_hMyWearables[24]; // +0xa20
};
static_assert(offsetof(CBaseCombatCharacter, m_impactEnergyScale) == 0x868, "m_impactEnergyScale");
static_assert(offsetof(CBaseCombatCharacter, m_CurrentWeaponProficiency) == 0x878, "m_CurrentWeaponProficiency");
static_assert(offsetof(CBaseCombatCharacter, m_hMyWeapons) == 0x940, "m_hMyWeapons");
static_assert(offsetof(CBaseCombatCharacter, m_pVehicle) == 0x9e8, "m_pVehicle");
static_assert(sizeof(CBaseCombatCharacter) == 0xa38, "CBaseCombatCharacter size");

// src: sdk2013 Vector::DistTo (shared Vector in client_entities.h has no math members)
#include <xmmintrin.h>
inline float VectorDistTo(const Vector& a, const Vector& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    float dz = a.z - b.z;
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(dx * dx + dy * dy + dz * dz)));
}

// ---- CPlayerLocalData (src: schema server.dll.json, 552 B; vtable at +0 from RTTI-less layout: fields start at +8) ----
class CPlayerLocalData {
public:
    virtual void LocalSlot0(); // src: guess: slot 0 of the local-data vtable
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // src: guess: slot 1 (+8), called with (field offset, -1, 0xffff)
    uint8_t m_NetworkVar_PathIndex[16]; // src: schema +8
    uint8_t m_chAreaBits[32]; // src: schema +24
    uint8_t m_chAreaPortalBits[24]; // src: schema +56
    int32_t m_nStepside; // src: schema +80
    int32_t m_nOldButtons; // src: schema +84
    int32_t m_iHideHUD; // src: schema +88
    float m_flFOVRate; // src: schema +92
    Vector m_vecOverViewpoint; // src: schema +96
    bool m_bDucked; // src: schema +108
    bool m_bDucking; // src: schema +109
    uint16_t m_bInDuckJump; // src: schema +110
    int32_t m_nDuckTimeMsecs; // src: schema +112
    int32_t m_nDuckJumpTimeMsecs; // src: schema +116
    int32_t m_nJumpTimeMsecs; // src: schema +120
    uint8_t m_flFallVelocity[12]; // src: schema +124
    Vector m_vecPunchAngle; // src: schema +136
    Vector m_vecPunchAngleVel; // src: schema +148
    bool m_bDrawViewmodel; // src: schema +160
    bool m_bWearingSuit; // src: schema +161
    uint16_t m_bPoisoned; // src: schema +162
    float m_flStepSize; // src: schema +164
    bool m_bAllowAutoMovement; // src: schema +168
    bool m_bSlowMovement; // src: schema +169
    uint8_t m_bAutoAimTarget[6]; // src: schema +170
    uint8_t m_skybox3d[136]; // src: schema +176
    uint8_t m_audio[120]; // src: schema +312
    uint8_t m_PostProcessingVolumes[24]; // src: schema +432
    uint8_t m_fog[96]; // src: schema +456
};
static_assert(sizeof(CPlayerLocalData) == 552, "CPlayerLocalData size");
static_assert(offsetof(CPlayerLocalData, m_bWearingSuit) == 161, "m_bWearingSuit");

// ---- CBasePlayer (schema server.dll.json: sizeof 0x1510, 177 fields) ----
class CBasePlayer : public CBaseCombatCharacter {
public:
    virtual void PSlot385(); virtual void PSlot386(); virtual void PSlot387(); virtual void PSlot388(); virtual void PSlot389(); virtual void PSlot390(); virtual void PSlot391();
    virtual void OnPlayerStateReset(void* pArg); // slot 392 (+0xc40)
    virtual void PSlot393(); virtual void PSlot394(); virtual void PSlot395(); virtual void PSlot396(); virtual void PSlot397(); virtual void PSlot398(); virtual void PSlot399(); virtual void PSlot400();
    virtual void PSlot401(); virtual void PSlot402(); virtual void PSlot403(); virtual void PSlot404(); virtual void PSlot405(); virtual void PSlot406(); virtual void PSlot407(); virtual void PSlot408();
    virtual void PSlot409(); virtual void PSlot410(); virtual void PSlot411(); virtual void PSlot412(); virtual void PSlot413(); virtual void PSlot414();
    virtual int GetConnectionState(); // slot 415 (+0xcf8)
    virtual void PSlot416();
    virtual void PSlot417(); virtual void PSlot418(); virtual void PSlot419(); virtual void PSlot420(); virtual void PSlot421(); virtual void PSlot422();
    virtual void RemoveAllItems(bool bRemoveSuit); // slot 423 (+0xd38)
    virtual void PSlot424();
    virtual void PSlot425(); virtual void PSlot426(); virtual void PSlot427(); virtual void PSlot428(); virtual void PSlot429(); virtual void PSlot430(); virtual void PSlot431();
    virtual void UpdateClientData(); // slot 432 (+0xd80)
    virtual void PSlot433(); virtual void PSlot434(); virtual void PSlot435(); virtual void PSlot436(); virtual void PSlot437(); virtual void PSlot438(); virtual void PSlot439(); virtual void PSlot440();
    virtual void PSlot441(); virtual void PSlot442(); virtual void PSlot443(); virtual void PSlot444(); virtual void PSlot445(); virtual void PSlot446(); virtual void PSlot447(); virtual void PSlot448();
    virtual void PSlot449(); virtual void PSlot450(); virtual void PSlot451(); virtual void PSlot452(); virtual void PSlot453(); virtual void PSlot454(); virtual void PSlot455(); virtual void PSlot456();
    virtual void PSlot457(); virtual void PSlot458(); virtual void PSlot459();
    virtual bool SetObserverMode(int nMode); // slot 460 (+0xe60)
    virtual void PSlot461(); virtual void PSlot462(); virtual void PSlot463();
    virtual CBaseEntity* GetObserverTarget(); // slot 464 (+0xe80)
    virtual void PSlot465();
    virtual CEntityIndex GetNextObserverSearchStartPoint(bool bReverse); // src: guess - slot 466, server.dll:0x8e4ec0
    virtual void PSlot467(); virtual void PSlot468(); virtual void PSlot469();
    virtual void OnInitialSpawn(const Vector* pPos, const QAngle* pAng); // slot 470 (+0xeb0)
    virtual void PSlot471(); virtual void PSlot472();
    virtual void PSlot473(); virtual void PSlot474(); virtual void PSlot475(); virtual void PSlot476();
    virtual void OnReplayEnded(); // slot 477 (+0xee8)
    virtual void PSlot478(); virtual void PSlot479(); virtual void PSlot480();
    virtual void PSlot481(); virtual void PSlot482(); virtual void PSlot483(); virtual void PSlot484(); virtual void PSlot485();
    virtual bool BumpWeapon(CBaseCombatWeapon* pWeapon); // slot 486 (+0xf30)
    virtual void PSlot487(); virtual void PSlot488();
    virtual void PSlot489(); virtual void PSlot490(); virtual void PSlot491(); virtual void PSlot492(); virtual void PSlot493(); virtual void PSlot494(); virtual void PSlot495(); virtual void PSlot496();
    virtual void PSlot497(); virtual void PSlot498(); virtual void PSlot499(); virtual void PSlot500(); virtual void PSlot501(); virtual void PSlot502();
    virtual bool IsObserver(); // slot 503 (+0xfb8)
    virtual void Weapon_Switch(CBaseCombatWeapon* pWeapon, bool bForce, int nExtra); // slot 504 (+0xfc0)
    virtual void PSlot505(); virtual void PSlot506(); virtual void PSlot507(); virtual void PSlot508(); virtual void PSlot509(); virtual void PSlot510(); virtual void PSlot511();
    virtual void GetAutoaimVectorParams(autoaim_params_t& params); // slot 512 (+0x1000)
    virtual void PSlot513(); virtual void PSlot514(); virtual void PSlot515(); virtual void PSlot516(); virtual void PSlot517(); virtual void PSlot518(); virtual void PSlot519(); virtual void PSlot520();
    virtual void PSlot521(); virtual void PSlot522(); virtual void PSlot523(); virtual void PSlot524(); virtual void PSlot525(); virtual void PSlot526(); virtual void PSlot527(); virtual void PSlot528();
    virtual void PSlot529(); virtual void PSlot530(); virtual void PSlot531(); virtual void PSlot532(); virtual void PSlot533(); virtual void PSlot534(); virtual void PSlot535(); virtual void PSlot536();
    virtual void PSlot537();
    virtual void EquipSuit(bool bPlayEffects); // slot 538 (+0x10d0)

    CPlayerAmmoSlot* FindAmmoSlot(void* pItem);
    void SetGroundEntity(CBaseEntity* ground);                        // server.dll:0x8bb600; public Source SDK baseentity.h
    bool StartReplayMode(float fDelay, float fDuration, int iEntity); // src: sdk2013 CBasePlayer::StartReplayMode; fields m_fDelay/m_fReplayEnd/m_iReplayEntity from schema; FUN_8e47c0
    bool FUN_7c20f0(CBaseEntity* pEntity); // src: FUN_7c20f0
    bool FUN_7c2070(const Vector& vecSpot); // src: FUN_7c2070
    void FUN_7c21b0(const Vector& vecSpot); // src: FUN_7c21b0
    void FUN_3803f0(); // src: FUN_3803f0 (sets m_Local.m_bWearingSuit false)
    void FUN_380430(); // src: FUN_380430 (sets m_Local.m_bWearingSuit true)
    int IsObserverMode();                                             // server.dll:0x380240 (27 B)
    void UpdateOriginFrame();                                         // server.dll:0x380490 (72 B)
    Vector GetEyeDirection2D();                                       // server.dll:0x380860 (27 B)
    Vector GetHeadDirection3D();                                      // server.dll:0x380880 (27 B)
    Vector GetEyeDirection3D();                                       // server.dll:0x3808a0 (27 B)
    bool FInAimConeEntity(CBaseEntity* pEntity);                      // server.dll:0x7ba000 (98 B)
    int OnTakeDamage_Alive(const CTakeDamageInfo& info);              // server.dll:0x7bf780 (52 B)
    int GetAmmoCountForItem(void* pItem);                             // server.dll:0x7c0900 (29 B)
    void CheckItemSelection(int nIdx, IPlayerEquipItem** ppItems);    // server.dll:0x7c0e40 (72 B)
    Vector GetAttackSpread(CBaseCombatWeapon* pWeapon);               // server.dll:0x7c13a0 (74 B)
    bool IsFullyVisible();                                            // server.dll:0x7c2190 (28 B)
    void LeaveVehicle();                                              // server.dll:0x7c2930 (109 B)
    bool FInViewConeEntity(CBaseEntity* pEntity);                     // server.dll:0x7c4790 (59 B)
    void FillPlayerTransmitInfo(CPlayerTransmitInfo* pInfo, void* pClientInfo); // server.dll:0x8df190 (163 B)
    void ForceObserverMode(int nMode);                                // server.dll:0x8e41c0 (86 B)
    void SnapEyeAngles(void* pUnused, const QAngle& viewAngles);      // server.dll:0x8e4940 (105 B)
    bool TriggerTarget(void* pArg);                                   // server.dll:0x8e4fa0 (32 B)
    Vector GetPlayerSmoothedVelocity();                               // server.dll:0x8e8a80 (116 B)
    void OnPlayerConnected();                                         // server.dll:0x8e9150 (115 B)
    void OnPlayerRestore(void* pRestore);                             // server.dll:0x8e91d0 (72 B)
    void ClearPlayerState();                                          // server.dll:0x8ea4b0 (61 B)
    Vector GetAutoaimVectorDefault(float flScale);                    // server.dll:0x8ef0e0 (100 B)
    Vector GetAutoaimVectorDist(float flScale, float flMaxDist);      // server.dll:0x8ef150 (88 B)
    Vector GetAutoaimVectorFull(float flScale, float flMaxDist, float flMaxDeflect, int& nTargetState); // server.dll:0x8ef1b0 (131 B)
    void BecomeRagdollScaled(const CTakeDamageInfo& info);            // server.dll:0x8f2060 (68 B)
    float GetFOV();                                                   // server.dll:0x8f20b0
    bool IsEnemyNavTeam(void* pNavArea);                              // server.dll:0x7c28d0 (50 B)
    bool FInAimConeSpot(const Vector& vecSpot);                       // server.dll:0x7ba070 (183 B)
    void UpdatePlayerCollisionBounds();                               // server.dll:0x7eb4f0 (186 B)
    bool FInViewConeCosImpl(const Vector& vecSpot, float flTol);      // server.dll:0x7c3eb0 (195 B)

    uint64_t m_StuckLast; // +0xa38
    CPlayerLocalData m_Local; // +0xa40
    uint8_t m_PlayerFog[88]; // +0xc68
    CBaseHandle m_hPostProcessCtrl; // +0xcc0
    CBaseHandle m_hColorCorrectionCtrl; // +0xcc4
    uint8_t m_hTriggerSoundscapeList[24]; // +0xcc8
    CPlayerState m_pl; // +0xce0 (56 B)
    int32_t m_nSnapFixAngle; // +0xd18
    uint32_t m_nPlayerStateReserved[3]; // +0xd1c..+0xd28
    int64_t m_nButtons; // +0xd28
    uint64_t m_afButtonPressed; // +0xd30
    uint64_t m_afButtonReleased; // +0xd38
    uint64_t m_afButtonLast; // +0xd40
    uint64_t m_afButtonDisabled; // +0xd48
    uint64_t m_afButtonForced; // +0xd50
    uint8_t m_fOnTarget; // +0xd58
    char m_szAnimExtension[35]; // +0xd59
    int32_t m_nUpdateRate; // +0xd7c
    uint32_t m_fLerpTime; // +0xd80
    bool m_bLagCompensation; // +0xd84
    uint8_t m_bPredictWeapons[3]; // +0xd85
    uint32_t m_Activity; // +0xd88
    Vector m_vecAdditionalPVSOrigin; // +0xd8c
    Vector m_vecCameraPVSOrigin; // +0xd98
    CBaseHandle m_hUseEntity; // +0xda4
    CBaseHandle m_hHeldEntity; // +0xda8
    float m_flPreventUseTime; // +0xdac
    int32_t m_iTrain; // +0xdb0
    int32_t m_iRespawnFrames; // +0xdb4
    uint32_t m_afPhysicsFlags; // +0xdb8
    CBaseHandle m_hVehicle; // +0xdbc
    int32_t m_iVehicleAnalogBias; // +0xdc0
    uint32_t m_bPauseBonusProgress; // +0xdc4
    int32_t m_iBonusProgress; // +0xdc8
    int32_t m_iBonusChallenge; // +0xdcc
    uint32_t m_lastDamageAmount; // +0xdd0
    uint32_t m_fTimeLastHurt; // +0xdd4
    uint8_t m_DmgOrigin[12]; // +0xdd8
    uint32_t m_DmgTake; // +0xde4
    uint32_t m_DmgSave; // +0xde8
    uint32_t m_bitsDamageType; // +0xdec
    uint32_t m_bitsHUDDamage; // +0xdf0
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
    uint32_t m_tbdPrev; // +0xe20
    int32_t m_idrowndmg; // +0xe24
    int32_t m_idrownrestored; // +0xe28
    int32_t m_nPoisonDmg; // +0xe2c
    int32_t m_nPoisonRestored; // +0xe30
    int32_t m_nPoisonAmtFXIndex; // +0xe34
    int32_t m_nPoisonPulseFXIndex; // +0xe38
    uint8_t m_rgbTimeBasedDamage[8]; // +0xe3c
    uint32_t m_vphysicsCollisionState; // +0xe44
    uint32_t m_fNextSuicideTime; // +0xe48
    int32_t m_iSuicideCustomKillFlags; // +0xe4c
    float m_fDelay; // +0xe50
    float m_fReplayEnd; // +0xe54
    int32_t m_iReplayEntity; // +0xe58
    uint8_t m_hTonemapController[52]; // +0xe5c
    int64_t m_nHighestCommandNumberReceived; // +0xe90
    uint8_t m_pPhysicsController[24]; // +0xe98
    uint8_t m_oldOrigin[12]; // +0xeb0
    Vector m_vecSmoothedVelocity; // +0xebc
    uint8_t m_touchedPhysObject; // +0xec8
    uint8_t m_bPhysicsWasFrozen[3]; // +0xec9
    int32_t m_iPlayerSound; // +0xecc
    int32_t m_iTargetVolume; // +0xed0
    uint8_t m_rgItems[20]; // +0xed4
    uint8_t m_lastHeldVoteTimer[16]; // +0xee8
    float m_flgeigerRange; // +0xef8
    float m_flgeigerDelay; // +0xefc
    int32_t m_igeigerRangePrev; // +0xf00
    uint8_t m_fInitHUD; // +0xf04
    uint8_t m_fGameHUDInitialized; // +0xf05
    uint8_t m_fWeapon; // +0xf06
    uint8_t m_fWeaponReserved; // +0xf07
    int32_t m_iUpdateTime; // +0xf08
    int32_t m_iFrags; // +0xf0c
    int32_t m_iDeaths; // +0xf10
    float m_flNextDecalTime; // +0xf14
    float m_flNextTauntTime; // +0xf18
    int32_t m_iConnected; // +0xf1c
    bool m_bIsLowViolence; // +0xf20
    uint32_t m_ArmorValue; // +0xf24
    uint32_t m_AirFinished; // +0xf28
    uint32_t m_PainFinished; // +0xf2c
    int32_t m_iPlayerLocked; // +0xf30
    uint32_t m_AutoaimTimer; // +0xf34
    Vector m_vecAutoAim; // +0xf38
    uint8_t m_hViewModel[8]; // +0xf44
    CBaseHandle m_hPropHMDAvatar; // +0xf4c
    uint64_t m_hPointHMDAnchor; // +0xf50
    Vector m_vecLastAnchorPosition; // +0xf58
    uint32_t m_bReceivedInitialAnchorPos; // +0xf64
    uint8_t m_vPausedPos[12]; // +0xf68
    uint8_t m_qPausedAngles[12]; // +0xf74
    uint8_t m_vTransitionPosition[12]; // +0xf80
    uint8_t m_qTransitionAngles[12]; // +0xf8c
    bool m_bSaveLoad; // +0xf98
    uint8_t m_vSaveLoadPosition[12]; // +0xf9c
    uint8_t m_qSaveLoadAngles[12]; // +0xfa8
    uint32_t m_VRControllerType; // +0xfb4
    uint8_t m_LastCmd[840]; // +0xfb8
    void* m_pCurrentCommand; // +0x1300
    uint8_t m_timeSinceCommandSimulated[16]; // +0x1308
    float m_flStepSoundTime; // +0x1318
    uint32_t m_bAllowInstantSpawn; // +0x131c
    float m_flMaxspeed; // +0x1320
    uint32_t m_ladderSurfaceProps; // +0x1324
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
    uint32_t m_bGamePaused; // +0x1368
    uint8_t m_vForcedOrigin[12]; // +0x136c
    uint32_t m_bForceOrigin; // +0x1378
    int32_t m_nTickBase; // +0x137c
    int32_t m_nOldTickBase; // +0x1380
    uint32_t m_fLastPlayerTalkTime; // +0x1384
    CBaseHandle m_hLastWeapon; // +0x1388
    float m_flOldPlayerZ; // +0x138c
    float m_flOldPlayerViewOffsetZ; // +0x1390
    uint32_t m_bPlayerUnderwater; // +0x1394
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
    uint8_t m_vNewVPhysicsPosition[12]; // +0x13e4
    uint8_t m_vNewVPhysicsVelocity[12]; // +0x13f0
    Vector m_vecVehicleViewOrigin; // +0x13fc
    Vector m_vecVehicleViewAngles; // +0x1408
    float m_flVehicleViewFOV; // +0x1414
    int32_t m_nVehicleViewSavedFrame; // +0x1418
    Vector m_vecPreviouslyPredictedOrigin; // +0x141c
    int32_t m_nBodyPitchPoseParam; // +0x1428
    char m_szLastPlaceName[18]; // +0x142c
    char m_szNetworkIDString[66]; // +0x143e
    uint8_t m_PlayerInfo[24]; // +0x1480
    uint8_t m_surfaceProps[16]; // +0x1498
    uint32_t m_surfaceFriction; // +0x14a8
    uint8_t m_chTextureType; // +0x14ac
    uint8_t m_chPreviousTextureType; // +0x14ad
    uint16_t m_bSinglePlayerGameEnding; // +0x14ae
    CBaseHandle m_hPlayerProxy; // +0x14b0
    bool m_bhasHaptics; // +0x14b4
    uint8_t m_autoKickDisabled[3]; // +0x14b5
    uint8_t m_movementCollisionNormal[12]; // +0x14b8
    uint8_t m_groundNormal[12]; // +0x14c4
    uint32_t m_stuckCharacter; // +0x14d0
    uint32_t m_lastEntitySteadyState; // +0x14d4
    uint32_t m_availableEntitySteadyState; // +0x14d8
    uint8_t m_playerInPVS[8]; // +0x14dc
    uint8_t m_hasAnySteadyStateEnts; // +0x14e4
    uint8_t m_bSplitScreenPlayer[3]; // +0x14e5
    uint64_t m_hSplitOwner; // +0x14e8
    uint8_t m_hSplitScreenPlayers[24]; // +0x14f0
    int64_t m_nUnHoldableButtons; // +0x1508
};
static_assert(offsetof(CBasePlayer, m_pl) == 0xce0, "CBasePlayer::m_pl");
static_assert(offsetof(CBasePlayer, m_nSnapFixAngle) == 0xd18, "CBasePlayer::m_nSnapFixAngle");
static_assert(offsetof(CBasePlayer, m_bitsDamageType) == 0xdec, "CBasePlayer::m_bitsDamageType");
static_assert(offsetof(CBasePlayer, m_iObserverMode) == 0xdfc, "CBasePlayer::m_iObserverMode");
static_assert(offsetof(CBasePlayer, m_bForcedObserverMode) == 0xe18, "CBasePlayer::m_bForcedObserverMode");
static_assert(offsetof(CBasePlayer, m_bIsLowViolence) == 0xf20, "CBasePlayer::m_bIsLowViolence");
static_assert(offsetof(CBasePlayer, m_bSaveLoad) == 0xf98, "CBasePlayer::m_bSaveLoad");
static_assert(sizeof(CBasePlayer) == 0x1510, "CBasePlayer size");

// ---- CBaseCombatWeapon (schema server.dll.json: sizeof 0x908, 48 fields, MI IAttachmentOverride @ +0x7a0) ----
class CBaseCombatWeapon : public CBaseAnimating, public IAttachmentOverride {
public:
    virtual void WSlot232(); virtual void WSlot233(); virtual void WSlot234(); virtual void WSlot235(); virtual void WSlot236();
    virtual void WSlot237(); virtual void WSlot238(); virtual void WSlot239(); virtual void WSlot240(); virtual void WSlot241(); virtual void WSlot242(); virtual void WSlot243(); virtual void WSlot244();
    virtual void WSlot245(); virtual void WSlot246(); virtual void WSlot247(); virtual void WSlot248(); virtual void WSlot249(); virtual void WSlot250(); virtual void WSlot251(); virtual void WSlot252();
    virtual void WSlot253(); virtual void WSlot254(); virtual void WSlot255(); virtual void WSlot256(); virtual void WSlot257(); virtual void WSlot258(); virtual void WSlot259(); virtual void WSlot260();
    virtual void WSlot261(); virtual void WSlot262(); virtual void WSlot263(); virtual void WSlot264(); virtual void WSlot265(); virtual void WSlot266(); virtual void WSlot267(); virtual void WSlot268();
    virtual bool CanHolster(); // slot 269 (+0x868)
    virtual bool Holster();    // slot 270 (+0x870); returns bool (server.dll:0x7c7510 tail-calls it as the result)
    virtual void SetPickupTouch(); // slot 271 (+0x878)
    virtual void WSlot272(); virtual void WSlot273(); virtual void WSlot274(); virtual void WSlot275(); virtual void WSlot276();
    virtual void WSlot277(); virtual void WSlot278(); virtual void WSlot279();
    virtual void SetActivity(int32_t nAct); // slot 280 (+0x8c0)
    virtual void WSlot281(); virtual void WSlot282(); virtual void WSlot283(); virtual void WSlot284(); virtual void WSlot285(); virtual void WSlot286();
    virtual bool HasPrimaryAmmo(); // slot 287 (+0x8f8)
    virtual bool HasSecondaryAmmo(); // slot 288 (+0x900)
    virtual void WSlot289();
    virtual void SetWeaponModel(const char* pszViewModel, const char* pszWorldModel, int nDrawAct, const char* pszAnimExt); // slot 290 (+0x910)
    virtual void WSlot291(); virtual void WSlot292(); virtual void WSlot293(); virtual void WSlot294(); virtual void WSlot295(); virtual void WSlot296();
    virtual void CheckReload(); // slot 297 (+0x948)
    virtual void WSlot298(); virtual void WSlot299(); virtual void WSlot300(); virtual void WSlot301(); virtual void WSlot302(); virtual void WSlot303(); virtual void WSlot304();
    virtual void WSlot305(); virtual void WSlot306(); virtual void WSlot307(); virtual void WSlot308(); virtual void WSlot309(); virtual void WSlot310(); virtual void WSlot311(); virtual void WSlot312();
    virtual void WSlot313(); virtual void WSlot314(); virtual void WSlot315();
    virtual int GetDrawActivity(); // slot 316 (+0x9e0)
    virtual void WSlot317(); virtual void WSlot318(); virtual void WSlot319();
    virtual Vector GetBulletSpread(int nProficiency); // slot 320 (+0xa00)
    virtual void WSlot321(); virtual void WSlot322(); virtual void WSlot323();
    virtual int GetPrimaryAmmoType(); // slot 324 (+0xa20)
    virtual int GetSecondaryAmmoType(); // slot 325 (+0xa28)
    virtual void WSlot326(); virtual void WSlot327(); virtual void WSlot328();
    virtual void WeaponSound(int nSoundType, float flSoundTime); // slot 329 (+0xa48)
    virtual void WSlot330(); virtual void WSlot331(); virtual void WSlot332(); virtual void WSlot333(); virtual void WSlot334(); virtual void WSlot335(); virtual void WSlot336(); virtual void WSlot337(); virtual void WSlot338();
    virtual void OnPickedUp(CBasePlayer* pNewOwner); // slot 339 (+0xa98)
    virtual void WSlot340(); virtual void WSlot341(); virtual void WSlot342(); virtual void WSlot343(); virtual void WSlot344();
    virtual const char* GetViewModel(int nIndex); // slot 345 (+0xac8)
    virtual const char* GetWorldModel();          // slot 346 (+0xad0)
    virtual const char* GetAnimPrefix();          // slot 347 (+0xad8)
    virtual void WSlot348(); virtual void WSlot349(); virtual void WSlot350(); virtual void WSlot351(); virtual void WSlot352(); virtual void WSlot353(); virtual void WSlot354();
    virtual int GetWeaponFlags(); // slot 355 (+0xb18)
    virtual void WSlot356(); virtual void WSlot357(); virtual void WSlot358(); virtual void WSlot359(); virtual void WSlot360(); virtual void WSlot361(); virtual void WSlot362(); virtual void WSlot363();
    virtual void WSlot364(); virtual void WSlot365(); virtual void WSlot366(); virtual void WSlot367(); virtual void WSlot368(); virtual void WSlot369(); virtual void WSlot370(); virtual void WSlot371();
    virtual void WSlot372(); virtual void WSlot373(); virtual void WSlot374(); virtual void WSlot375(); virtual void WSlot376(); virtual void WSlot377(); virtual void WSlot378(); virtual void WSlot379();
    virtual void WSlot380(); virtual void WSlot381(); virtual void WSlot382(); virtual void WSlot383();
    virtual acttable_t* ActivityList();  // slot 384 (+0xc00)
    virtual int ActivityListCount();     // slot 385 (+0xc08)
    virtual void WSlot386(); virtual void WSlot387(); virtual void WSlot388(); virtual void WSlot389(); virtual void WSlot390(); virtual void WSlot391(); virtual void WSlot392(); virtual void WSlot393();
    virtual void WSlot394(); virtual void WSlot395(); virtual void WSlot396(); virtual void WSlot397(); virtual void WSlot398(); virtual void WSlot399(); virtual void WSlot400(); virtual void WSlot401();
    virtual void WSlot402(); virtual void WSlot403(); virtual void WSlot404();
    virtual void LoadWeaponData(); // slot 405 (+0xca8)

    bool IsWeaponIdle();
    void ClearInReload();                                           // server.dll:0x7cc890 (57 B)
    void SetViewModelIndex(int32_t nIndex);                         // server.dll:0x7c8f70 (66 B)
    void SetTimeWeaponIdle(float flTime);                           // server.dll:0x7c7760 (71 B)
    bool HolsterIfAllowed();                                        // server.dll:0x7c7510 (46 B)
    void FallInit();                                                // server.dll:0x7c5300 (213 B)
    void Use(CBaseEntity* pActivator, CBaseEntity* pCaller);        // server.dll:0x7c57a0 (211 B)
    bool HasWeaponIdleTimeElapsed();                                // server.dll:0x7c7700 (84 B)
    bool HasAnyAmmo();                                              // server.dll:0x7c9610 (70 B)
    void SetViewModel();                                            // server.dll:0x7ca2f0 (135 B)
    void MaintainIdealActivity();                                   // server.dll:0x7ca870 (124 B)
    int ActivityOverride(int nBaseAct, bool* pRequired);            // server.dll:0x7cda70 (119 B)
    int GetMaxAmmo();                                               // server.dll:0x7e66c0 (85 B)

    CBaseHandle m_hOwner; // +0x7a8
    int32_t m_nViewModelIndex; // +0x7ac
    float m_flNextPrimaryAttack; // +0x7b0
    float m_flNextSecondaryAttack; // +0x7b4
    int32_t m_nQueuedAttack; // +0x7b8
    float m_flTimeAttackQueued; // +0x7bc
    int64_t m_iViewModelIndex; // +0x7c0
    int64_t m_iWorldModelIndex; // +0x7c8
    int32_t m_iState; // +0x7d0
    int32_t m_iPrimaryAmmoType; // +0x7d4
    int32_t m_iSecondaryAmmoType; // +0x7d8
    int32_t m_iClip1; // +0x7dc
    int32_t m_iClip2; // +0x7e0
    uint32_t m_bOnlyPump; // +0x7e4
    float m_flTimeWeaponIdle; // +0x7e8
    float m_flNextEmptySoundTime; // +0x7ec
    uint32_t m_fMinRange1; // +0x7f0
    uint32_t m_fMinRange2; // +0x7f4
    uint32_t m_fMaxRange1; // +0x7f8
    uint32_t m_fMaxRange2; // +0x7fc
    uint32_t m_fFireDuration; // +0x800
    uint32_t m_fMinAdvanceToRange1; // +0x804
    int32_t m_Activity; // +0x808
    int32_t m_iPrimaryAmmoCount; // +0x80c
    int64_t m_iSecondaryAmmoCount; // +0x810
    int64_t m_iszName; // +0x818
    bool m_bRemoveable; // +0x820
    bool m_bInReload; // +0x821
    bool m_bFireOnEmpty; // +0x822
    bool m_bFiresUnderwater; // +0x823
    bool m_bAltFiresUnderwater; // +0x824
    uint8_t m_bReloadsSingly[3]; // +0x825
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
static_assert(offsetof(CGameEntitySystem, m_nNumNetworkedEntities) == 0x2064, "CGameEntitySystem::m_nNumNetworkedEntities");

// ---- CGameRules (schema server.dll.json: sizeof 0x90, 2 fields) ----
class CGameRules {
public:
    virtual ~CGameRules();

    virtual void RuleSlot1(); virtual void RuleSlot2(); virtual void RuleSlot3(); virtual void RuleSlot4(); virtual void RuleSlot5(); virtual void RuleSlot6(); virtual void RuleSlot7(); virtual void RuleSlot8();
    virtual void RuleSlot9(); virtual void RuleSlot10(); virtual void RuleSlot11(); virtual void RuleSlot12(); virtual void RuleSlot13(); virtual void RuleSlot14(); virtual void RuleSlot15(); virtual void RuleSlot16();
    virtual void RuleSlot17(); virtual void RuleSlot18(); virtual void RuleSlot19(); virtual void RuleSlot20(); virtual void RuleSlot21(); virtual void RuleSlot22(); virtual void RuleSlot23(); virtual void RuleSlot24();
    virtual void RuleSlot25(); virtual void RuleSlot26();
    virtual int Damage_GetTimeBased();         // slot 27 (+0xd8)
    virtual int Damage_GetShouldGibCorpse();   // slot 28 (+0xe0)
    virtual int Damage_GetShowOnHud();         // slot 29 (+0xe8)
    virtual int Damage_GetNoPhysicsForce();    // slot 30 (+0xf0)
    virtual int Damage_GetShouldNotBleed();    // slot 31 (+0xf8)
    virtual void RuleSlot32(); virtual void RuleSlot33(); virtual void RuleSlot34(); virtual void RuleSlot35();
    virtual const CViewVectors* GetViewVectors() const; // slot 36 (+0x120)
    virtual void RuleSlot37(); virtual void RuleSlot38();
    virtual bool ShouldCollideEntity(); // slot 39 (+0x138)
    virtual void RuleSlot40(); virtual void RuleSlot41(); virtual void RuleSlot42(); virtual void RuleSlot43(); virtual void RuleSlot44(); virtual void RuleSlot45(); virtual void RuleSlot46(); virtual void RuleSlot47();
    virtual void RuleSlot48(); virtual void RuleSlot49(); virtual void RuleSlot50();
    virtual bool CanHaveWeapon(CBaseCombatWeapon* pWeapon); // slot 51 (+0x198)
    virtual void RuleSlot52(); virtual void RuleSlot53();
    virtual int GetCurrentMode();              // slot 54 (+0x1b0)
    virtual void RuleSlot55(); virtual void RuleSlot56(); virtual void RuleSlot57(); virtual void RuleSlot58(); virtual void RuleSlot59(); virtual void RuleSlot60(); virtual void RuleSlot61(); virtual void RuleSlot62();
    virtual bool ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, int nArg5); // slot 63 (+0x1f8)
    virtual void RuleSlot64(); virtual void RuleSlot65(); virtual void RuleSlot66(); virtual void RuleSlot67(); virtual void RuleSlot68(); virtual void RuleSlot69(); virtual void RuleSlot70();
    virtual void RuleSlot71(); virtual void RuleSlot72(); virtual void RuleSlot73(); virtual void RuleSlot74(); virtual void RuleSlot75(); virtual void RuleSlot76(); virtual void RuleSlot77(); virtual void RuleSlot78();
    virtual void RuleSlot79(); virtual void RuleSlot80(); virtual void RuleSlot81(); virtual void RuleSlot82(); virtual void RuleSlot83(); virtual void RuleSlot84(); virtual void RuleSlot85(); virtual void RuleSlot86();
    virtual void RuleSlot87(); virtual void RuleSlot88(); virtual void RuleSlot89(); virtual void RuleSlot90(); virtual void RuleSlot91(); virtual void RuleSlot92();
    virtual float FlWeaponRespawnTime(CBaseCombatWeapon* pWeapon); // slot 93 (+0x2e8)
    virtual void RuleSlot94();
    virtual void RuleSlot95(); virtual void RuleSlot96(); virtual void RuleSlot97(); virtual void RuleSlot98(); virtual void RuleSlot99(); virtual void RuleSlot100(); virtual void RuleSlot101(); virtual void RuleSlot102();
    virtual void RuleSlot103(); virtual void RuleSlot104(); virtual void RuleSlot105(); virtual void RuleSlot106(); virtual void RuleSlot107(); virtual void RuleSlot108(); virtual void RuleSlot109(); virtual void RuleSlot110();
    virtual void RuleSlot111();
    virtual int GetPlayerRuleStateA(CBasePlayer* pPlayer); // slot 112 (+0x380)
    virtual int GetPlayerRuleStateB(CBasePlayer* pPlayer); // slot 113 (+0x388)
    virtual int GetGameType();                 // slot 114 (+0x390)
    virtual void RuleSlot115(); virtual void RuleSlot116(); virtual void RuleSlot117(); virtual void RuleSlot118(); virtual void RuleSlot119(); virtual void RuleSlot120(); virtual void RuleSlot121(); virtual void RuleSlot122();
    virtual void RuleSlot123(); virtual void RuleSlot124(); virtual void RuleSlot125(); virtual void RuleSlot126(); virtual void RuleSlot127(); virtual void RuleSlot128(); virtual void RuleSlot129(); virtual void RuleSlot130();
    virtual void RuleSlot131(); virtual void RuleSlot132(); virtual void RuleSlot133(); virtual void RuleSlot134(); virtual void RuleSlot135(); virtual void RuleSlot136(); virtual void RuleSlot137(); virtual void RuleSlot138();
    virtual void RuleSlot139(); virtual void RuleSlot140(); virtual void RuleSlot141(); virtual void RuleSlot142(); virtual void RuleSlot143(); virtual void RuleSlot144(); virtual void RuleSlot145(); virtual void RuleSlot146();
    virtual void RuleSlot147(); virtual void RuleSlot148(); virtual void RuleSlot149(); virtual void RuleSlot150(); virtual void RuleSlot151(); virtual void RuleSlot152(); virtual void RuleSlot153(); virtual void RuleSlot154();
    virtual void RuleSlot155(); virtual void RuleSlot156(); virtual void RuleSlot157(); virtual void RuleSlot158(); virtual void RuleSlot159(); virtual void RuleSlot160(); virtual void RuleSlot161(); virtual void RuleSlot162();
    virtual void GetNextLevelName(char* pszNextMap, int nBufSize, bool bForce); // slot 163 (+0x518)

    char m_szQuestName[128]; // +0x8
    int32_t m_nQuestPhase; // +0x88 (schema type id of int32_t; the constructor clears 32 bits, server.dll:0x85ca9b)
};
static_assert(sizeof(CGameRules) == 0x90, "CGameRules size");
extern CGameRules* g_pGameRules;

// ---- CMultiplayRules (schema server.dll.json: sizeof 0xc8) ----
class CMultiplayRules : public CGameRules {
public:
    CUtlVectorRaw m_vecRuleSystems; // +0x90..+0xa8 (non-schema base span before m_flIntermissionEndTime)
    uint8_t m_flIntermissionEndTime[32]; // +0xa8

    bool IsModeEqual(int nMode);                                      // server.dll:0x209a60 (28 B)
    void ForwardRuleAction(void* a, void* b, void* c, void* d, void* e); // server.dll:0x85f0f0 (38 B)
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
    CBaseEntity* GetDeathScorer(CBaseEntity* pKiller, CBaseEntity* pInflictor); // server.dll:0x89a460 (169 B)
    Vector VecWeaponRespawnSpot(CBaseEntity* pWeapon);                // server.dll:0x89aaf0 (63 B)
    float FlItemRespawnTime();                                        // server.dll:0x89ac20 (82 B)
    QAngle VecItemRespawnSpotAngles(CBaseEntity* pItem);              // server.dll:0x89ac80 (63 B)
    bool IsMultiplayer();                                             // server.dll:0x89aef0 (24 B)
    void GetTaggedConVarList(KeyValuesRules* pCvarTagList);           // server.dll:0x89c5d0 (115 B)
};
static_assert(offsetof(CMultiplayRules, m_flIntermissionEndTime) == 0xa8, "CMultiplayRules::m_flIntermissionEndTime");
static_assert(sizeof(CMultiplayRules) == 0xc8, "CMultiplayRules size");

// ---- CBaseProp (server layout; named CBasePropServer to avoid ODR clash with client_props.h) ----
// src: schema (work/schemas/server.dll.json: CBaseProp 0x7e0, 4 fields)
class CBasePropServer : public CBaseAnimating {
public:
    uint32_t m_bModelOverrodeBlockLOS;      // +0x7a0
    int32_t m_iShapeType;                   // +0x7a4
    uint32_t m_bConformToCollisionBounds;   // +0x7a8
    uint8_t m_mPreferredCatchTransform[52]; // +0x7ac..+0x7e0
};
static_assert(offsetof(CBasePropServer, m_bModelOverrodeBlockLOS) == 0x7a0, "CBasePropServer::m_bModelOverrodeBlockLOS");
static_assert(sizeof(CBasePropServer) == 0x7e0, "CBasePropServer size");

class IBreakableWithPropDataServer {
public:
    virtual void BrkSlot0(); virtual void BrkSlot1(); virtual void BrkSlot2(); virtual void BrkSlot3();
    virtual void BrkSlot4(); virtual void BrkSlot5(); virtual void BrkSlot6(); virtual void BrkSlot7();
    virtual void BrkSlot8(); virtual void BrkSlot9(); virtual void BrkSlot10();
    virtual bool HasInteraction(int nInteraction); // slot 11 (+0x58)
};
static_assert(sizeof(IBreakableWithPropDataServer) == 0x08, "IBreakableWithPropDataServer size");

class IPlayerPickupVPhysics {
public:
    virtual Vector GetPuntImpulse();                       // server.dll:0x70f400 (114 B)
};
static_assert(sizeof(IPlayerPickupVPhysics) == 0x08, "IPlayerPickupVPhysics size");

// ---- CBreakableProp (schema server.dll.json: sizeof 0x9d8, 40 fields) ----
class CBreakableProp : public CBasePropServer, public IBreakableWithPropDataServer, public IPlayerPickupVPhysics {
public:
    Vector GetPuntImpulse() override;           // server.dll:0x70f400 (114 B)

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
    uint32_t m_bHasBreakPiecesOrCommands;              // +0x8b0
    float m_explodeDamage;                             // +0x8b4
    uint64_t m_explodeRadius;                          // +0x8b8
    uint64_t m_explosionDelay;                         // +0x8c0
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
    int32_t m_noGhostCollision;                        // +0x9d0
    float m_flClothScale;                              // +0x9d4
};
static_assert(offsetof(CBreakableProp, m_OnBreak) == 0x7f0, "CBreakableProp::m_OnBreak");
static_assert(offsetof(CBreakableProp, m_bUsePuntSound) == 0x9c4, "CBreakableProp::m_bUsePuntSound");
static_assert(offsetof(CBreakableProp, m_iszPuntSound) == 0x9c8, "CBreakableProp::m_iszPuntSound");
static_assert(sizeof(CBreakableProp) == 0x9d8, "CBreakableProp size");

class IMultiplayerPhysics {
public:
    virtual int64_t GetNavObstacleEntIndex();                                                      // server.dll:0x922080 (29 B)
    virtual void GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng);   // server.dll:0x927720 (236 B)
};
static_assert(sizeof(IMultiplayerPhysics) == 0x08, "IMultiplayerPhysics size");

// ---- CPhysicsProp (schema server.dll.json: sizeof 0xbe0, 35 fields) ----
class CPhysicsProp : public CBreakableProp, public IMultiplayerPhysics {
public:
    int64_t GetNavObstacleEntIndex() override;                                                     // server.dll:0x922080 (29 B)
    void GetObstacleBounds(Vector* pOrigin, Vector* pMins, Vector* pMaxs, QAngle* pAng) override;  // server.dll:0x927720 (236 B)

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

// ---- ragdoll_t (schema server.dll.json: sizeof 0x38, 4 fields) ----
struct ragdoll_t {
    CUtlVectorRaw list;      // +0x00 (24 B)
    CUtlVectorRaw boneIndex; // +0x18 (24 B)
    bool allowStretch;       // +0x30
    uint8_t unused[7];       // +0x31
};
static_assert(sizeof(ragdoll_t) == 0x38, "ragdoll_t size");

class IRagdollPropInterface {
public:
    virtual void RagdollSlot0();
};
static_assert(sizeof(IRagdollPropInterface) == 0x08, "IRagdollPropInterface size");

// ---- CRagdollProp (schema server.dll.json: sizeof 0x960, 28 fields) ----
class CRagdollProp : public CBaseAnimating, public IRagdollPropInterface {
public:
    void PreSave();                                // server.dll:0x8bf910 (72 B)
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
