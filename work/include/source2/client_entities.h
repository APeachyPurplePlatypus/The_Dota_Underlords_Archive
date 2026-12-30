#pragma once
// src: schema (work/schemas/client.dll.json â€” Source 2 client entity & component layouts)
// Verified against RTTI vtables and schema sizes in client.dll (C_BaseEntity 0x4d8,
// C_BaseModelEntity 0x6e8, C_BaseAnimating 0x898, C_BaseFlex 0xa58, C_BaseCombatCharacter 0xba8,
// C_BasePlayer 0x14a8, C_BaseViewModel 0x928, C_BaseCombatWeapon 0x980, C_PlayerResource 0x998,
// C_EconEntity 0xbf0, C_EconWearable 0xbf8, CGameSceneNode 0x160, CSkeletonInstance 0x4c0,
// CRenderComponent 0xa8).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "entity_common.h"
#include "networkvar.h"
#include "scene_node_handle.h"
#include "tier0_fastmutex.h" // CThreadFastMutex
#include "pose_data.h"
#include "anim_tag_listener_helper.h"
#include "gameeventlistener.h"

extern "C" __declspec(dllimport) void DevWarning(int level, const char* fmt, ...);

// class Vector / class QAngle: the single definition in mathlib/vector.h (SDK member functions), with the SDK's
// member-wise operator= (value structs holding a Vector are copied float by float: schema class ops
// server.dll:0x315450 sSpiritInfo op 1, fifteen dword moves for five vectors).
#ifndef SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#endif
// Legacy opt-out: a source written against the plain-struct Vector (aggregate `Vector v = { x, y, z }` whose code
// changes once the SDK constructors exist) defines SOURCE2_MATHLIB_NO_SDK_VECTOR_CTORS before its includes; every
// such source is listed in work/notes/legacy-header-users.md for conversion.
#if !defined(SOURCE2_MATHLIB_SDK_VECTOR_CTORS) && !defined(SOURCE2_MATHLIB_NO_SDK_VECTOR_CTORS)
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#endif
#include "mathlib/vector.h"
#include "studio_sequence.h"
#ifndef SOURCE2_MATHLIB_VECTOR_HAS_SDK_ASSIGN
#error "mathlib/vector.h was included before the entity headers without SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN: include the entity header first"
#endif

extern Vector vec3_origin; // src: client.dll:0x111d0b0

template <class K, class V> class CUtlHashtable; // tier1/utlhashtable.h
struct CUtlStringToken;                         // tier1_containers.h
class CTakeDamageInfo;                          // takedamageinfo.h

struct EntIndex_t {
    int32_t m_nValue;
    EntIndex_t() : m_nValue(-1) {}
    explicit EntIndex_t(int32_t v) : m_nValue(v) {}
};
static_assert(sizeof(EntIndex_t) == 4, "EntIndex_t size");

// Same leading layout as the server CGlobalVarsBase (server_entities.h): game code reads +0x0c as gpGlobals->frametime
// (CGameMovement::Accelerate client.dll:0x859ec0, AddGravity 0x85d180), +0x14 as maxClients (== 1 test, 0x7d11b0),
// +0x18 as tickcount and +0x1c as interval_per_tick (TIME_TO_TICKS in 0x7cd0a0).
struct CGlobalVarsClient {
    explicit CGlobalVarsClient(bool bIsClient); // Source SDK CGlobalVarsBase form; expanded into CSource2Client::SetGlobals client.dll:0x819bc0

    float m_flRealTime;       // +0x00 (guess: name from the server struct / SDK realtime)
    int32_t m_nFrameCount;    // +0x04 (guess: SDK framecount)
    float m_flAbsFrameTime;   // +0x08 (guess: SDK absoluteframetime)
    float m_flFrameTime;      // +0x0c
    float m_flCurTime;        // +0x10
    int32_t m_nMaxClients;    // +0x14
    int32_t m_nTickCount;     // +0x18
    float m_flTickInterval;   // +0x1c
    float m_flInterpolatedFrameTime; // +0x20 guess: float returned by ReadClientFrameTime after m_pfnInit(0) (outside simulation); real name unknown
    int32_t m_nSimTicksThisFrame; // +0x24 guess: SDK simTicksThisFrame position; no reader evidence
    void (*m_pfnInit)(int);   // +0x28
    bool m_bInitialized;      // +0x30
    bool m_bOverride;         // +0x31
};
static_assert(offsetof(CGlobalVarsClient, m_flFrameTime) == 0x0c, "CGlobalVarsClient::m_flFrameTime offset");
static_assert(offsetof(CGlobalVarsClient, m_flCurTime) == 0x10, "CGlobalVarsClient::m_flCurTime offset");
static_assert(offsetof(CGlobalVarsClient, m_nTickCount) == 0x18, "CGlobalVarsClient::m_nTickCount offset");
static_assert(offsetof(CGlobalVarsClient, m_flInterpolatedFrameTime) == 0x20, "CGlobalVarsClient::m_flInterpolatedFrameTime offset");
static_assert(offsetof(CGlobalVarsClient, m_pfnInit) == 0x28, "CGlobalVarsClient::m_pfnInit offset");
static_assert(offsetof(CGlobalVarsClient, m_bInitialized) == 0x30, "CGlobalVarsClient::m_bInitialized offset");
static_assert(offsetof(CGlobalVarsClient, m_bOverride) == 0x31, "CGlobalVarsClient::m_bOverride offset");

extern CGlobalVarsClient* g_pClientGlobalVars; // src: client.dll:0x105fa28

// noinline: approved exception (AGENTS.md 2026-12-27): __forceinline on ReadClientCurTime()
static __forceinline float ReadClientCurTime() {
    CGlobalVarsClient* pVar = g_pClientGlobalVars;
    if (!pVar) {
        return 0.0f;
    }
    if (!pVar->m_bOverride && !pVar->m_bInitialized && pVar->m_pfnInit) {
        pVar->m_pfnInit(1);
    }
    return pVar->m_flCurTime;
}

static inline float ReadClientFrameTime() {
    CGlobalVarsClient* pVar = g_pClientGlobalVars;
    if (!pVar) {
        return 0.0f;
    }
    if (!pVar->m_bOverride && pVar->m_bInitialized && pVar->m_pfnInit) {
        pVar->m_pfnInit(0);
    }
    return pVar->m_flInterpolatedFrameTime;
}

struct CNetworkVarChainer {
    void* m_pEntity;           // +0x00
    uint16_t m_PathIndex;      // +0x08
    uint16_t m_nPathAlign;     // +0x0a
    uint32_t m_nPathReserved;  // +0x0c
    void* m_pOuterOwner;       // +0x10
};
static_assert(sizeof(CNetworkVarChainer) == 0x18, "CNetworkVarChainer size");

struct typedescription_t;
struct optimized_datamap_t;

struct datamap_t {
    typedescription_t* dataDesc;              // +0x00
    int32_t dataNumFields;                    // +0x08
    int32_t m_nAlign0C;                       // +0x0c
    const char* dataClassName;                // +0x10
    datamap_t* baseMap;                       // +0x18
    int32_t m_nPackedSize;                    // +0x20
    int32_t m_nPackedSizeAlign;               // +0x24
    optimized_datamap_t* m_pOptimizedDataMap; // +0x28
    void* m_pExtra;                           // +0x30
};
static_assert(offsetof(datamap_t, dataClassName) == 0x10, "datamap_t::dataClassName offset");
static_assert(offsetof(datamap_t, m_nPackedSize) == 0x20, "datamap_t::m_nPackedSize offset");
static_assert(offsetof(datamap_t, m_pOptimizedDataMap) == 0x28, "datamap_t::m_pOptimizedDataMap offset");

// src: RTTI .?AVCEntityComponent@@; mac552 typeinfo "CEntityComponent" (no bases); schema CEntityComponent (sizeof 8).
// The three-slot vtable is the whole interface: every direct subclass without virtuals of its own has exactly three
// slots on Windows, mac and Linux (CHitboxComponent client.dll:0xd59598 / server.dll:0xc933b0, CRenderComponent,
// CScriptComponent, CHealthComponent, CLightComponent), so there is NO virtual destructor (so6's finding; the schema
// class ops destroy CHitboxComponent through the non-virtual destructor client.dll:0x24ccd0).
class CSchemaClassBinding;
struct ScriptClassDesc_t;
class CEntityComponent {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00): client.dll:0x24b960 (12-byte binding getter)
    virtual datamap_t* GetDataDescMap();                  // slot 1 (+0x08): client.dll:0x24b970
    virtual ScriptClassDesc_t* GetScriptDesc();           // slot 2 (+0x10): client.dll:0x24d3b0 -> static description 0x24d3c0
};
static_assert(sizeof(CEntityComponent) == 0x08, "CEntityComponent size");

// src: RTTI .?AVCHitboxComponent@@ : CEntityComponent; schema CHitboxComponent (sizeof 0x18, no schema fields).
// Constructor inline (vtable, index = -1: schema class ops client.dll:0x3130b0 / server.dll:0x44bb80); the destructor is
// out of line and not virtual (client.dll:0x24ccd0: releases the component's entry of the global table 0x114d540 and
// puts the index on its free list).
class CHitboxComponent : public CEntityComponent {
public:
    CSchemaClassBinding* Schema_DynamicBinding() override;
    datamap_t* GetDataDescMap() override;
    ScriptClassDesc_t* GetScriptDesc() override;
    ~CHitboxComponent(); // src: client.dll:0x24ccd0

    int32_t m_nTableIndex = -1; // +0x08 guess: name; index into the global component table (allocated by client.dll:0x24b980)
    int32_t m_nTableSerial;     // +0x0c guess: name; copied by the class ops, not set by the constructor
    void* m_pOwner;             // +0x10 guess: name and pointee; copied by the class ops, not set by the constructor
};
static_assert(sizeof(CHitboxComponent) == 0x18, "CHitboxComponent size");

// The interpolated variable of CRenderComponent::m_bEnableRendering (constructed inline by client.dll:0x252630, 0x48 bytes).
// Its destructor is the one of CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true,
// CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t> > (client.dll:0x2590a0 / server.dll:0x0b3820, recorded from
// work/src/tus/interpolated_var_instances.cpp), so the member carries that name here. The template itself lives in
// interpolated_var.h, which cannot be included next to this header yet (both define Color); the complete object is a
// CInterpolatedVarProcedural<EnableRenderingInfo_t> (RTTI: vtables client.dll:0xd58b68 over 0xd58fd8, chain
// CInterpolatedVarProcedural : CInterpolatedVarBase : CInterpolatedVarProceduralBase : CInterpolatedVarArrayBase :
// IInterpolatedVar), whose members past +0x28 are folded into this specialization until the two headers are unified.
struct EnableRenderingInfo_t;
template <typename T> class CGlobalInterpolationLerpFuncs;
template <typename T, bool ALLOW_STATIC, bool PROCEDURAL, typename LERP_FUNCS> class CInterpolatedVarArrayBase;
template <>
class CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t> > {
public:
    virtual ~CInterpolatedVarArrayBase(); // src: client.dll:0x2590a0, server.dll:0x0b3820 (out of line; called by the CRenderComponent destructor)

    void* m_pValue;                // +0x08
    void* m_pVarHistory;           // +0x10
    int32_t m_nMaxCount;           // +0x18
    int32_t m_nType;               // +0x1c
    uint8_t m_nInterpFlags0;       // +0x20
    uint8_t m_nInterpFlags1;       // +0x21
    uint8_t m_nInterpFlags2;       // +0x22
    uint8_t m_nInterpFlags3;       // +0x23
    void* m_pLastNetworkedValue;   // +0x28
    void* m_pLoopingHistory;       // +0x30
    const char* m_pszDebugName;    // +0x38
    void* m_pOwnerVar;             // +0x40
};
typedef CInterpolatedVarArrayBase<EnableRenderingInfo_t, false, true, CGlobalInterpolationLerpFuncs<EnableRenderingInfo_t> >
    CInterpolatedVarEnableRendering_t; // guess: typedef name
static_assert(sizeof(CInterpolatedVarEnableRendering_t) == 0x48, "CInterpolatedVar<EnableRenderingInfo_t> size");

class CRenderComponent : public CEntityComponent {
public:
    CRenderComponent(); // src: client.dll:0x252630
    ~CRenderComponent() {} // not virtual; expanded in ops 3 / 5 of the schema class ops (vtable re-store, member destructors)
    CRenderComponent& operator=(const CRenderComponent& src); // src: client.dll:0x313a10 / server.dll:0x44c300 (out of line)
    CSchemaClassBinding* Schema_DynamicBinding() override;
    datamap_t* GetDataDescMap() override;
    ScriptClassDesc_t* GetScriptDesc() override;
    static datamap_t m_DataMap;

    CEntityInstance* m_pEntity;                               // +0x08
    CNetworkVarChainer __m_pChainEntity;                      // +0x10..+0x28
    CUtlVector<void*> m_vecRenderCallbacks;                   // +0x28..+0x40 guess: name and element type (8-byte elements, copied by client.dll:0x1ca1f0)
    bool m_bIsRenderingWithViewModels;                        // +0x40
    uint32_t m_nSplitscreenFlags;                             // +0x44
    uint64_t m_hRenderableHandle;                             // +0x48
    bool m_bEnableRendering;                                  // +0x50
    CInterpolatedVarEnableRendering_t m_iv_bEnableRendering;  // +0x58..+0xa0
    bool m_bInterpolationReadyToDraw;                         // +0xa0
};
static_assert(offsetof(CRenderComponent, m_bEnableRendering) == 0x50, "CRenderComponent::m_bEnableRendering offset");
static_assert(offsetof(CRenderComponent, m_bInterpolationReadyToDraw) == 0xa0, "CRenderComponent::m_bInterpolationReadyToDraw offset");
static_assert(sizeof(CRenderComponent) == 0xa8, "CRenderComponent size");

struct HSequence; // studio_sequence.h
class CSkeletonInstance;

struct CAnimSequenceArg {
    uint64_t m_nRaw;
    CAnimSequenceArg(const CAnimSequenceArg& o) : m_nRaw(o.m_nRaw) {}
};

// The one definition for both modules (client.dll vtable 0xe57cd0, server.dll 0xefa420: 26 slots, the same ones pure and empty).
class CSkeletonAnimationController {
public:
    // slot 0: the schema binding getter (op 6 of the schema class ops client.dll:0x2f9f00 tail-calls it). The real name of
    // this base is CSkeletonAnimationController (RTTI / mac552 typeinfo; 26 slots, no virtual destructor).
    virtual CSchemaClassBinding* Schema_DynamicBinding(); virtual void v01(); virtual void SetSkeleton(void* pSkeleton); virtual void v03(); virtual void v04();
    virtual void v05();
    // slot 6 (+0x30) guess: the name and both parameter names. The client override (client.dll:0x5f4510) reads an entity and an int
    // it compares with 2; the server override (server.dll:0x6fb1c0) reads neither, and no call shows what the server passes.
    // The entity type is the client's in both modules, because the shared headers have no alias for it.
    virtual void OnModelChanged(class C_BaseEntity* pOwner, int32_t nUpdateType);
    virtual void RemoveAllLayers(); // slot 7 (+0x38) guess: name; purges the overlays (client.dll:0x5fb470, server.dll:0x700140)
    virtual void v08();
    virtual void PreDataUpdate(class C_BaseEntity* pOwner, int32_t nUpdateType); // slot 9 (+0x48) guess: name; client.dll:0x8e0bad
    virtual void v10(); virtual void v11(); virtual void v12();
    virtual void DispatchAnimEvents(float flAnimTime, class C_BaseEntity* pOwner); // slot 13 (+0x68) client.dll:0x5f8670 str "DispatchAnimEvents"
    virtual void v14();
    virtual void v15();
    virtual void UpdateAnimationInterval(CAnimSequenceArg a, CAnimSequenceArg b); // slot 16 (+0x80) guess: name; client.dll:0x5fbc60, server.dll:0x700470
    virtual void SetAnimationListFlag4(bool enabled); // src: guess - slot 17, client.dll:0x5f5420 toggles bit 0x4
    virtual void v18();
    virtual bool IsSequenceFinished(); // slot 19 (+0x98), client.dll:0x5df440 returns m_bSequenceFinished
    virtual void v20();
    virtual float SequenceDuration(HSequence hSequence); // slot 21 (+0xa8) guess: name (public SDK); client.dll:0x5fd290 divides its result by the gesture duration
    virtual void SetPlaybackRate(float flPlaybackRate); // slot 22 (+0xb0) guess: name; client.dll:0x5f6f30 (string), 0x5f7170
    virtual void SetSequence(HSequence hSequence, int32_t nFlags); // slot 23 (+0xb8) guess: names; client.dll:0x5f7650
    virtual HSequence GetSequence(); // slot 24 (+0xc0) public SDK name; the result object is the hidden second argument, client.dll:0x7aaa16 reads it through rax

    virtual void ExtractBbox(Vector& mins, Vector& maxs); // slot 25 (+0xc8) server.dll:0x805b17, the box of the current sequence; public SDK name
    CSkeletonInstance* m_pSkeletonInstance; // +0x08
};
static_assert(sizeof(CSkeletonAnimationController) == 0x10, "CSkeletonAnimationController size");

// src: public Source SDK 2013 public/networkvar.h (CNetworkArray element access + memcmp write-on-change)
template <class T, int COUNT>
class CNetworkArrayBase {
public:
    const T& Get(int i) const { return m_Value[i]; }
    const T& operator[](int i) const { return m_Value[i]; }
    void Set(int i, const T& val) {
        if (memcmp(&m_Value[i], &val, sizeof(T)) != 0)
            m_Value[i] = val;
    }
    operator T*() { return m_Value; }
    operator const T*() const { return m_Value; }
    T m_Value[COUNT];
};

// Schema: client.dll C_BaseAnimatingController prefix after the common skeleton base.
class ISkeletonAnimationController : public CSkeletonAnimationController {
public:
    void OnOwnerSpawned(); // src: client.dll:0x5f4c90
    void UnregisterInterpolatedVars(); // src: client.dll:0x5f4e10
    void OnClientSideAnimationChanged(); // src: client.dll:0x5f4f40

    void* m_pAnimGraphListenerVtable;           // +0x0010
    // The base layer (0x40 B, schema m_baseLayer), a CNetworkedSequenceOperation (client.dll:0x7621a0): the sequence, then the cycle
    uint8_t m_baseLayer[0x10];                  // +0x0018
    float m_flBaseLayerCycle;                   // +0x0028 (m_baseLayer.m_flCycle)
    uint8_t m_baseLayer2C[0x2c];                // +0x002c
    bool m_bSequenceFinished;                   // +0x0058
    uint8_t m_bSequenceFinishedAlign[3];        // +0x0059
    float m_flGroundSpeed;                      // +0x005c
    float m_flLastEventCycle;                   // +0x0060
    float m_flLastEventAnimTime;                // +0x0064
    uint8_t m_flPlaybackRate[24];               // +0x0068
    float m_flPrevAnimTime;                     // +0x0080
    CNetworkArrayBase<float, 24> m_flPoseParameter; // +0x0084
    bool m_bClientSideAnimation;                // +0x00e4
    bool m_bNetworkedAnimationInputsChanged;    // +0x00e5
    int8_t m_nPrevNewSequenceParity;            // +0x00e6
    int8_t m_nPrevResetEventsParity;            // +0x00e7
    int32_t m_nNewSequenceParity;               // +0x00e8
    int32_t m_nResetEventsParity;               // +0x00ec
    float m_flIKGroundContactTime;              // +0x00f0
    float m_flIKGroundMinHeight;                // +0x00f4
    float m_flIKGroundMaxHeight;                // +0x00f8
    // src: str - C_BaseAnimatingController data description, client.dll:0x5f30f0
    uint8_t m_flIkZAdjustAmount[28];            // +0x00fc
    float m_flCachedSequenceCycleRate;          // +0x0118
    float m_flCachedGroundSpeed;                // +0x011c
    float m_flCachedOneMinusLastVisibleCycle;   // +0x0120
    bool m_bModelHasNoPoseParams;               // +0x0124
    bool m_bNotifyWhenSequenceFinished;         // +0x0125
    alignas(4) uint8_t m_SequenceTransitioner[0x238]; // +0x0128
    class CAnimGraphSaveableInstance* m_pAnimGraphInstance; // +0x0360
    CAnimTagListenerHelper<ISequenceFinishedAnimTag> m_SeqFinishedListener; // +0x0368
    void* m_pAnimGraphTagRef;                   // +0x0388
    void* m_pAnimGraphSecondary;                // +0x0390
    void* m_pAnimGraphReserved;                 // +0x0398
};
static_assert(offsetof(ISkeletonAnimationController, m_flPoseParameter) == 0x84, "ISkeletonAnimationController::m_flPoseParameter offset");
static_assert(offsetof(ISkeletonAnimationController, m_pAnimGraphInstance) == 0x360, "ISkeletonAnimationController::m_pAnimGraphInstance offset");
static_assert(sizeof(ISkeletonAnimationController) == 0x3a0, "ISkeletonAnimationController size");
static_assert(offsetof(ISkeletonAnimationController, m_bSequenceFinished) == 0x58, "ISkeletonAnimationController::m_bSequenceFinished offset");
static_assert(offsetof(ISkeletonAnimationController, m_flGroundSpeed) == 0x5c, "ISkeletonAnimationController::m_flGroundSpeed offset");
static_assert(offsetof(ISkeletonAnimationController, m_bClientSideAnimation) == 0xe4, "ISkeletonAnimationController::m_bClientSideAnimation offset");
static_assert(offsetof(ISkeletonAnimationController, m_bNotifyWhenSequenceFinished) == 0x125, "sequence notification offset");
static_assert(offsetof(ISkeletonAnimationController, m_SequenceTransitioner) == 0x128, "ISkeletonAnimationController::m_SequenceTransitioner offset");

class CNetworkOriginCellCoordQuantizedVector;

// guess: name. The object a chained network variable reports its changes to. src: slot 0 called with (vector, offset, -1, path)
// by client.dll:0x71c250 / server.dll:0x7697d0
class INetworkOriginChangeListener {
public:
    virtual void NetworkStateChanged(CNetworkOriginCellCoordQuantizedVector* pVector, uint32_t nOffset, int32_t nArrayIdx, int16_t nPathIndex); // slot 0
};

class CNetworkOriginCellCoordQuantizedVector {
public:
    void UpdateCell(int nAxis); // src: client.dll:0x7353f0; guess: name (recomputes the cell number and the position in the cell)

    Vector m_vecValue;                             // +0x00 the origin itself (read by client.dll:0x713f60, 0x71bd20; written by 0x71c250)
    uint32_t m_nAlign0C;                           // +0x0c
    INetworkOriginChangeListener* m_pChainEntity;  // +0x10

    uint16_t m_cellX; // +0x0018
    uint16_t m_cellY; // +0x001a
    uint16_t m_cellZ; // +0x001c
    int16_t m_nOutsideWorld; // +0x001e
    uint8_t m_vecX[24]; // +0x0020
    uint8_t m_vecY[24]; // +0x0038
    uint8_t m_vecZ[24]; // +0x0050
};
static_assert(sizeof(CNetworkOriginCellCoordQuantizedVector) == 0x68, "CNetworkOriginCellCoordQuantizedVector size");

class CEntityInstance;
class CSkeletonInstance;
struct matrix3x4_t;
void SetIdentityMatrix(matrix3x4_t& matrix); // src: public/mathlib/mathlib.h; server.dll:0xb8e9b0, client.dll:0xb57de0
void AngleMatrix(const QAngle& angles, const Vector& vecPosition, float flScale, matrix3x4_t& matrix); // src: server.dll:0xb889f0, client.dll:0xb519d0; guess: scale overload

// src: guess - base with virtual deleting destructor for CGameSceneNode interpolated vars (+0x68, +0x70);
//      distinct from IInterpolatedVar (interpolated_var.h) so both headers can coexist (client.dll:0x618380).
class CGameSceneNodeInterpVar {
public:
    virtual ~CGameSceneNodeInterpVar() {}
};

class CGameSceneNode {
public:
    virtual void v0(); virtual ~CGameSceneNode(); // slot 1, server.dll:0x0afa30
    virtual void v2(void* pOwner = nullptr);
    virtual void Init(const char* pszName, CEntityInstance* pOwner); // slot 3 (+0x18), server.dll:0x756e90, client.dll:0x714750; guess: name
    virtual void v4(); virtual void v5();
    virtual void DetachFromEntity(class CEntityInstance* pEntity); // slot 6 (+0x30): server.dll:0x758040; guess: name
    virtual void OnDormantStateChanged(CEntityInstance* pEntity, int nOldState, int nNewState); // slot 7 (+0x38), server.dll:0x757ea0, client.dll:0x716f80; guess: name
    virtual CSkeletonInstance* GetSkeletonInstance(); // slot 8 (+0x40)
    virtual void* GetSkeletonForAnim();               // slot 9 (+0x48)
    virtual void InvalidateRecursive(int nChangeFlags); // slot 10 (+0x50) server.dll:0x75a2e0, client.dll:0x71a410 guess: name; takes a set of change bits
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void OnInvalidate(int nChangeFlags); // slot 15 (+0x78) server.dll:0x75a520, client.dll:0x71a650 guess: name; processes pending change bits
    virtual void PreParentChanged(bool bIsFromNetwork);  // slot 16 (+0x80), server.dll:0x75aa70, client.dll:0x71ae20; guess: name
    virtual void PostParentChanged(bool bIsFromNetwork); // slot 17 (+0x88), server.dll:0x75aa80, client.dll:0x71ae30; guess: name
    virtual void ReapplyParent(); // slot 18 (+0x90), server.dll:0x757960, client.dll:0x7150e0; guess: name
    virtual void v19();
    virtual void PostDataUpdate(int nUpdateType); // slot 20 (+0xa0), server.dll:0x757d50, client.dll:0x715480; public SDK name
    virtual void v21(); virtual void v22();
    virtual void v23();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIndex, ChangeAccessorFieldPathIndex_t nPathIndex); // slot 24 (+0xc0): server.dll:0x7598b0

    void DetachFromCurrentParent(); // src: server.dll:0x758980, client.dll:0x718670; guess: name
    void SetParent(CGameSceneNode* pParent, CUtlStringToken nAttachName, const matrix3x4_t* pOffset); // src: server.dll:0x75ad90; guess: name
    void NotifyParentChanged(CGameSceneNode* pOldParent); // src: server.dll:0x75aac0; guess: name

    void UpdateWorldSpace(); // src: client.dll:0x259a60
    void UpdateWorldTransform(); // src: client.dll:0x719170
    void EstimateVelocity(Vector* pOut); // src: client.dll:0x717320
    // The node links itself to the node of m_hParent; false when that fails. str "CGameSceneNode::StartHierarchicalAttachment: "
    bool StartHierarchicalAttachment(); // src: server.dll:0x758540, client.dll:0x717c70
    void ClearParentHandle();           // src: server.dll:0x75b350 guess: name; keeps the place in the world
    void OnParentSet() {                // src: slot 17, server.dll:0x75aa80 guess: name
        if (m_hParent.Get() && !StartHierarchicalAttachment())
            ClearParentHandle();
    }
    void SetAbsOrigin(const Vector& vecOrigin); // src: client.dll:0x719bf0 (public SDK name)
    void SetAbsAngles(const QAngle& angles); // src: client.dll:0x719f40 (compares with and stores m_angAbsRotation, +0x114; public SDK name)
    void SetLocalOrigin(const Vector& vecOrigin); // src: server.dll:0x759770 (public SDK name)
    void SetLocalAngles(const QAngle& angles); // src: server.dll:0x7598b0 (compares with and stores m_angRotation, +0xf8; SDK CBaseEntity::SetLocalAngles work moved to the scene node)
    void SetLocalTransform(const Vector& vecOrigin, const QAngle& angles, float flScale); // src: server.dll:0x758fb0 guess: name; small differences are ignored
    void SetAbsScale(float flScale); // src: server.dll:0x75a100 guess: name
    void SetLocalScale(float flScale); // src: client.dll:0x71a220 guess: name (stores the scale of the node, +0x120)
    static void FlushPendingInvalidations(); // src: server.dll:0x759240, client.dll:0x718fd0 guess: name; flushes deferred callbacks when depth hits 0
    const Vector& GetAbsOrigin() {
        UpdateWorldSpace();
        return m_vecAbsOrigin;
    }
    const QAngle& GetAbsAngles() {
        UpdateWorldSpace();
        return m_angAbsRotation;
    }
    float GetAbsScale() {
        UpdateWorldSpace();
        return m_flAbsScale;
    }

    uint64_t m_bDirtyHierarchyFlags; // +0x08 (schema bitfields at +0x00..+0x10)

    uint8_t m_mNodeToWorld[48]; // +0x0010
    void* m_pOwner; // +0x0040 the entity (untyped: server and client sources share this class)
    CGameSceneNode* m_pParent; // +0x0048
    void* m_pChild; // +0x0050
    // The schema gives m_pNextSibling a 32-byte span before m_hParent. The constructor (server.dll:0x756ab0) clears the first two
    // pointers one by one, so the tail holds members of its own.
    CGameSceneNode* m_pNextSibling; // +0x0058, server.dll:0x75b310
    void* m_pAlignedData;           // +0x0060, src: guess - tagged allocation released by the destructor
    CGameSceneNodeInterpVar* m_pInterpVar;   // +0x0068 guess: name (unregistered from owner's VarMap and deleted in CGameSceneNode::DetachFromEntity)
    CGameSceneNodeInterpVar* m_pInterpState; // +0x0070 guess: name (passed to EvalInterpolatedNodeTransform in client.dll:0x764dd0)
    CGameSceneNodeHandle m_hParent; // +0x0078
    CNetworkOriginCellCoordQuantizedVector m_vecOrigin; // +0x0088 (104 B)
    uint64_t m_vecOriginState; // +0x00f0 (schema m_vecOrigin span 112 B)
    QAngle m_angRotation; // +0x00f8
    float m_flScale; // +0x0104
    Vector m_vecAbsOrigin; // +0x0108
    QAngle m_angAbsRotation; // +0x0114
    float m_flAbsScale; // +0x0120
    int16_t m_nParentAttachmentOrBone; // +0x0124
    bool m_bDebugAbsOriginChanges; // +0x0126
    bool m_bDormant; // +0x0127
    uint8_t m_bForceParentToBeNetworked[3]; // +0x0128
    int8_t m_nHierarchicalDepth; // +0x012b
    int8_t m_nHierarchyType; // +0x012c
    uint8_t m_nDoNotSetAnimTimeInInvalidatePhysicsCount[3]; // +0x012d
    CUtlStringToken m_name; // +0x0130
    uint8_t m_nWorldSpaceDirtyFlags; // +0x0134 guess: name; UpdateWorldSpace (server.dll:0xb49a0) works when it is not 0, 0x7593e0 clears it
    uint32_t m_WorldSpaceMutex[4]; // +0x0138 guess: name; a CThreadFastMutex, taken by UpdateWorldSpace (thread id at +0)
    CBaseHandle m_hierarchyAttachName; // +0x0148
    float m_flZOffset; // +0x014c
    uint8_t m_vRenderOrigin[12]; // +0x0150 (Vector; kept as byte array for existing reinterpret_cast callers)
    int32_t m_nPendingChangeFlags; // +0x015c guess: name; accumulated change flags for OnInvalidate (server.dll:0x75a2e0)
};
static_assert(offsetof(CGameSceneNode, m_pAlignedData) == 0x60, "CGameSceneNode allocation offset");
static_assert(offsetof(CGameSceneNode, m_pInterpState) == 0x70, "CGameSceneNode::m_pInterpState offset");
static_assert(offsetof(CGameSceneNode, m_pOwner) == 0x40, "CGameSceneNode::m_pOwner offset");
static_assert(offsetof(CGameSceneNode, m_nPendingChangeFlags) == 0x15c, "CGameSceneNode::m_nPendingChangeFlags offset");
static_assert(sizeof(CGameSceneNode) == 0x160, "CGameSceneNode size");

template <class T> class CWeakHandle; // resource_strong_handle.h

// Schema: work/schemas/client.dll.json CModelState (sizeof 0x240, 8 sparse schema fields)
struct CModelState {
    void* m_pVTable;                        // +0x000
    uint8_t m_OpaqueModelHeader[0x08];      // +0x008..+0x010 // RULE-EXCEPTION: filler-member, opaque non-schema span (sparse 8-field schema in client.dll)
    CPoseData m_Pose;                       // +0x010 guess: name; starts as the bind pose (server.dll:0x78a850), like the next one
    uint8_t m_OpaquePoseGap[0x18];          // +0x028..+0x040 // RULE-EXCEPTION: filler-member, opaque non-schema span
    CPoseData m_SecondPose;                 // +0x040 guess: name
    uint8_t m_OpaquePoseTail[0x28];         // +0x058..+0x080 // RULE-EXCEPTION: filler-member, opaque non-schema span
    matrix3x4_t* m_pWorldSpaceBoneTransforms; // +0x080 guess: name; world-space bone matrix array (client.dll:0x2f6df0, 0x5f0380)
    uint32_t* m_pWorldSpaceBoneValidBits;     // +0x088 guess: name; computed-bone bitmask (client.dll:0x2f6df0, 0x5f0380)
    uint32_t m_nWorldSpaceBoneFlags;          // +0x090 guess: name (client.dll:0x2f6df0)
    uint16_t m_nWorldSpaceBoneCount;          // +0x094 guess: name; bone count for m_pWorldSpaceBoneTransforms (client.dll:0x2f6df0, 0x5f0380)
    uint8_t m_OpaquePoseTailEnd[0x0a];      // +0x096..+0x0a0 // RULE-EXCEPTION: filler-member, opaque non-schema span
    void* m_hModel;                         // +0x0a0
    CUtlSymbolLarge m_ModelName;            // +0x0a8
    uint8_t m_OpaqueClothHeader[0x08];      // +0x0b0..+0x0b8 // RULE-EXCEPTION: filler-member, opaque non-schema span
    const void* m_hPhysicsModel;            // +0x0b8 guess: name; copy of m_hModel made with the aggregate (server.dll:0x78783f)
    uint8_t m_OpaqueClothTail[0x18];        // +0x0c0..+0x0d8 // RULE-EXCEPTION: filler-member, opaque non-schema span
    void* m_hRenderCallback;                // +0x0d8 guess: name; the entry in CRenderComponent::m_vecRenderCallbacks (client.dll:0x76f70b)
    class IPhysAggregateInstance* m_pVPhysicsAggregate; // +0x0e0 // guess: name (public Source 2 schema CModelState); CheckWaterJump client.dll:0x858d15
    bool m_bClientClothCreationSuppressed;  // +0x0e8
    class IModelStateSkeletonSource* m_pSkeletonSource; // +0x0f0 guess: name; gives the skeleton for 0x787460 when the aggregate has none (server.dll:0x78796c)
    uint8_t m_OpaqueMeshHeader[0x90];       // +0x0f8..+0x188 // RULE-EXCEPTION: filler-member, opaque non-schema span (sparse 8-field schema in client.dll)
    uint64_t m_MeshGroupMask;               // +0x188
    uint8_t m_OpaqueMotionHeader[0x48];     // +0x190..+0x1d8 // RULE-EXCEPTION: filler-member, opaque non-schema span in CModelState
    // bone index maps, 16-bit elements, -1 = none (server.dll:0x7877c0 fills the first two through 0xba44f0, 0x787460 the
    // other two; 0x7876e0 frees all four). guess: names
    CUtlVector<int16_t> m_vecPhysicsToModelBone; // +0x1d8 one element per bone of the physics aggregate
    CUtlVector<int16_t> m_vecModelToPhysicsBone; // +0x1f0 the inverse map
    int32_t m_nAnimGraphBoneMapCount;            // +0x208 guess: name, the bones of the skeleton given to 0x787460, both directions
    int16_t* m_pAnimGraphBoneMap;                // +0x210
    int32_t m_nAnimGraphNameMapCount;            // +0x218 guess: name, looked up by name (0xb9f260)
    int16_t* m_pAnimGraphNameMap;                // +0x220
    int16_t m_nModelBoneCount;                   // +0x228 guess: name (0xb9f600 on the model)
    int8_t m_nIdealMotionType;              // +0x22a
    int8_t m_nForceLOD;                     // +0x22b
    bool m_bIsJiggleBonesEnabled;           // +0x22c
    int8_t m_nClothUpdateFlags;             // +0x22d
    uint8_t m_OpaqueModelTail[0x02];        // +0x22e..+0x230 // RULE-EXCEPTION: filler-member, opaque non-schema span in CModelState
    bool m_bHasModelPart230;                // +0x230 guess: name (0xb9e110 on the model is positive)
    bool m_bHasModelPart231;                // +0x231 guess: name (0xb9f610 on the model is positive, only with the one before)
    bool m_bKeepMeshGroupMask;              // +0x232 guess: name; the mask from the server is not taken over (client.dll:0x7708fd)
    uint8_t m_OpaqueModelEnd[0x0d];         // +0x233..+0x240 // RULE-EXCEPTION: filler-member, opaque non-schema tail in CModelState

    void DestroyPhysicsAggregate(class CSkeletonInstance* pOwner); // server.dll:0x787bf0 guess: name
    void CreatePhysicsAggregate(class CSkeletonInstance* pOwner, class CCollisionProperty* pCollision, uint8_t nSolidType); // server.dll:0x7877c0 guess: name
    void SetPhysicsModel(CWeakHandle<struct InfoForResourceTypeCModel> hModel);                           // expanded in server.dll:0x7877c0 guess: name
    void BuildAnimGraphBoneMaps(const void* pSkeletonNames);       // server.dll:0x787460 guess: name
    void OnIdealMotionTypeChanged(bool bUpdateBodies);             // server.dll:0x787a10 guess: name
    bool UpdateBoneFlagsForHierarchy();                            // server.dll:0x789c90 guess: name
    void InitBindPoses();                                          // server.dll:0x78a850, client.dll:0x76f870 guess: name
    void FreePhysicsPoseArrays();                                  // server.dll:0x7876e0 guess: name
    void DestroySceneObject(class CSkeletonInstance* pOwner);      // client.dll:0x76f700 guess: name; goes on to the next two
    void DoSetupPhysics(class CSkeletonInstance* pOwner);          // server.dll:0x78a6d0 guess: name; makes the aggregate of the model
    void DestroyCloth(class CSkeletonInstance* pOwner);            // client.dll:0x770590 guess: name
    void RemoveFromPhysicsUpdate(class CSkeletonInstance* pOwner); // client.dll:0x76ad40 guess: name
    void GetMeshBounds(Vector& mins, Vector& maxs) const;          // server.dll:0x787f10, client.dll:0x76b020 guess: name

    // Change callbacks; the names are the strings registered with them. guess: parameter names
    void skeletonModelChanged(C_BaseEntity* pEntity, const void* pNewValue);             // src: client.dll:0x770710 (registered at 0x3114c8)
    void skeletonMeshGroupMaskChanged(C_BaseEntity* pEntity, const uint64_t* pNewValue); // src: client.dll:0x7708d0 (0x3114e2)
    void skeletonMotionTypeChanged();                                                    // src: client.dll:0x7709a0 (0x3114f8)
};
static_assert(offsetof(CModelState, m_hModel) == 0xa0, "CModelState::m_hModel offset");
static_assert(offsetof(CModelState, m_MeshGroupMask) == 0x188, "CModelState::m_MeshGroupMask offset");
static_assert(offsetof(CModelState, m_vecPhysicsToModelBone) == 0x1d8, "CModelState::m_vecPhysicsToModelBone offset");
static_assert(offsetof(CModelState, m_nIdealMotionType) == 0x22a, "CModelState::m_nIdealMotionType offset");
static_assert(sizeof(CModelState) == 0x240, "CModelState size");

// volatile: approved exception (AGENTS.md, owner 2026-12-27) — inferred from client.dll:0x716f80 / server.dll:0x757ea0 / client.dll:0x715390 / server.dll:0x757c60 / client.dll:0x768c70 / server.dll:0x786180
inline void RemoveBoneFlags(volatile uint32_t& nFlags, uint32_t nMask) {
    nFlags &= ~nMask;
}

template <class T> class CWeakHandle; // resource_strong_handle.h
template <typename T> struct BonePoseCache; // space_agnostic_bone_accessor.h
class CSkeletonInstance : public CGameSceneNode {
public:
    void CalcWorldSpaceBones(uint32_t boneMask); // src: str skeletoninstance.cpp, client.dll:0x76c600
    int ComputeBonesAtTime(float flTime, BonePoseCache<matrix3x4_t>& outBones); // src: client.dll:0x76ba40 guess: name
    void SetModel(CWeakHandle<struct InfoForResourceTypeCModel> hModel);                             // client.dll:0x76fbc0 guess: name
    bool GetAttachmentOrigin(uint8_t nAttachment, Vector* pOut);                                     // client.dll:0x770b70 guess: name
    bool GetAttachment(uint8_t nAttachment, struct matrix3x4_t& attachmentToWorld);                  // server.dll:0x78b7f0 guess: name
    uint8_t LookupAttachment(const char* pszName);                                                   // client.dll:0x770a90
    void DrawHitboxes(class IDebugOverlay* pDebugOverlay, float flDuration, CUtlStringToken nHitboxSetName, bool bNoDepthTest); // server.dll:0x78cc90 guess: name and the last parameter; the token 0 names the current hitbox set
    void OnParentSet();                                                                              // slot 17, server.dll:0x78bcc0 guess: name
    int GetHierarchyType(CUtlStringToken nAttachName);                                               // client.dll:0x771390 guess: name
    void OnPostGraphIKTag(class IPostGraphIKTag* pTag, const int32_t* pEvent);                     // client.dll:0x7757b0 guess: name
    void SetBoneTransformOverride(class IBoneTransformOverride* pOverride);                          // server.dll:0x78d920 guess: name
    void InvalidateRecursive(int nChangeFlags) override;                                             // slot 10, server.dll:0x78c1e0 (788 B)
    void AddPostGraphIKTagListeners();                                                               // server.dll:0x78a950 guess: name
    void OnPostGraphIKChainBlendTag(class IPostGraphIKChainBlendTag* pTag, const int32_t* pEvent); // client.dll:0x7758f0 guess: name

    uint64_t m_nSkeletonHierarchyFlags0;                // +0x160 (schema bitfields before m_modelState)
    uint64_t m_nSkeletonHierarchyFlags1;                // +0x168
    CModelState m_modelState;                           // +0x170 (schema CModelState 0x240 B)
    bool m_bIsRenderingEnabled;                         // +0x3b0
    bool m_bIsAnimationEnabled;                         // +0x3b1
    // the three schema bits (the schema gives no offset for them): bit 1 is set after a motion change (server.dll:0x786d7a),
    // bit 2 is held during client.dll:0x776f50, all five are cleared by the constructor (server.dll:0x785582)
    uint8_t m_bDisableSolidCollisionsForHierarchy : 1;  // +0x3b2 bit 0
    uint8_t m_bDirtyMotionType : 1;                     // bit 1
    uint8_t m_bIsGeneratingLatchedParentSpaceState : 1; // bit 2
    uint8_t m_bInPhysicsUpdateList : 1;                 // bit 3 guess: name; in the list at CPhysicsGameSystem +0xf0 (server.dll:0x3fcc40)
    uint8_t m_bUnnamedFlag3B2_4 : 1;                    // bit 4 // RULE-EXCEPTION: filler-member, cleared at server.dll:0x3f8dc9, role unresolved
    bool m_bEnableIK;                                   // +0x3b3
    uint32_t m_materialGroup;                           // +0x3b4
    uint64_t m_nHitboxSet;                              // +0x3b8 (CUtlStringToken)
    ISkeletonAnimationController* m_pAnimationController; // +0x3c0 (schema m_nHitboxSet span +0x3b8..+0x408)
    class IAttachmentOverride* m_pAttachmentOverride;   // +0x3c8 guess: name; asked before the model (client.dll:0x8192c4, 0x8e1ad2)
    class IBoneTransformOverride* m_pBoneTransformOverride; // +0x3d0 server.dll:0x78d920; guess: name (the type is RTTI, a base of CGenericFlexCycler)
    struct GameResourceManifest_t* m_hResourceManifest; // +0x3d8 HGameResourceManifest (game_resource_service.h); guess: name; written by client.dll:0x767af0, released by 0x769e50; server.dll:0x787310, 0x7854f0
    uint64_t m_nHitboxSetCache3E0;                      // +0x3e0
    class IPostGraphIKSolver* m_pIKSolver;              // +0x3e8 guess: name
    void* m_pIKContext;                                 // +0x3f0 guess: name
    class CDeferredAnimGraph* m_pDeferredAnimGraph;     // +0x3f8 guess: name; server.dll:0x6f52a0 hands it to 0x784e40 when "animgraph_deferred_update_enable" is on
    uint8_t m_nHitboxSetCache400[8];                    // +0x400
    float m_flIkMasterBlendValueCache;                  // +0x408
    uint32_t m_nAlign40C;                               // +0x40c
    uint8_t m_NetworkedIKContext[0x60];                 // +0x410
    // guess: names; server.dll:0x78a950 registers both
    CAnimTagListenerHelper<class IPostGraphIKTag> m_PostGraphIKTagListener;                     // +0x470
    CAnimTagListenerHelper<class IPostGraphIKChainBlendTag> m_PostGraphIKChainBlendTagListener; // +0x490
    uint8_t m_UnreferencedTail[16];                     // +0x4b0 // RULE-EXCEPTION: filler-member, no reader found and no schema field
};
static_assert(offsetof(CSkeletonInstance, m_modelState) == 0x170, "CSkeletonInstance::m_modelState offset");
static_assert(offsetof(CSkeletonInstance, m_pAnimationController) == 0x3c0, "CSkeletonInstance::m_pAnimationController offset");
static_assert(sizeof(CSkeletonInstance) == 0x4c0, "CSkeletonInstance size");

void ExpandBoundsForParentSkeleton(CGameSceneNode* node, Vector& mins, Vector& maxs); // server.dll:0x78c6c0, client.dll:0x771ca0 guess: name

// src: RTTI .?AUVPhysicsCollisionAttribute_t@@; schema VPhysicsCollisionAttribute_t (sizeof 0x28, both modules).
// Vtable client.dll:0xd727e8 / server.dll:0xe27d78, four slots: the binding getter and three empty stubs; the server
// copy assignment (server.dll:0x3dfcf0, out of line) reports each changed member through slot 1. The members are
// networked variables: zeroing constructors (four 8-byte stores in ops 2 / 4 of the schema class ops client.dll:0x2995d0,
// server.dll:0x3dc110) and write-on-change assignment.
struct CSchemaClassBinding;
struct VPhysicsCollisionAttribute_t {
    typedef VPhysicsCollisionAttribute_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    CNetworkVar(int64_t, m_nInteractsAs);          // +0x0008
    CNetworkVar(int64_t, m_nInteractsWith);        // +0x0010
    CNetworkVar(int64_t, m_nInteractsExclude);     // +0x0018
    CNetworkVar(int32_t, m_nEntityId);             // +0x0020
    CNetworkVar(int16_t, m_nHierarchyId);          // +0x0024
    CNetworkVar(int8_t, m_nCollisionGroup);        // +0x0026
    CNetworkVar(int8_t, m_nCollisionFunctionMask); // +0x0027
};
static_assert(sizeof(VPhysicsCollisionAttribute_t) == 0x28, "VPhysicsCollisionAttribute_t size");

// so6 2026-11-29: CCollisionProperty is polymorphic. Vtable client.dll:0xe82040 (slot 0 0x616950 = binding getter,
// slot 1 0x832720, slots 2..4 the shared empty stub 0x74100) / server.dll:0xf084a0 (slot 0 0x7216a0, slots 1..4 the
// stub 0x95180). The schema class ops (client.dll:0x299720, server.dll:0x3dc200) call the out-of-line constructor and
// copy assignment, reach the binding through slot 0, and their ops 3 / 5 re-store the class vtable: a user-written
// empty destructor.
struct CSchemaClassBinding;
class ISchemaSystemTypeScope;
struct CCollisionProperty {
    CCollisionProperty();                                         // src: client.dll:0x833600, server.dll:0x804f50
    CCollisionProperty& operator=(const CCollisionProperty& src); // src: client.dll:0x29c9a0, server.dll:0x3df9a0
    ~CCollisionProperty() {}
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual void Unk_1(); // slot 1 (+0x08) client.dll:0x832720; the shared empty stub on the server
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 2 (+0x10): empty here; the network variable of the entity forwards it. server.dll:0x80577d (m_nSolidType)
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub
    virtual void Unk_4(); // slot 4 (+0x20) shared empty stub

    void MarkSurroundingBoundsDirty(); // src: client.dll:0x834760 (public SDK name)
    void UpdatePartition();            // src: client.dll:0x834ae0 (public SDK name; CEconWearable::Spawn calls it after it clears EFL_USE_PARTITION_WHEN_NOT_SOLID)
    void AddSolidFlags(int nFlags);    // src: client.dll:0x7eb0b0 (public SDK name)

    // src: public SDK collisionproperty.h names; NormalizedToWorldSpace client.dll:0x833b90 expands the other ones.
    // The bounds are in the space of the entity unless the solid type is SOLID_NONE (0) or SOLID_BBOX (2).
    bool IsBoundsDefinedInEntitySpace() const { return m_nSolidType != 0 && m_nSolidType != 2; }
    const Vector& OBBMins() const { return m_vecMins; }
    const Vector& OBBMaxs() const { return m_vecMaxs; }
    class CGameSceneNode* GetSceneNode() const; // guess: name; the scene node of the owner
    const QAngle& GetCollisionAngles() const;
    const struct matrix3x4_t& CollisionToWorldTransform() const; // src: client.dll:0x08d7c0
    void NormalizedToCollisionSpace(const Vector& in, Vector* pResult) const;
    const Vector& CollisionToWorldSpace(const Vector& in, Vector* pResult) const;
    const Vector& NormalizedToWorldSpace(const Vector& in, Vector* pResult) const; // client.dll:0x833b90
    const Vector& WorldToCollisionSpace(const Vector& in, Vector* pResult) const; // server.dll:0x44f890 (public SDK name)
    float CalcDistanceFromPoint(const Vector& vecWorldPt) const;         // public SDK; expanded in server.dll:0x8401e0
    void WorldSpaceAABB(Vector* pWorldMins, Vector* pWorldMaxs) const;   // server.dll:0x721740 (public SDK name)
    void SetCollisionBounds(const Vector& mins, const Vector& maxs);     // server.dll:0x8057e0 (public SDK name)
    void MarkPartitionHandleDirty();                                     // server.dll:0x8066f0 (public SDK name)
    void WorldSpaceSurroundingBounds(Vector* pVecMins, Vector* pVecMaxs); // server.dll:0x806340 (public SDK name)
    void ComputeSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // server.dll:0x805f10 (public SDK name)
    void ComputeCollisionSurroundingBox(bool bUseVPhysics, Vector* pVecWorldMins, Vector* pVecWorldMaxs); // server.dll:0x805cd0 (public SDK name)
    void ComputeVPhysicsSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // public SDK; expanded in server.dll:0x805cd0
    void ComputeHitboxSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs);   // public SDK; expanded in server.dll:0x805f10
    void ComputeRotationExpandedBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // public SDK; expanded in server.dll:0x805f10
    void ComputeRotationExpandedSequenceBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // server.dll:0x805aa0 (public SDK name, later branch)
    void ComputeOBBBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // public SDK name, later branch; expanded in server.dll:0x805aa0
    void WorldSpaceTriggerBounds(Vector* pVecWorldMins, Vector* pVecWorldMaxs) const; // public SDK; expanded in server.dll:0x805cd0
    const Vector& GetCollisionOrigin() const; // public SDK
    int GetSolid() const { return m_nSolidType; }
    bool IsSolidFlagSet(int nFlag) const { return (m_usSolidFlags & nFlag) != 0; }
    Vector WorldSpaceCenter() const;   // src: client.dll:0x08d8f0

    void* m_pOuter;  // +0x08

    VPhysicsCollisionAttribute_t m_collisionAttribute; // +0x0010
    Vector m_vecMins; // +0x0038
    Vector m_vecMaxs; // +0x0044
    uint16_t m_Partition; // +0x0050 not in the schema; server.dll:0x805273 starts it with 0xffff; public Source SDK collisionproperty.h
    uint8_t m_usSolidFlags; // +0x0052
    int8_t m_nSolidType; // +0x0053
    uint8_t m_triggerBloat; // +0x0054
    uint8_t m_nSurroundType; // +0x0055 (an unsigned switch value in server.dll:0x805f20)
    uint8_t m_CollisionGroup; // +0x0056
    bool m_bHitboxEnabled; // +0x0057
    float m_flRadius; // +0x0058
    Vector m_vecSpecifiedSurroundingMins; // +0x005c
    Vector m_vecSpecifiedSurroundingMaxs; // +0x0068
    Vector m_vecSurroundingMaxs; // +0x0074
    Vector m_vecSurroundingMins; // +0x0080
    uint8_t m_vCapsuleCenter1[12]; // +0x008c
    uint8_t m_vCapsuleCenter2[12]; // +0x0098
    float m_flCapsuleRadius; // +0x00a4
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

struct CGlowProperty {
    void* m_pVTable; // +0x00

    uint8_t m_fGlowColor[12]; // +0x0008
    int32_t m_iGlowTeam; // +0x0014
    class C_BaseModelEntity* m_pOuter; // +0x0018 guess: name; the entity whose glow it is (client.dll:0x826107)
    class CSceneObject* m_pOverlayA; // +0x0020 guess: names; both are deleted when the glow ends (client.dll:0x8260e0)
    class CSceneObject* m_pOverlayB; // +0x0028
    int32_t m_iGlowType; // +0x0030
    int32_t m_nGlowRange; // +0x0034
    int32_t m_nGlowRangeMin; // +0x0038
    uint32_t m_glowColorOverride; // +0x003c
    bool m_bFlashing; // +0x0040
    uint8_t m_bGlowing[7]; // +0x0041

    void SetGlowType(int nGlowType);                             // src: client.dll:0x863150 guess: name; also enters the glow in the manager's list or takes it out
    void UpdateSceneObjects(class CSceneObject* pSceneObject);   // src: client.dll:0x8260e0 guess: name
    bool HasSceneObjects() const { return m_pOverlayB || m_pOverlayA; } // guess: name; client.dll:0x76f792
};
static_assert(sizeof(CGlowProperty) == 0x48, "CGlowProperty size");

struct CBaseAnimatingEasingFloat_t {
    void* m_pVTable; // +0x00

    uint8_t m_GraphParameterName[32]; // +0x0008
    uint64_t m_flGoal; // +0x0028
};
static_assert(sizeof(CBaseAnimatingEasingFloat_t) == 0x30, "CBaseAnimatingEasingFloat_t size");

struct CBaseAnimatingEasings_t {
    void* m_pVTable; // +0x00

    CBaseAnimatingEasingFloat_t m_IKMasterBlendAmountEasing; // +0x0008
};
static_assert(sizeof(CBaseAnimatingEasings_t) == 0x38, "CBaseAnimatingEasings_t size");

// so6 2026-11-29: fogparams_t is polymorphic and has user-declared special members. Vtable client.dll:0xd6d7f8 /
// server.dll:0xe244c8: three slots, all the shared empty stub (0x74100 / 0x95180) in the class itself (sky_camera_g13.h
// reads slot 0 as the networked-variable change notification of the embedding class). Constructor client.dll:0x286c70 /
// server.dll:0x3d5670 and copy assignment client.dll:0x298410 / server.dll:0x3d5300 are out of line: the
// schema class ops (client.dll:0x29afd0, server.dll:0x3dd880) call them.
struct fogparams_t {
    fogparams_t();                                  // src: client.dll:0x286c70, server.dll:0x3d5670
    fogparams_t& operator=(const fogparams_t& src); // src: client.dll:0x298410, server.dll:0x3d5300
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 0, server.dll:0x3ca2b0
    virtual void Unk_1(); // slot 1 (+0x08) shared empty stub
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub

    typedef fogparams_t ThisClass;
    uint8_t dirPrimary[12]; // +0x0008
    CNetworkVar(uint32_t, colorPrimary); // +0x0014
    CNetworkVar(uint32_t, colorSecondary); // +0x0018
    CNetworkVar(uint32_t, colorPrimaryLerpTo); // +0x001c
    CNetworkVar(uint32_t, colorSecondaryLerpTo); // +0x0020
    uint32_t start; // +0x0024
    uint32_t end; // +0x0028
    float farz; // +0x002c (schema float32)
    uint32_t maxdensity; // +0x0030
    uint32_t exponent; // +0x0034
    uint32_t HDRColorScale; // +0x0038
    CNetworkVar(float, skyboxFogFactor); // +0x003c
    CNetworkVar(float, skyboxFogFactorLerpTo); // +0x0040
    uint32_t startLerpTo; // +0x0044
    uint32_t endLerpTo; // +0x0048
    uint32_t maxdensityLerpTo; // +0x004c
    uint32_t lerptime; // +0x0050
    uint32_t duration; // +0x0054
    uint8_t enable; // +0x0058
    uint8_t blend; // +0x0059
    bool m_bNoReflectionFog; // +0x005a
    bool m_bFogPadding;      // +0x005b (schema fogparams_t::m_bPadding)
    uint32_t m_nFogReserved; // +0x005c
};
static_assert(sizeof(fogparams_t) == 0x60, "fogparams_t size");

class Color {
public:
    uint8_t r, g, b, a;
    // src: Source SDK color.h `Color() { *((int *)this) = 0; }`: one 32-bit store that the networked-colour setters do
    //      not see through (client.dll:0x807ad0, 0x277a90 compare bytes 1..3 right after it)
    Color() { *reinterpret_cast<int32_t*>(this) = 0; }
    // public Source SDK color.h; the fog-parameter constructors zero their colours with it: one 4-byte store per colour
    // in body order (it merges with the float that follows: client.dll:0x29b090, server.dll:0x3dd940)
    void SetRawColor(int color32) { *reinterpret_cast<int32_t*>(this) = color32; }
    Color(int rr, int gg, int bb, int aa) {
        r = static_cast<uint8_t>(rr);
        g = static_cast<uint8_t>(gg);
        b = static_cast<uint8_t>(bb);
        a = static_cast<uint8_t>(aa);
    }
};
static_assert(sizeof(Color) == 4, "Color size");

// src: RTTI .?AUC_fogplayerparams_t@@ (client) / .?AUfogplayerparams_t@@ (server); schema, sizeof 0x40; public Source SDK
// 2013 playernet_vars.h fogplayerparams_t (constructor body as published). Only the controller handle is networked in
// this build: the class ops copy every other member plainly in both modules and the server reports only offset 8
// (client.dll:0x29b090, server.dll:0x3dd940). The server class of the same shape is in playernet_vars.h.
class C_FogController;
struct C_fogplayerparams_t {
    typedef C_fogplayerparams_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    C_fogplayerparams_t() {
        m_hCtrl.Set(CHandle<C_FogController>());
        m_flTransitionTime = -1.0f;
        m_OldColor.SetRawColor(0);
        m_flOldStart = 0.0f;
        m_flOldEnd = 0.0f;
        m_flOldMaxDensity = 1.0f;
        m_flOldHDRColorScale = 1.0f;
        m_flOldFarZ = 0;
        m_NewColor.SetRawColor(0);
        m_flNewStart = 0.0f;
        m_flNewEnd = 0.0f;
        m_flNewMaxDensity = 1.0f;
        m_flNewHDRColorScale = 1.0f;
        m_flNewFarZ = 0;
    }

    CNetworkHandle(C_FogController, m_hCtrl); // +0x0008
    float m_flTransitionTime; // +0x000c
    Color m_OldColor; // +0x0010
    float m_flOldStart; // +0x0014
    float m_flOldEnd; // +0x0018
    float m_flOldMaxDensity; // +0x001c
    float m_flOldHDRColorScale; // +0x0020
    float m_flOldFarZ; // +0x0024
    Color m_NewColor; // +0x0028
    float m_flNewStart; // +0x002c
    float m_flNewEnd; // +0x0030
    float m_flNewMaxDensity; // +0x0034
    float m_flNewHDRColorScale; // +0x0038
    float m_flNewFarZ; // +0x003c
};
static_assert(sizeof(C_fogplayerparams_t) == 0x40, "C_fogplayerparams_t size");

// src: RTTI .?AUaudioparams_t@@; schema audioparams_t (sizeof 0x78, both modules); public Source SDK 2013 playernet_vars.h
// (localSound[NUM_AUDIO_LOCAL_SOUNDS = 8], soundscapeIndex, localBits, entIndex). Vtable client.dll:0xd74360 /
// server.dll:0xe2ba48 (binding getter + three empty stubs). The sound positions are copied plainly in both modules
// (client class ops 0x29b430, server copy assignment 0x3df4d0); the three scalars are networked variables.
struct audioparams_t {
    typedef audioparams_t ThisClass;
    virtual CSchemaClassBinding* Schema_DynamicBinding();                                                             // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1
    virtual void Unk_2(); // slot 2 (+0x10) shared empty stub
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub

    Vector localSound[8];                           // +0x0008
    CNetworkVar(int32_t, soundscapeIndex);          // +0x0068
    CNetworkVar(uint8_t, localBits);                // +0x006c
    CNetworkVar(int32_t, soundscapeEntityListIndex); // +0x0070
};
static_assert(sizeof(audioparams_t) == 0x78, "audioparams_t size");

// The client's view of a predicted QAngle (schema type 0x94, 24 bytes). // guess: class and member names
class CPredictedQAngle {
public:
    const QAngle& Get() const; // src: client.dll:0x7e1300 (the value itself, or the one of the current prediction frame)
    QAngle& GetForModify();    // src: client.dll:0x7e9940

    QAngle m_Value;  // +0x00
    void* m_pHistory; // +0x10
};
static_assert(sizeof(CPredictedQAngle) == 0x18, "CPredictedQAngle size");

// so7 2026-11-29: C_PlayerLocalData is polymorphic. Vtable client.dll:0xd9a738, five slots: binding getter 0x306160,
// prediction map getter 0x7d8690, three shared empty stubs. Constructor, copy assignment and destructor are out of line
// (the schema class ops client.dll:0x3063b0 only call them); the destructor is not virtual.
struct C_PlayerLocalData {
    // src: client.dll:0x306170. The argument is stored at +0x10 (the owner of the embedded network-variable chain;
    // the player constructor passes itself) and the schema class ops pass null: a defaulted pointer parameter.
    // guess: parameter name and pointee type.
    C_PlayerLocalData(CEntityInstance* pOwner = nullptr);
    C_PlayerLocalData& operator=(const C_PlayerLocalData& src); // src: client.dll:0x306590
    ~C_PlayerLocalData();                                       // src: client.dll:0x306a30
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0 (+0x00)
    virtual datamap_t* GetPredDescMap();                  // slot 1 (+0x08) client.dll:0x7d8690
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 2 guess: as slot 1 of the server class (shared empty stub here)
    virtual void Unk_3(); // slot 3 (+0x18) shared empty stub
    virtual void Unk_4(); // slot 4 (+0x20) shared empty stub

    uint8_t m_NetworkVar_PathIndex[16]; // +0x0008
    uint8_t m_chAreaBits[32]; // +0x0018
    uint8_t m_chAreaPortalBits[24]; // +0x0038
    int32_t m_nStepside; // +0x0050
    int32_t m_nOldButtons; // +0x0054
    float m_flFOVRate; // +0x0058
    uint32_t m_iHideHUD; // +0x005c
    uint32_t m_nDuckTimeMsecs; // +0x0060
    uint32_t m_nDuckJumpTimeMsecs; // +0x0064
    uint32_t m_nJumpTimeMsecs; // +0x0068
    float m_flFallVelocity; // +0x006c
    float m_flStepSize; // +0x0070 (schema float; StepMove client.dll:0x859610 reads it with movss)
    CPredictedQAngle m_vecPunchAngle; // +0x0078 (schema type 0x94)
    CPredictedQAngle m_vecPunchAngleVel; // +0x0090 (schema type 0x94)
    bool m_bDucked; // +0x00a8
    bool m_bDucking; // +0x00a9
    bool m_bInDuckJump; // +0x00aa
    bool m_bDrawViewmodel; // +0x00ab
    bool m_bWearingSuit; // +0x00ac
    bool m_bPoisoned; // +0x00ad
    bool m_bAllowAutoMovement; // +0x00ae
    bool m_bSlowMovement; // +0x00af
    bool m_bAutoAimTarget; // +0x00b0 (schema bool)
    alignas(8) uint8_t m_skybox3d[136]; // +0x00b8 (sky3dparams_t, starts with a vtable pointer)
    audioparams_t m_audio; // +0x0140
    uint8_t m_PostProcessingVolumes[28]; // +0x01b8
    bool m_bInLanding; // +0x01d4
    float m_flLandingTime; // +0x01d8
    Vector m_vecClientBaseVelocity; // +0x01dc
};
static_assert(sizeof(C_PlayerLocalData) == 0x1e8, "C_PlayerLocalData size");

// src: RTTI .?AVC_PlayerState@@ (vtable client.dll 0xe164e8, 3 slots: binding getter 0x5bbc10, destructor 0x5bbc20,
//      prediction map getter 0x7d8680); schema C_PlayerState (0x18: deadflag +8, hltv +9, v_angle +0xc); public SDK
//      playerstate.h CPlayerState (`virtual ~CPlayerState() {}`, DECLARE_PREDICTABLE on the client).
//      Schema class ops client.dll:0x5bbc50 copy the three members one by one (QAngle float by float).
struct datamap_t;
class C_PlayerState {
public:
    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual ~C_PlayerState() {}                           // slot 1
    virtual datamap_t* GetPredDescMap();                  // slot 2 (client.dll:0x7d8680)

    bool deadflag;  // +0x0008
    bool hltv;      // +0x0009
    QAngle v_angle; // +0x000c
};
static_assert(offsetof(C_PlayerState, v_angle) == 0x0c, "C_PlayerState::v_angle");
static_assert(sizeof(C_PlayerState) == 0x18, "C_PlayerState size");

// src: public Source SDK game/shared/usercmd.h CUserCmd (names); offsets from C_BasePlayer::PhysicsSimulate client.dll:0x7df9b4
struct CommandContextCmd_t {
    uint8_t m_OpaqueHead[0x1c]; // +0x00..+0x1c // RULE-EXCEPTION: filler-member, opaque CUserCmd head (vtable, command number, tick, view angles)
    float forwardmove;          // +0x1c
    float sidemove;             // +0x20
    float upmove;               // +0x24
    uint64_t buttons;           // +0x28
    uint8_t impulse;            // +0x30
    uint8_t m_OpaqueTail[0x317]; // +0x31..+0x348 // RULE-EXCEPTION: filler-member, opaque CUserCmd tail
};
static_assert(sizeof(CommandContextCmd_t) == 0x348, "CommandContextCmd_t size");

struct C_CommandContext {

    bool needsprocessing; // +0x0000 written as a byte (client.dll:0x7df9a4)
    CommandContextCmd_t cmd; // +0x0008
    uint64_t command_number; // +0x0350
};
static_assert(sizeof(C_CommandContext) == 0x358, "C_CommandContext size");

struct cached_attribute_float_t; // Source SDK attribute_manager.h (element of m_CachedResults); layout not needed yet
class C_BaseEntity;
class C_BasePlayer;

// src: schema (client.dll.json CAttributeManager, sizeof 0x68); Source SDK 2013 game/shared/econ/attribute_manager.h
class CAttributeManager {
public:
    virtual ~CAttributeManager(); // vtable at +0x00 (schema: first field at +0x08)
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void InitializeAttributes(C_BaseEntity* pEntity); // slot 6 (+0x30): CAttributeContainer client.dll:0x8dcfc0 (Source SDK name)
    virtual float ApplyAttributeFloat(float flValue, C_BaseEntity* pInitiator, CUtlSymbolLarge iszAttribHook, CUtlVector<C_BaseEntity*>* pItemList); // slot 7 client.dll:0x8dccd0 (Source SDK name)
    virtual void OnPreDataChanged(int updateType); // slot 8 client.dll:0x8dc280 (Source SDK name, there with DataUpdateType_t, as the next one)
    virtual void OnDataChanged(int updateType);    // slot 9 client.dll:0x8dc290
    virtual void OnAttributeValuesChanged();       // slot 10 client.dll:0x8dbdb0 (Source SDK name; calls ClearCache)

    void ClearCache();                  // client.dll:0x8dc820
    C_BaseEntity* GetOuter();           // Source SDK inline `return m_hOuter.Get()`; body lives with its users (inline handle lookup)

    CUtlVector<CHandle<C_BaseEntity>> m_Providers; // +0x0008 (schema CUtlVector<CHandle<C_BaseEntity>>)
    CUtlVector<CHandle<C_BaseEntity>> m_Receivers; // +0x0020
    int32_t m_iReapplyProvisionParity; // +0x0038
    CHandle<C_BaseEntity> m_hOuter; // +0x003c
    bool m_bPreventLoopback; // +0x0040
    uint32_t m_ProviderType; // +0x0044 (attributeprovidertypes_t)
    CUtlVector<cached_attribute_float_t*> m_CachedResults; // +0x0048
    int32_t m_iOldReapplyProvisionParity; // +0x0060 (not in the schema; compared with m_iReapplyProvisionParity in OnDataChanged 0x8dc290)
};
static_assert(offsetof(CAttributeManager, m_Receivers) == 0x20, "CAttributeManager::m_Receivers");
static_assert(offsetof(CAttributeManager, m_hOuter) == 0x3c, "CAttributeManager::m_hOuter");
static_assert(offsetof(CAttributeManager, m_CachedResults) == 0x48, "CAttributeManager::m_CachedResults");
static_assert(offsetof(CAttributeManager, m_iOldReapplyProvisionParity) == 0x60, "CAttributeManager::m_iOldReapplyProvisionParity");
static_assert(sizeof(CAttributeManager) == 0x68, "CAttributeManager size");

class IEconItemDescription;

struct C_EconItemView {
    C_EconItemView(); // src: client.dll:0x931040 (public TF2 econ_item_view.h)
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); // +0xe8, called before dropping the cached description
    // src: client.dll:0x9312d0 (public TF2 econ_item_view.h: definition index, quality, level, account; 9999 selects the
    // definition's quality and level). The body does not read the sixth argument, and its caller does not pass it any
    // more after link-time optimisation: name and type of nUnread are a guess. The last one goes to m_nOverrideStyle.
    void Init(int iDefIndex, int iQuality, int iLevel, uint32_t iAccountID, int nUnread, int8_t nStyle);
    // src: client.dll:0x932740 (public TF2 name). The shipped copy is specialised to the one static view at 0x1191050.
    void EnsureDescriptionIsBuilt() const;
    void RefreshItemAttributes(); // src: guess - client.dll:0x9330a0 clears the attached particle cache and queries attributes

    int32_t m_iItemDefinitionIndex; // +0x0008
    int32_t m_iEntityQuality; // +0x000c
    int64_t m_iEntityLevel; // +0x0010
    int64_t m_iItemID; // +0x0018
    int32_t m_iAccountID; // +0x0020
    uint8_t m_iInventoryPosition[12]; // +0x0024
    bool m_bInitialized; // +0x0030
    int8_t m_nOverrideStyle; // +0x0031
    bool m_bIsStoreItem; // +0x0032
    bool m_bIsTradeItem; // +0x0033
    bool m_bHasComputedAttachedParticles; // +0x0034
    uint8_t m_bHasAttachedParticles[3]; // +0x0035
    int32_t m_iEntityQuantity; // +0x0038
    uint32_t m_unClientFlags; // +0x003c
    uint32_t m_unOverrideOrigin; // +0x0040
    IEconItemDescription* m_pDescription; // src: guess - deleted via slot 0 at item +0x48 in client.dll:0x8dbef0
    void* m_pszGrayedOutReason; // +0x0050
    uint8_t m_AttributeList[80]; // +0x0058 CAttributeList (schema, 0x58 bytes) up to its last member
    CAttributeManager* m_pAttributeManager; // +0x00a8 CAttributeList::m_pManager (schema); set by client.dll:0x8dd097
    uint8_t m_AfterAttributeList[40]; // +0x00b0 // RULE-EXCEPTION: filler-member, no schema field
};
static_assert(offsetof(C_EconItemView, m_pDescription) == 0x48, "C_EconItemView::m_pDescription");
static_assert(sizeof(C_EconItemView) == 0xd8, "C_EconItemView size");

struct CAttributeContainer : public CAttributeManager {
    void InitializeAttributes(C_BaseEntity* pEntity) override; // slot 6 client.dll:0x8dcfc0
    void OnAttributeValuesChanged() override;                  // slot 10 client.dll:0x8dbef0
    void SetItem(const C_EconItemView* pItem); // src: client.dll:0x8dbe10 (public SDK attribute_manager.h name)

    C_EconItemView m_Item; // +0x0068
};
static_assert(sizeof(CAttributeContainer) == 0x140, "CAttributeContainer size");

// Multiple-inheritance secondary interfaces verified from client.dll RTTI vtables:
//   ??_7C_BaseEntity@@6BIPredictionCopyable@@@ (+0x38)
//   ??_7C_BaseEntity@@6BIParticlePropertyOuter@@@ (+0x40)
//   ??_7C_BaseCombatWeapon@@6BIAttachmentOverride@@@ (+0x898)
//   ??_7C_BasePlayer@@6BIBoneTransformOverride@@@ (+0xba8)
//   ??_7C_PlayerResource@@6BIGameResources@@@ (+0x4d8)
//   ??_7C_EconEntity@@6BIHasAttributes@@@ (+0xa58)
class IPredictionCopyable {
public:
    virtual void OnPredictionCopy();
    // Moved here from predictioncopy.h, where the interface had the project name IPredictionCopyBuffer. client.dll:0x2ea23d..0x2ea26c, 0x2e8efb..0x2e8f02
    virtual int32_t GetStorageType();                                            // slot 1 (+0x08) guess: name; 1 is packed data
    virtual void PredictionCopyableSlot2();                                     // slot 2 (+0x10)
    virtual void* GetBasePtr();                                                  // slot 3 (+0x18)
    virtual void* Alloc(int32_t nBytes, int32_t nAlign, int32_t nFlags);         // slot 4 (+0x20)
    virtual int32_t GetWriteOffset();                                            // slot 5 (+0x28)
    virtual void* GetFieldPtr(const struct CFieldPath* pPath, int32_t nPackedOffset); // slot 6 (+0x30)
    virtual void SetTick(int nTick);                                             // slot 7 (+0x38) guess: name; client.dll:0x7cc2d5
    virtual int GetTick();                                                       // slot 8 (+0x40) guess: name; client.dll:0x7cc36d (str "orig: %d")
    virtual void SetComment(const char* pszComment);                             // slot 9 (+0x48) guess: name; client.dll:0x7cc317
    virtual const char* GetComment();                                            // slot 10 (+0x50) guess: name; client.dll:0x7cc39c
};
static_assert(sizeof(IPredictionCopyable) == 0x08, "IPredictionCopyable size");

class IParticlePropertyOuter {
public:
    virtual void OnParticlePropertyEvent();
};
static_assert(sizeof(IParticlePropertyOuter) == 0x08, "IParticlePropertyOuter size");

class IAttachmentOverride {
public:
    // Both slots return 0 when they have answered. guess: names; client.dll:0x7ad540 and 0x7ad610 are the ones of the weapon
    virtual int LookupAttachmentOverride(CUtlStringToken nName, uint8_t* pnAttachment); // slot 0
    virtual int GetAttachmentOverride(bool bFlag, void* pArg, bool* pOutFlag); // slot 1 (client.dll:0x7ad610)
};
static_assert(sizeof(IAttachmentOverride) == 0x08, "IAttachmentOverride size");

class IBoneTransformOverride {
public:
    // src: server.dll:0x78e896 caller (slot 0), server.dll:0x83ec80 (CGenericFlexCycler override). guess: name/param names
    virtual int OnBoneTransformOverride(CSkeletonInstance* pSkeleton, int nBoneIndex, const matrix3x4_t& matBoneToWorld,
                                        void* pTransform, bool* pbFlag, const matrix3x4_t* pParentToWorld, matrix3x4_t& matOut);
};
static_assert(sizeof(IBoneTransformOverride) == 0x08, "IBoneTransformOverride size");


class IGameResources {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual const Color& GetPlayerColor(int iIndex); // slot 3 (+0x18)
    virtual bool IsConnected(int iIndex);            // slot 4 (+0x20)
    virtual void v5();
    virtual bool IsFakePlayer(int iIndex);           // slot 6 (+0x30)
    virtual bool IsLocalPlayer(int iIndex);          // slot 7 (+0x38)
    virtual const char* GetPlayerName(int nIndex);   // slot 8 (+0x40)
    virtual int GetPlayerScore(int iIndex);          // slot 9 (+0x48)
    virtual int GetPing(int iIndex);                 // slot 10 (+0x50)
    virtual int GetDeaths(int iIndex);               // slot 11 (+0x58)
    virtual void v12(); virtual void v13();
    virtual int GetHealth(int iIndex);               // slot 14 (+0x70)
};
static_assert(sizeof(IGameResources) == 0x08, "IGameResources size");

class IAttributeManager {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8();
    virtual void OnDataChanged(int nUpdateType); // slot 9 (+0x48)
};

#ifndef SOURCE2_IHASATTRIBUTES_DEFINED // the same interface is declared by server_econ_entity.h
#define SOURCE2_IHASATTRIBUTES_DEFINED
class IHasAttributes {
public:
    virtual void v0(); // slot 0: the destructor
    virtual IAttributeManager* GetAttributeManager();   // slot 1 (+0x08): called at client.dll:0x8dce34, server.dll:0x994434
    virtual IAttributeManager* GetAttributeContainer(); // slot 2 (+0x10)
    virtual class CBaseEntity* GetAttributeOwner();     // slot 3 (+0x18): called at client.dll:0x8dcf2c, server.dll:0x99452c
    virtual void v4();                                  // slot 4: GetAttributeList
    virtual void ReapplyProvision(); // slot 5 (+0x28): called by CAttributeManager::OnDataChanged client.dll:0x8dc290 on dynamic_cast<IHasAttributes*>(GetOuter()) (Source SDK ihasattributes.h name)
};
static_assert(sizeof(IHasAttributes) == 0x08, "IHasAttributes size");
#endif

class ISchemaSystemTypeScope;

// public SDK name and values (kind of a client entity data update)
enum DataUpdateType_t { DATA_UPDATE_CREATED = 0, DATA_UPDATE_DATATABLE_CHANGED };

// src: schema EventPreDataUpdate_t (client, 8 bytes, m_nEntityIndex +0); the second dword is what
//      CLoopModeGame::OnPreDataUpdate (client.dll:0x73c776) passes to C_BaseEntity::PreDataUpdate.
struct EventPreDataUpdate_t {
    int m_nEntityIndex;            // +0x00
    DataUpdateType_t m_updateType; // +0x04 guess: name
};

// guess: names; an animation event as C_EconEntity::HandleAnimEvent (client.dll:0x8e1260) copies it (three 16-byte moves).
struct ClientAnimEvent_t {
    int32_t m_nEvent;       // +0x00 compared with 42, rewritten to 40 for the attachment
    int32_t m_nReserved04;  // +0x04
    uint64_t m_nData[5];    // +0x08..+0x30 guess: extent only
};
static_assert(sizeof(ClientAnimEvent_t) == 0x30, "ClientAnimEvent_t size");

enum RenderMode_t : uint8_t; // public SDK const.h
class C_BaseAnimating;
class C_BaseAnimatingOverlay;
class CVariantDefaultAllocator;
template <typename CValueAllocator> class CVariantBase; // source2/variant.h
// src: public Source SDK VarMapping_t / VarMapEntry_t + client.dll:0x5f4e10, 0x717130
struct VarMapEntry_t {
    void* m_pWatcher; // +0x00
    void* m_pData;    // +0x08
};
static_assert(sizeof(VarMapEntry_t) == 0x10, "VarMapEntry_t size");

struct VarMapBucket_t {
    CUtlVector<VarMapEntry_t> m_Entries;      // +0x00
    CUtlVector<VarMapEntry_t> m_ExtraEntries; // +0x18
    bool m_bNeedsToInterpolate;               // +0x30
    bool m_bActive;                           // +0x31
    bool m_bEnabled;                          // +0x32
    uint8_t m_nAlign33;                       // +0x33
    uint32_t m_nAlign34;                      // +0x34
    uint64_t m_nExtra38;                      // +0x38
};
static_assert(sizeof(VarMapBucket_t) == 0x40, "VarMapBucket_t size");

struct VarMapping_t {
    void RemoveVar(void* pWatcher) {
        VarMapBucket_t* pBucket = m_Buckets;
        for (uint32_t iBucket = 0; iBucket < 3; ++iBucket) {
            CUtlVector<VarMapEntry_t>& vec = pBucket[iBucket].m_Entries;
            for (int i = 0; i < vec.Count(); ++i) {
                if (vec[i].m_pWatcher == pWatcher) {
                    vec.Remove(i);
                    return;
                }
            }
        }
    }

    void* m_pOwner;              // +0x00
    VarMapBucket_t m_Buckets[3]; // +0x08
    void* m_pExtra;              // +0xc8
};
static_assert(offsetof(VarMapping_t, m_Buckets) == 0x08, "VarMapping_t::m_Buckets");

template <typename T> class CWrappedInterpolatedVarStorage; // client_wrapped_interpolated_var.h
struct CNetworkViewOffsetVector;                            // client_wrapped_interpolated_var.h
class C_BaseEntity : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_BaseEntity(); // client.dll:0x7c41e0 (called by every derived constructor and by the schema class ops, e.g. 0x7ff850)
    ~C_BaseEntity(); // client.dll:0x7c4ba0 (called by the derived destructors, e.g. 0x28cd7e, 0x736c0d)

    // SDK: CBaseEntity::FirstMoveChild / NextMovePeer, over the scene node links of this engine
    C_BaseEntity* FirstMoveChild() const {
        const CGameSceneNode* pChildNode = static_cast<const CGameSceneNode*>(m_pGameSceneNode->m_pChild);
        return pChildNode ? static_cast<C_BaseEntity*>(pChildNode->m_pOwner) : nullptr;
    }
    C_BaseEntity* NextMovePeer() const {
        const CGameSceneNode* pPeerNode = m_pGameSceneNode->m_pNextSibling;
        return pPeerNode ? static_cast<C_BaseEntity*>(pPeerNode->m_pOwner) : nullptr;
    }

    // guess: name and second parameter (0x881fe8 and the recursion pass it, the body does not read it)
    void AddEFlagsRecursive(int nEFlagMask, bool bUnk); // src: client.dll:0x87e890

    // slots 0 (Schema_DynamicBinding) and 1 (destructor) come from IHandleEntity (entity_common.h)
    virtual CBaseHandle GetEntityHandle(); // slot 2 (+0x10)
    virtual void v003(); virtual void v004(); virtual void v005(); virtual void v006(); virtual void SpawnFromKeyValues(CEntityKeyValues* pKV); virtual void v008(); virtual void v009(); virtual void UpdateOnRemove(); /* slot 10 (+0x50) client.dll:0x7c56c0; public SDK name */
    virtual void OnDormantStateChanged(int nOldState, int nNewState); // slot 11 (+0x58), CEntityInstance body client.dll:0xa68700 (engine_tier1_extra_p24.h)
    virtual void PreDataUpdate(DataUpdateType_t updateType); // slot 12 (+0x60) public SDK name; src: client.dll:0x7c6c90, called by CLoopModeGame::OnPreDataUpdate client.dll:0x73c781
    virtual void v013(); virtual void v014(); virtual void v015(); virtual void v016();
    virtual void OnRestore(); // slot 17 (+0x88) public SDK name; overrides client.dll:0x5ff8e0, 0x7db910, 0x7c1a00 have the SDK bodies
    virtual uint8_t QueryChangeFlags(); // slot 18 (+0x90)
    virtual void v019(); virtual void v020();
    virtual void v021(); virtual void v022(); virtual void v023(); virtual void v024();
    virtual datamap_t* GetDataDescMap(); // slot 25 (+0xc8)
    virtual datamap_t* GetPredDescMap(); // slot 26 (+0xd0): public SDK name; the prediction copy commands pass its result on as the data map (client.dll:0x3264f7, 0x326658)
    virtual CCollisionProperty* GetCollisionProp(); // slot 27 (+0xd8)
    virtual IPredictionCopyable* GetPredictionCopyable(); // slot 28 (+0xe0) guess: name; client.dll:0x326a5b
    virtual void v029();
    virtual class ClientClass* GetClientClass(); // slot 30 (+0xf0): public SDK name; "cl_showents" prints its first member as the class (client.dll:0x8203ab)
    virtual void v031();
    virtual void Spawn(CEntityKeyValues* pKV); // slot 32 (+0x100)
    virtual void v033(); virtual void v034();
    virtual void OnFirstReceived(); // slot 35 (+0x118)
    virtual void v036();
    virtual class C_BaseModelEntity* GetBaseModelEntity(); // slot 37 (+0x128) guess: name; null here, this in C_BaseModelEntity; client.dll:0x76f76a
    virtual void v038();
    virtual C_BaseAnimating* GetBaseAnimating(); // slot 39 (+0x138) public SDK name; returns this in C_BaseAnimating (vtable client.dll:0xe20598), null here; client.dll:0x5f6d10
    virtual void v040();
    virtual C_BaseAnimatingOverlay* GetBaseAnimatingOverlay(); // src: guess - slot 41, client.dll:0x62c0f0
    virtual void v042(); virtual void v043(); virtual void v044();
    virtual bool CreateVPhysics(); // slot 45 (+0x168) public SDK name; overrides client.dll:0x7f7ca0, 0x7f7150
    virtual void v046(); virtual void v047();
    virtual void v048(); virtual void v049(); virtual void v050(); virtual void v051(); virtual void v052(); virtual void v053(); virtual void v054();
    virtual void* DrawEconModel(void* pA, int32_t nB, void* pC, void* pD); // slot 55 (+0x1b8)
    virtual void v056(); virtual void v057();
    virtual void v058();
    virtual Vector WorldSpaceCenterV(); // slot 59 (+0x1d8)
    virtual void ComputeWorldSpaceSurroundingBox(Vector* pVecWorldMins, Vector* pVecWorldMaxs); // slot 60 (+0x1e0) public SDK name; client.dll:0x834555
    virtual void v061(); virtual void OnNewEntityCreated(); /* slot 62 (+0x1f0) guess: name; called on DATA_UPDATE_CREATED in client.dll:0x7ca338 */
    virtual uint16_t GetSoundToken(); // slot 63 (+0x1f8)
    virtual bool GetSoundSpatialization(struct SpatializationInfo_t& info); // slot 64 (+0x200) client.dll:0x7c6a10, public SDK name
    virtual uint8_t LookupAttachment(const char* pszName); // slot 65 (+0x208)
    virtual bool GetAttachment(uint8_t nAttachment, void* pArg); // slot 66 (+0x210)
    bool GetAttachment(uint8_t nAttachment, Vector& origin, QAngle& angles); // non-virtual, client.dll:0x7c6b50 (218 B): matrix form + MatrixAngles, abs origin/angles on failure (Source SDK overload)
    virtual void v067(); virtual void v068();
    virtual void ChangeTeam(uint8_t nTeam); // slot 69 (+0x228) guess: name (Source SDK); client.dll:0x935dda passes the owner's m_iTeamNum
    virtual void v070(); virtual void v071(); virtual void v072(); virtual void v073(); virtual void v074(); virtual bool ShouldRegisterForPostDataList(); /* slot 75 (+0x258) guess: name; tested on DATA_UPDATE_CREATED in client.dll:0x7ca344 */ virtual void v076();
    virtual void v077(); virtual void v078(); virtual void v079();
    virtual bool ShouldCountNonNetworkedEntity(); // slot 80 (+0x280), src: guess - OnAddEntity tests AL before incrementing the non-networked count (client.dll:0x704e7f)
    virtual void OnShadowEffectChanged(); // slot 81 (+0x288)
    virtual bool ShouldDraw(); // slot 82 (+0x290) public SDK name; overrides client.dll:0x5ffae0, 0x7dd070, 0x7eb8c0
    virtual void v083(); virtual void v084(); virtual void v085();
    virtual void OnDataChanged(DataUpdateType_t updateType); // slot 86 (+0x2b0) public SDK name; C_BaseEntity client.dll:0x7ca2b0, C_BasePlayer override client.dll:0x7dba00
    virtual void OnDataChangedNotify(int nUpdateType); // slot 87 (+0x2b8)
    virtual void v088(); virtual class IClientVehicle* GetClientVehicle(); /* slot 89 (+0x2c8): called at client.dll:0x7b48ca; public SDK c_baseentity.h */ virtual void v090(); virtual void v091();
    virtual void v092(); virtual void v093();
    virtual bool BasePostRestore(); // slot 94 (+0x2f0)
    virtual void v095(); virtual void v096(); virtual void v097(); virtual uint32_t ShadowCastType(); /* slot 98 (+0x310) public SDK name; override client.dll:0x7c1e80 */ virtual bool ShouldReceiveProjectedTextures(int nFlags); /* slot 99 (+0x318) client.dll:0x7c6140, public SDK name */
    // slot 100 (+0x320): client.dll:0x7ca640. Public Source SDK name, chosen by the arguments (0x25b650, 0x8c1540); the last parameter is not in the SDK
    virtual void AddDecal(const Vector& rayStart, const Vector& rayEnd, const Vector& decalCenter, int hitbox, int decalIndex, bool doTrace, class CGameTrace& tr, int maxLODToDecal, void* pUnknown);
    virtual int OnTakeDamage(const CTakeDamageInfo& info); // slot 101 (+0x328) guess: name (public SDK CFlexCycler / CCycler::OnTakeDamage goes to the next sequence, as client.dll:0x84a980 does)
    virtual void v102(); virtual void v103();
    virtual bool ShouldAnimate(); // slot 104 (+0x340)
    virtual void v105(); virtual void v106(); virtual void v107(); virtual void v108();
    virtual C_BasePlayer* GetOwnerPlayer(); // slot 109 (+0x368), inferred from C_BaseViewModel
    virtual bool GetPredictionElementName(const struct PredictionFieldDesc_t* pField, CUtlString* pName); // slot 110 (+0x370) guess: name; bound at client.dll:0x7cb41a
    virtual void InitPredictable(C_BasePlayer* pOwner); // slot 111 (+0x378) public Source SDK c_baseentity.h; called at client.dll:0x7ca323
    virtual void SetPredictable(bool bPredictable); // slot 112 (+0x380): client.dll:0x7cb230, called through the table at 0x87fc32
    virtual void DecalTrace(class CGameTrace* pTrace, const char* decalName); // slot 113 (+0x388): client.dll:0x25b650; public Source SDK c_baseentity.h
    virtual void v114();
    virtual bool IsPredictionEligible(); /* slot 115 (+0x398) guess: name; tested at client.dll:0x7ca2c7, 0x7cc8b9 */ virtual bool v116(int slot); virtual void v117(); virtual void v118(); virtual void v119(); virtual void v120(); virtual void v121(); virtual void v122(); virtual void v123(); virtual void v124();
    virtual void v125();
    virtual void ClientThink(); // slot 126 (+0x3f0)
    virtual void PhysicsSimulate(); // slot 127 (+0x3f8)
    virtual void v128(); virtual uint64_t PhysicsSolidMaskForEntity(); /* slot 129 (+0x408) public SDK name; result ends as the trace mask, client.dll:0x8705d1 */ virtual void v130(); virtual void v131(); virtual void v132(); virtual int OnSceneObjectCreated(class CSceneObject* pSceneObj); /* slot 133 (+0x428) client.dll:0x7cbb90, C_BaseModelEntity 0x5ff590; guess: name */ virtual void v134();
    virtual void v135();
    virtual void OnWeaponEvent136(void* pA, void* pB, int nC); // slot 136 (+0x440)
    virtual void v137(); virtual void v138(); virtual void v139(); virtual void v140(); virtual void v141(); virtual void v142(); virtual void v143(); virtual void v144();
    virtual void v145(); virtual void v146();
    virtual bool IsAlive(); // slot 147 (+0x498)
    virtual bool IsPlayer(); // slot 148 (+0x4a0)
    virtual bool IsHMDAvatar(); // slot 149 (+0x4a8) guess: name; only C_PropHMDAvatar returns true
    virtual bool IsWorld(); // slot 150 (+0x4b0) guess: name; true ends ShouldInterpolate with false (client.dll:0x7c7fee)
    virtual void v151(); virtual void v152(); virtual void v153();
    virtual void* IsVisiblePointTarget(); // slot 154 (+0x4d0)
    virtual void v155(); virtual class C_BaseCombatWeapon* MyCombatWeaponPointer(); /* slot 156 (+0x4e0) public SDK name */ virtual void v157(); virtual void v158();
    virtual void v159(); virtual void v160(); virtual void v161(); virtual void v162(); virtual void v163();
    virtual void SetHealth(int nHealth); // slot 164 (+0x520)
    virtual int GetHealth();             // slot 165 (+0x528)
    virtual void v166(); virtual void v167(); virtual void v168();
    virtual Vector GetRenderOrigin(); // slot 169 (+0x548)
    virtual const QAngle& EyeAngles(); // slot 170 (+0x550) client.dll:0x7b1430 for the player
    virtual const QAngle& LocalEyeAngles(); // slot 171 (+0x558) client.dll:0x7b15e0 for the player (m_pl.v_angle); public SDK name
    virtual void v172();
    virtual float GetFrictionMultiplier(); // slot 173 (+0x568): CGameMovement::Friction client.dll:0x8599c0 multiplies sv_friction * m_surfaceFriction by its result // guess: name
    virtual const Vector& GetViewOffset(); // slot 174 (+0x570)
    virtual void v175();
    virtual Vector GetVelocity(int nMode); // slot 176 (+0x580)
    virtual void v177(); virtual void v178(); virtual void v179(); virtual void v180();
    virtual void SetEffects(uint32_t nEffects); // slot 181 (+0x5a8)
    virtual bool ShouldInterpolate(); // slot 182 (+0x5b0), client.dll:0x7c7f90 (public Source SDK name)
    virtual void v183(); virtual void v184(); virtual void v185(); virtual void v186(); virtual void v187(); virtual void v188(); virtual void v189(); virtual void v190(); virtual void v191();
    virtual void v192(); virtual void v193(); virtual void v194(); virtual void GetRenderBounds(Vector& mins, Vector& maxs); /* slot 195 (+0x618) client.dll:0x7c6220, public SDK name */
    virtual void GetRenderBoundsWorldspace(Vector& mins, Vector& maxs); // slot 196 (+0x620): public SDK name; "cl_dumpentity" prints the pair as "Worldspace Render Bounds" (client.dll:0x2b291c)
    virtual void v197(); virtual void v198(); virtual void v199(); virtual void v200(); virtual void v201();
    virtual void v202(); virtual void v203(); virtual void v204();
    // The class ends at slot 204 (vtable client.dll RTTI .?AVC_BaseEntity@@: 205 entries); derived classes declare their own.

    void BaseUpdateOnRemove();              // src: client.dll:0x5e6330
    void BaseOnDataChanged();               // src: client.dll:0x5f1e90
    void BaseEntitySpawned();               // src: client.dll:0x7c4690
    void BasePostAnimUpdate();              // src: client.dll:0x7c6d60
    void AddToEntityList(int listId, int nValue); // client.dll:0x7cdb40; public SDK c_baseentity.cpp, second parameter: guess
    // Effect-flag helpers, expanded at their call sites (C_DynamicProp::InputTurnOn / InputTurnOff client.dll:0x6e22d0 /
    // 0x6e2300; the same statements stand out of line as C_BaseViewModel::AddEffects / RemoveEffects 0x7b72f0 /
    // 0x7b7350). Flag values: public SDK const.h EF_DIMLIGHT 0x004, EF_NODRAW 0x020. guess: non-virtual on the base.
    void AddEffects(uint32_t nEffects) {
        SetEffects(m_fEffects | nEffects);
        if (m_fEffects & 0x04u) {
            AddToEntityList(0, 0);
        }
        if (nEffects & 0x20u) {
            OnShadowEffectChanged();
        }
    }
    void RemoveEffects(uint32_t nEffects) {
        SetEffects(m_fEffects & ~nEffects);
        if (nEffects & 0x20u) {
            OnShadowEffectChanged();
        }
    }
    void QueryEntityIndex(int32_t* pOut) const; // src: client.dll:0xa67e20
    EntIndex_t GetEntityIndex() const;          // src: client.dll:0xa67e20
    bool IsEntityInterpolating();               // src: client.dll:0xa68690
    void ResetInterpolation(int nMode);         // src: client.dll:0x7cc9c0
    // Prediction. public Source SDK c_baseentity.h; the tick is new here
    void SaveData(const char* context, int slot, int type, int destination_tick); // src: client.dll:0x7cbfd0
    void RestoreData(const char* context, int slot, int type);                    // src: client.dll:0x7cc560
    bool PostNetworkDataReceived(int commands_acknowledged, int nTick);           // src: client.dll:0x7cb2b0
    void RestorePredictedScriptFloats();                                          // src: client.dll:0x7cb500 guess: name
    void CalcAbsoluteVelocity();                // src: client.dll:0x7cace0 (server twin 0x7dcf30); public Source SDK c_baseentity.cpp

    Vector GetRenderOriginCopy();
    Vector GetSmoothedVelocity();
    const QAngle& GetAbsAngles();
    bool OnPostRestoreData();
    bool RegisterDamageable(void* pTargetList);
    bool HasVelocity();
    int GetRenderGroup();
    const Vector& OBBMaxs();
    const Vector& OBBMins();
    void SUB_Remove();
    Vector GetAbsOriginCopy();
    // src: script binding names in the class description builder client.dll:0x2fdfc0 (#func strings)
    const Vector& GetAbsOrigin();                                                                     // client.dll:0x25efb0
    int GetTeamNumber();                                                                              // client.dll:0x202430
    void Script_SetContextThink(const char* pszContextName, struct HSCRIPT__* hThinkFunc, float flInterval); // client.dll:0x25c360 (HSCRIPT)
    bool CheckDataChangeFlags();
    Vector WorldSpaceCenter();
    Vector EyePosition();
    // src: public SDK c_baseentity.h inline accessors, expanded in the game-movement code (CGameMovement::StartGravity
    //      client.dll:0x858a10, AddGravity 0x85d180, FinishGravity 0x859b80, InWater 0x85da70).
    float GetGravity() const { return m_flGravity; }
    const Vector& GetBaseVelocity() const { return m_vecBaseVelocity; }
    // The client's networked-variable assignment stores only when the value changes (StartGravity calls the
    // out-of-line Vector::operator!= client.dll:0x090880 and then stores the three floats).
    void SetBaseVelocity(const Vector& v)
    {
        if (m_vecBaseVelocity != v)
            m_vecBaseVelocity = v;
    }
    int GetWaterLevel() const { return m_nWaterLevel; }
    // src: public SDK c_baseentity.h flag accessors, over the store-on-change assignment (C_BasePlayer::PreThink
    //      client.dll:0x7df16e, C_BasePlayer spawn 0x7da5c2)
    bool IsEffectActive(uint32_t nEffects) const { return (m_fEffects & nEffects) != 0; } // expanded in client.dll:0x7c6140
    int GetFlags() const { return m_fFlags; }
    void SetFlags(uint32_t nFlags) {
        if (m_fFlags != nFlags)
            m_fFlags = nFlags;
    }
    void AddFlag(uint32_t nFlags) { SetFlags(m_fFlags | nFlags); }
    void RemoveFlag(uint32_t nFlags) { SetFlags(m_fFlags & ~nFlags); }
    void ClearFlags() { SetFlags(0); }
    const Vector& GetAbsVelocity() {
        CalcAbsoluteVelocity();
        return m_vecAbsVelocity;
    }
    bool CheckNoInterpolationTick();
    void OnPostDataChanged(int nUpdateType);
    void SetMoveType(uint8_t nMoveType); // src: client.dll:0x7c68d0 (public SDK name)
    void PhysicsCheckSweep(const Vector& vecAbsStart, const Vector& vecAbsEnd, uint64_t nMask, class CGameTrace* pTrace); // src: client.dll:0x79f0c0 guess: name (public SDK Physics_TraceEntity use in PhysicsPushEntity)
    void PhysicsPushEntity(const Vector& push, class CGameTrace* pTrace); // client.dll:0x870560 (public SDK name)
    void PhysicsImpact(CEntityInstance* pOther, CGameTrace& trace);       // src: client.dll:0x870ce0 (public SDK name)
    void CheckHasGamePhysicsSimulation(); // src: client.dll:0x25c230 (public SDK name)
    // Change callback of m_fEffects ("OnEffectsChanged", registered at client.dll:0x2fde9a).
    void OnEffectsChanged(void* pContext, const uint32_t& nNewEffects); // client.dll:0x7c3100
    // Inputs "SetKinematic" and "SetScale" (registered at client.dll:0x302c3b, 0x302c90). guess: the Input prefix
    void InputSetKinematic(CEntityInstance* pActivator, CEntityInstance* pCaller, CEntityInstance* pOther, const CVariantBase<CVariantDefaultAllocator>& value); // client.dll:0x25b520
    void InputSetScale(CEntityInstance* pActivator, CEntityInstance* pCaller, CEntityInstance* pOther, const CVariantBase<CVariantDefaultAllocator>& value); // client.dll:0x25b630
    void EstimateAbsVelocity(Vector* pOut);
    void PhysicsSimulateProfiled();
    C_BaseEntity* GetPlayerOrOwnerPlayer();
    const void* RenderableToWorldTransform();
    bool GetRenderTransform(void* pUnused, void* pOut);
    // guess: names. The tick an interpolated variable is latched with; src: client.dll:0x7cd0a0
    enum LatchTickType_t { LATCH_TICK_ANIMATION = 0, LATCH_TICK_SIMULATION = 1, LATCH_TICK_SERVER = 2 };
    int GetLatchTick(int nUseLatchType, int nLatchType);
    void SetAbsVelocity(const Vector& vecAbsVelocity); // public SDK name. src: client.dll:0x261b40
    void FollowEntity(C_BaseEntity* pBaseEntity);      // public SDK name. src: client.dll:0x261700
    void CollisionRulesChanged();                      // public SDK name; the solid flag setters call it. src: client.dll:0x261ef0
    uint16_t GetThinkHandle(struct CUtlStringToken nContextToken) const;           // guess: name. src: client.dll:0x7ca460
    void SetThinkHandle(struct CUtlStringToken nContextToken, uint16_t hThink);    // guess: name. src: client.dll:0x7ca550

    void RemoveFromVarMap(void* pWatcher) {
        m_VarMap.RemoveVar(pWatcher);
    }

    struct CBodyComponentPtr {
        void* m_pVtable;
        CGameSceneNode* m_pSceneNode;
        CUtlVector<CGameSceneNode*> m_vecSceneNodes; // +0x10 guess: name; every node of the body (client.dll:0x25b520, 0x7c68d0 walk it)
    };
    CBodyComponentPtr* m_CBodyComponent; // +0x0048
    union {
        uint8_t m_NetworkTransmitComponent[536]; // +0x0050 (schema span 0x50..0x268; legacy byte view)
        struct {
            uint8_t m_NetworkTransmitComponentHead[0x140]; // +0x0050 (CNetworkTransmitComponent span 0x140) // RULE-EXCEPTION: filler-member, CNetworkTransmitComponent defined in server_entities.h
            VarMapping_t m_VarMap;                         // +0x0190
        };
    };
    CUtlString m_sPredictionCopyComment; // +0x0268 (the constructor client.dll:0x7c4302 clears one pointer; the destructor purges it, 0x7c4f46)
    void (*m_pfnTouch)(C_BaseEntity* pThis, C_BaseEntity* pOther); // +0x0270 public SDK name; cleared at client.dll:0x632630 and 0x7a925b; order of the server's m_pfnTouch
    void (*m_pfnThink)(C_BaseEntity* pThis); // +0x0278 public SDK name; ThinkSet client.dll:0x25ba60 stores it, compared at 0x605a65
    int64_t m_nLastThinkTick; // +0x0280
    CGameSceneNode* m_pGameSceneNode; // +0x0288
    CRenderComponent* m_pRenderComponent; // +0x0290
    void* m_pCollision; // +0x0298
    int32_t m_iMaxHealth; // +0x02a0
    int32_t m_iHealth; // +0x02a4
    uint8_t m_lifeState; // +0x02a8
    uint8_t m_takedamage; // +0x02a9
    uint16_t m_ubInterpolationFrame; // +0x02aa
    CBaseHandle m_hSceneObjectController; // +0x02ac
    int32_t m_nNoInterpolationTick; // +0x02b0
    float m_flProxyRandomValue; // +0x02b4
    int32_t m_iEFlags; // +0x02b8
    int8_t m_nWaterType; // +0x02bc
    bool m_bInterpolateEvenWithNoModel; // +0x02bd
    bool m_bPredictionEligible; // +0x02be
    uint8_t m_bPredictionEligibleAlign; // +0x02bf (schema span 2 B)
    int32_t m_nSimulationTick; // +0x02c0
    int32_t m_iCurrentThinkContext; // +0x02c4
    CUtlVectorRaw m_aThinkFunctions; // +0x02c8
    float m_flAnimTime; // +0x02e0
    float m_flSimulationTime; // +0x02e4
    int8_t m_nSceneObjectOverrideFlags; // +0x02e8
    bool m_bHasSuccessfullyInterpolated; // +0x02e9
    bool m_bHasAddedVarsToInterpolation; // +0x02ea
    bool m_bRenderEvenWhenNotSuccessfullyInterpolated; // +0x02eb
    uint8_t m_nInterpolationLatchDirtyFlags[8]; // +0x02ec (schema int64_t)
    uint8_t m_ListEntry[20]; // +0x02f4
    float m_flCreateTime; // +0x0308
    float m_flSpeed; // +0x030c
    uint16_t m_EntClientFlags; // +0x0310
    bool m_bClientSideRagdoll; // +0x0312
    int8_t m_iTeamNum; // +0x0313
    uint32_t m_spawnflags; // +0x0314
    int32_t m_nNextThinkTick; // +0x0318
    uint32_t m_fFlags; // +0x031c
    Vector m_vecAbsVelocity; // +0x0320
    float m_flAbsVelocityW;  // +0x032c (schema span 16 B)
    uint8_t m_vecVelocity[104]; // +0x0330
    Vector m_vecBaseVelocity; // +0x0398
    CBaseHandle m_hEffectEntity; // +0x03a4
    CBaseHandle m_hOwnerEntity; // +0x03a8
    uint8_t m_MoveCollide; // +0x03ac
    uint8_t m_MoveType; // +0x03ad
    uint8_t m_Gender; // +0x03ae
    uint8_t m_nWaterLevel; // +0x03af (schema builtin type 3 = uint8, the type of m_lifeState / m_Flags; CGameMovement::InWater client.dll:0x85da70 compares it unsigned: seta)
    uint32_t m_fEffects; // +0x03b0
    CBaseHandle m_hGroundEntity; // +0x03b4
    float m_flFriction; // +0x03b8
    float m_flElasticity; // +0x03bc
    bool m_bSimulatedEveryTick; // +0x03c0
    bool m_bAnimatedEveryTick; // +0x03c1
    int8_t m_nMinCPULevel; // +0x03c2
    int8_t m_nMaxCPULevel; // +0x03c3
    int8_t m_nMinGPULevel; // +0x03c4
    uint8_t m_nMaxGPULevel[3]; // +0x03c5
    float m_flNavIgnoreUntilTime; // +0x03c8
    int32_t m_iTextureFrameIndex; // +0x03cc
    uint32_t m_ShadowBits; // +0x03d0
    float m_flFirstReceivedTime; // +0x03d4
    float m_flLastMessageTime; // +0x03d8
    uint16_t m_hThink; // +0x03dc schema HTHINK: the think of the entity itself; 0xffff is none
    CUtlHashtable<CUtlStringToken, uint16_t>* m_pContextThinks; // +0x03e0 guess: name; think handles by context token (client.dll:0x7ca460)
    uint8_t m_fBBoxVisFlags; // +0x03e8
    bool m_bIsValidIKAttachment; // +0x03e9
    bool m_bPredictable; // +0x03ea
    bool m_bRenderWithViewModels; // +0x03eb
    int32_t m_nSplitUserPlayerPredictionSlot; // +0x03ec
    uint64_t m_hOldMoveParent; // +0x03f0
    uint8_t m_Particles[40]; // +0x03f8
    CUtlVector<float> m_vecPredictedScriptFloats; // +0x0420
    CUtlVector<int32_t> m_vecPredictedScriptFloatIDs; // +0x0438 the record each value belongs to (client.dll:0x7cb56b)
    struct PredictedScriptVar_t { // guess: names; stride 0x20 (client.dll:0x7cc0bc)
        CUtlString m_strName;     // +0x00
        HSCRIPT m_hScope;         // +0x08
        void* m_pUnk10;           // +0x10
        int32_t m_nRecordID;      // +0x18
    };
    CUtlVector<PredictedScriptVar_t> m_vecPredictedScriptVars; // +0x0450 guess: name
    uint16_t m_nNextScriptVarRecordID; // +0x0468
    class CPredictionEntityData* m_pIntermediateData; // +0x0470 public Source SDK c_baseentity.h; guess: class name (0xd0 bytes, made at client.dll:0x7caf87, deleted at 0x87fbfe)
    int32_t m_nAnimGraphNetVarCreationCommandNumber; // +0x0478
    Vector m_vecAngVelocity; // +0x047c
    float m_flGroundChangeTime; // +0x0488
    float m_flGravity; // +0x048c
    uint64_t m_DataChangeEventRef; // +0x0490
    CUtlVectorRaw m_dependencies; // +0x0498
    int32_t m_nCreationTick; // +0x04b0
    CThreadFastMutex m_CalcAbsoluteVelocityMutex; // +0x04b8 locked by CalcAbsoluteVelocity (client.dll:0x7cad02); public Source SDK c_baseentity.h
    bool m_bIsDACNPC; // +0x04c8
    bool m_bIsNPC; // +0x04c9
    bool m_bAnimTimeChanged; // +0x04ca
    bool m_bSimulationTimeChanged; // +0x04cb
    bool m_bIsBlurred; // +0x04cc
    uint8_t m_nAlign4CD[3]; // +0x04cd
    class CEntityRenderAttributes* m_pRenderAttributes; // +0x04d0 guess: names; made on demand, 0xc8 bytes (client.dll:0x7cbc40)
};
static_assert(offsetof(C_BaseEntity, m_pRenderAttributes) == 0x4d0, "C_BaseEntity::m_pRenderAttributes offset");
static_assert(offsetof(C_BaseEntity, m_CBodyComponent) == 0x48, "C_BaseEntity::m_CBodyComponent offset");
static_assert(offsetof(C_BaseEntity, m_pGameSceneNode) == 0x288, "C_BaseEntity::m_pGameSceneNode offset");
static_assert(offsetof(C_BaseEntity, m_pRenderComponent) == 0x290, "C_BaseEntity::m_pRenderComponent offset");
static_assert(offsetof(C_BaseEntity, m_iEFlags) == 0x2b8, "C_BaseEntity::m_iEFlags offset");
static_assert(offsetof(C_BaseEntity, m_hOwnerEntity) == 0x3a8, "C_BaseEntity::m_hOwnerEntity offset");
static_assert(offsetof(C_BaseEntity, m_fEffects) == 0x3b0, "C_BaseEntity::m_fEffects offset");
static_assert(sizeof(C_BaseEntity) == 0x4d8, "C_BaseEntity size");

extern void UTIL_Remove(C_BaseEntity* pEntity); // src: client.dll:0x706210

class IClientAlphaProperty {
public:
    virtual void v0(); virtual void v1();
    virtual void SetRenderFX(uint8_t nRenderFX, uint8_t nRenderMode, float flStartTime, float flDuration); // slot 2 (+0x10)
    virtual void SetDistanceFade(float flFadeScale, float flMinDist, float flMaxDist);                      // slot 3 (+0x18)
    virtual void SetEntityIndex(uint32_t nIndex);                                                           // slot 4 (+0x20)
};

class C_BaseModelEntity : public C_BaseEntity {
public:
    static datamap_t m_DataMap; // src: client.dll:0x107d240 (the map the recorded data description of C_BaseModelEntity fills; named by its entity class info)
    // src: #func string "ScriptGetRenderAlpha" bound by the class description builder client.dll:0x2fb400
    int ScriptGetRenderAlpha(); // client.dll:0x303190

    // Slots 205..211 (vtable client.dll:0xe1f1c8, 212 entries).
    virtual void OnModelIndexChanged(const CWeakHandle<struct InfoForResourceTypeCModel>& hOldModel, const CWeakHandle<struct InfoForResourceTypeCModel>& hNewModel); // slot 205 (+0x668) guess: name; called with null handles in C_Sprite::OnDataChanged (client.dll:0x89dbc0)
    virtual void v206();
    virtual float GetFadeScaleVal(); // slot 207 (+0x678)
    virtual void v208(); virtual void OnModelChanged(); /* slot 209 (+0x688) guess: name; SetModel ends with it, client.dll:0x60021f */ virtual void v210();
    virtual void SetViewOffset(const Vector& v); // slot 211 (+0x698)

    C_BaseModelEntity();           // client.dll:0x5fe360 (schema class ops 0x7f8690, 0x2fd960)
    ~C_BaseModelEntity();          // src: client.dll:0x5fea50
    void BaseModelOnPostData();    // src: client.dll:0x5ff350

    void OnRestore() override; // slot 17, client.dll:0x5ff8e0 (public SDK name)
    void SetModel(const char* pszModelName); // src: client.dll:0x6000c0 (public SDK name)
    void SetCollisionBoundsFromModel(CWeakHandle<struct InfoForResourceTypeCModel> hModel); // src: client.dll:0x5ffeb0 guess: name
    void SetSkin(int nSkin); // src: client.dll:0x6009f0 (called with GetSkin() of the item, 0x935f5d; public SDK name)
    void SetBodygroup(int nGroup, int nValue); // src: client.dll:0x6008d0 (str "CBaseModelEntity::SetBodygroup(%d,%d) failed")
    void EnableMeshGroup_LegacyDoNotUse(const char* pszMeshGroup, bool bEnable); // src: client.dll:0x6007a0 (string with this name)
    // Change callbacks (class "CBaseModelEntity", registered from client.dll:0x2fb22c).
    static void OnRenderModeChanged(void* pContext, C_BaseModelEntity* pEntity, const RenderMode_t& nNewMode); // client.dll:0x303210
    void OnRenderAttributesChanged(); // client.dll:0x602020
    void OnViewOffsetChanged();       // client.dll:0x6022c0
    void SetMeshGroupMask(uint64_t nMask);     // src: client.dll:0x600660 guess: name
    CCollisionProperty* CollisionProp() { return &m_Collision; }
    bool ShouldDraw() override; // slot 82 (+0x290) client.dll:0x5ffae0 (SDK C_BaseEntity::ShouldDraw)
    void OnModelEntitySpawned();
    void UpdateModelFadeScale();

    CRenderComponent* m_CRenderComponent; // +0x04d8
    int32_t m_nLastAddDecal; // +0x04e0
    int32_t m_nDecalsAdded; // +0x04e4
    int8_t m_nRenderMode; // +0x04e8
    int8_t m_nRenderFX; // +0x04e9
    bool m_bAllowFadeInView; // +0x04ea
    uint8_t m_clrRender[5]; // +0x04eb
    uint8_t m_RenderAttributeIDs[16]; // +0x04f0
    uint8_t m_RenderAttributeValues[64]; // +0x0500
    CUtlStringToken m_LightGroup; // +0x0540 CUtlStringToken: the data description has field type 38 (client.dll:0x600f90), and the change callback client.dll:0x3031a0 loads and passes it as a token object. Against it: the schema type hint says uint32_t. Open.
    uint32_t m_bRenderToCubemaps; // +0x0544
    CCollisionProperty m_Collision; // +0x0548
    CGlowProperty m_Glow; // +0x05f0
    float m_flGlowBackfaceMult; // +0x0638
    float m_fadeMinDist; // +0x063c
    float m_fadeMaxDist; // +0x0640
    float m_flFadeScale; // +0x0644
    float m_flShadowStrength; // +0x0648
    int32_t m_nAddDecal; // +0x064c
    uint8_t m_vDecalPosition[12]; // +0x0650
    uint8_t m_vDecalForwardAxis[12]; // +0x065c
    float m_flDecalHealBloodRate; // +0x0668
    float m_flDecalHealHeightRate; // +0x066c
    uint8_t m_vecViewOffset[96]; // +0x0670
    CWrappedInterpolatedVarStorage<CNetworkViewOffsetVector>* m_pViewOffsetInterpolation; // +0x06d0 guess: name
    IClientAlphaProperty* m_pClientAlphaProperty; // +0x06d8
    uint32_t m_ClientOverrideTint; // +0x06e0
    bool m_bUseClientOverrideTint; // +0x06e4
    bool m_bGlowRegistered; // +0x06e5
    uint16_t m_nAlign6E6; // +0x06e6
};
static_assert(offsetof(C_BaseModelEntity, m_CRenderComponent) == 0x4d8, "C_BaseModelEntity::m_CRenderComponent offset");
static_assert(sizeof(C_BaseModelEntity) == 0x6e8, "C_BaseModelEntity size");

class C_BaseCombatWeapon;

class C_BaseAnimating : public C_BaseModelEntity {
public:
    void StopTaggedAnimEffects(int nTag); // src: guess - client.dll:0x5ea1f0
    void StudioFrameAdvance(int nMode); // src: str - client.dll:0x5e6fe0 BaseAnimating::StudioFrameAdvance
    class CStudioHdr* GetModelPtr() const; // client.dll:0x5e6a50; public Source SDK C_BaseAnimating::GetModelPtr
    void RemoveAllGestures(); // src: guess - client.dll:0x5faa40 fades every active overlay
    ~C_BaseAnimating(); // src: client.dll:0x081f60 (out of line; destroys m_CHitboxComponent through client.dll:0x24ccd0)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_BaseAnimating(); // client.dll:0x5e5320 (schema class ops 0x86520, 0x2ffb10)

    void Precache(struct CEntityPrecacheContext* pContext); // vtable slot 5: client.dll:0x5e6200
    void OnDormantStateChanged(int nOldState, int nNewState) override; // slot 11, client.dll:0x5e6940
    void PreDataUpdate(DataUpdateType_t updateType) override; // slot 12, client.dll:0x5e65d0
    uint16_t GetSoundToken() override; // slot 63, client.dll:0x5ef830
    void GetRenderBounds(Vector& mins, Vector& maxs) override; // slot 195, client.dll:0x5efdf0
    bool ShouldAnimate() override; // slot 104, client.dll:0x5e83f0
    void SetPredictable(bool bPredictable) override; // slot 112 (+0x380), client.dll:0x5e6ba0
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x5e5800
    void InputSetBodyGroup(CEntityInstance* pActivator, CEntityInstance* pCaller, CEntityInstance* pOther, const CVariantBase<CVariantDefaultAllocator>& value); // client.dll:0x5e7da0 (str "C_BaseAnimating::InputSetBodyGroup")
    const char* ApplyAnimationKeyValues(CEntityKeyValues* pKV); // src: guess - client.dll:0x600240 applies a string key and returns its value

    // Slots 212..259 (vtable client.dll:0xe20598, 260 entries).
    virtual void v212();
    virtual void v213(); virtual void UpdateClientSideAnimation(); virtual void v215(); virtual void v216();
    virtual void ResetPoseParameters(); // slot 217 (+0x6c8), client.dll:0x5e8280 guess: name (mirror of CBaseAnimating::ResetPoseParameters)
    virtual void v218(); virtual void v219();
    virtual void SetModelScale(float flScale); /* slot 220 (+0x6e0), client.dll:0x84dbee, TEST_MODEL_SCALE */ virtual void v221();
    virtual void v222(); virtual void v223();
    // src: guess - client.dll:0x22d1b9, slot 224 (+0x700), refresh after changing sequence
    virtual void RefreshAnimation(bool bForce);
    virtual HSequence SelectWeightedSequence(int nActivity, void* pModifiers, int nSeed); // slot 225 (+0x708): client.dll:0x5e81f0, public SDK name
    virtual void v226();
    virtual float GetSequenceBaseSpeed(); // slot 227 (+0x718)
    virtual void v228(); virtual void v229(); virtual void v230(); virtual void v231();
    virtual void v232(); virtual void v233(); virtual void v234(); virtual void v235();
    virtual void HandleAnimEvent(const ClientAnimEvent_t& event); // slot 236 (+0x760) guess: name; C_EconEntity client.dll:0x8e1260
    virtual void v237(); virtual void v238(); virtual void v239(); virtual void v240(); virtual void v241();
    virtual void v242(); virtual bool IsRagdoll(); /* slot 243 (+0x798) client.dll:0x5e9d90, public SDK name; GetRenderBounds asks it as there */ virtual void v244(); virtual void v245(); virtual void v246(); virtual void v247();
    virtual const char* GetParticleEffectName(); // slot 248 (+0x7c0) guess: name; twin of server slot 253, called at client.dll:0x5e6210
    virtual void v249(); virtual void v250();
    virtual void DoMuzzleFlash(); // slot 251 (+0x7d8)
    virtual void ProcessMuzzleFlashEvent(); // slot 252 (+0x7e0)
    virtual bool IsVisibleForMuzzleA(); // slot 253 (+0x7e8)
    virtual void v254();
    virtual bool IsVisibleForMuzzleB(); // slot 255 (+0x7f8)
    virtual void v256();
    virtual bool ShouldInterpolateAnimVars(); // slot 257 (+0x808) guess: name; checked by C_BaseAnimating::SetPredictable (client.dll:0x5e6ba0)
    virtual void v258(); virtual void v259();

    bool IsSequenceFinished(); // src: client.dll:0x7a97a0
    void* GetModel();          // src: client.dll:0x5e6a50
    void BaseAnimatingOnDataChanged(int nUpdateType); // src: client.dll:0x5e6700
    void BaseAnimatingPostModel();                    // src: client.dll:0x5ef4f0

    float GetSequenceSpeedPlus50();
    void ClearSequenceFinished();
    float GetSequenceGroundSpeed();
    float GetSequenceGroundSpeed(HSequence hSequence); // client.dll:0x5e9400 (219 B); public Source SDK c_baseanimating.h
    bool GetAttachmentMatrix(uint8_t nAttachment, void* pOut);
    float GetFadeScale();
    void ResetAnimationController();
    bool ShouldUpdateAnimGraph();
    void OnPostAnimUpdate();
    void OnEntitySpawned();
    void GetRagdollInitBoneArrays(BonePoseCache<matrix3x4_t>& deltaBones0, BonePoseCache<matrix3x4_t>& deltaBones1,
                                  BonePoseCache<matrix3x4_t>& currentBones, float boneDt); // src: SDK c_baseanimating.h, client.dll:0x5f0380

    CHitboxComponent m_CHitboxComponent; // +0x06e8
    Vector m_vecForce; // +0x0700
    int32_t m_nForceBone; // +0x070c
    uint8_t m_HandPoses[25]; // +0x0710
    bool m_bShouldAnimateDuringGameplayPause; // +0x0729
    bool m_bAnimGraphUpdateEnabled; // +0x072a
    uint8_t m_nMuzzleFlashParity; // +0x072b
    uint32_t m_nMuzzleFlashParityAlign; // +0x072c (schema span 5 B)
    void* m_pClientsideRagdoll; // +0x0730
    bool m_bInitModelEffects; // +0x0738
    bool m_builtRagdoll; // +0x0739
    bool m_bIsStaticProp; // +0x073a
    uint8_t m_nOldMuzzleFlashParity; // +0x073b
    uint32_t m_nOldMuzzleFlashParityAlign; // +0x073c (schema span 5 B)
    uint8_t m_Ropes[48]; // +0x0740
    struct TaggedAnimEffect_t* m_pTaggedAnimEffects; // +0x0770, client.dll:0x5e9087
    uint8_t m_ejectBrassEffect[32]; // +0x0778
    int32_t m_iEjectBrassAttachment; // +0x0798
    uint8_t m_bSuppressAnimEventSounds[196]; // +0x079c
    CBaseAnimatingEasings_t m_Easings; // +0x0860
};
static_assert(offsetof(C_BaseAnimating, m_nMuzzleFlashParity) == 0x72b, "C_BaseAnimating::m_nMuzzleFlashParity offset");
static_assert(offsetof(C_BaseAnimating, m_nOldMuzzleFlashParity) == 0x73b, "C_BaseAnimating::m_nOldMuzzleFlashParity offset");
static_assert(offsetof(C_BaseAnimating, m_pTaggedAnimEffects) == 0x770, "tagged animation effects");
static_assert(sizeof(C_BaseAnimating) == 0x898, "C_BaseAnimating size");

class C_BaseAnimatingOverlay : public C_BaseAnimating {
public:
    virtual void OnAnimationLayerRemoved(int32_t nOrder); // src: guess - slot 260 (+0x820), client.dll:0x62c102
    void GetRenderBounds(Vector& mins, Vector& maxs) override; // slot 195, client.dll:0x5fad00
};
static_assert(sizeof(C_BaseAnimatingOverlay) == 0x898, "C_BaseAnimatingOverlay size");

class C_CombatWeaponClone : public C_BaseAnimating {
public:
    void Precache(struct CEntityPrecacheContext* pContext); // vtable slot 5: client.dll:0x7efe60
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x7eff30
    bool ShouldDraw() override; // slot 82, client.dll:0x7f0070
    void UpdateWorldModelClone(); // src: client.dll:0x7f0290

    CBaseHandle m_hWeaponParent; // +0x0898
    int32_t m_nLastUpdatedWorldModelClone; // +0x089c
};
static_assert(offsetof(C_CombatWeaponClone, m_nLastUpdatedWorldModelClone) == 0x89c, "C_CombatWeaponClone::m_nLastUpdatedWorldModelClone offset");
static_assert(sizeof(C_CombatWeaponClone) == 0x8a0, "C_CombatWeaponClone size");

extern void DestroyWorldModelClone(C_CombatWeaponClone* pClone); // src: client.dll:0x706210

struct WearableModelArg_t {
    uint64_t m_nValue;
    WearableModelArg_t(const WearableModelArg_t& other) : m_nValue(other.m_nValue) {}
};
static_assert(sizeof(WearableModelArg_t) == 8, "WearableModelArg_t size");

class C_BaseViewModel : public C_BaseAnimating {
public:
    virtual void v260(); virtual void SendViewModelMatchingSequence(int nSequence); /* slot 261 (+0x828) public SDK name, same slot as the server class */ virtual void SetWeaponModel(const char* pszModelname, C_BaseCombatWeapon* pWeapon); /* slot 262 (+0x830) public SDK name, same slot as the server class */ virtual void CalcViewModelLag(Vector& origin, QAngle& angles, QAngle& original_angles); /* slot 263 (+0x838) client.dll:0x7b8190 (617 B), public SDK name */ virtual void CalcViewModelView(C_BasePlayer* pOwner, const Vector& eyePosition, const QAngle& eyeAngles); /* slot 264 (+0x840) client.dll:0x7b7f50, public SDK name */ virtual void v265();
    virtual C_BaseEntity* GetOwnerEntity(); // slot 266 (+0x850)
    virtual void AddEffects(uint32_t nEffects); /* slot 267 (+0x858) client.dll:0x7b72f0 */ virtual void RemoveEffects(uint32_t nEffects); /* slot 268 (+0x860) client.dll:0x7b7350 */ virtual void v269(); virtual void v270(); virtual void v271();

    void InterpolateViewModel(float flTime); // src: client.dll:0x7ece60
    void BaseViewModelUpdate();              // src: client.dll:0x5ef890
    void BaseViewModelSetModel(WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x5e6cf0

    virtual bool OnPostRestoreData();
    virtual void Interpolate();

    void UpdateViewModelAttachment();
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x7b6fc0
    C_BasePlayer* GetOwnerPlayer() override;
    bool ShouldDraw() override; // slot 82 (+0x290) client.dll:0x7eb8c0 (Source SDK name)
    void AdjustViewModelOrigin(Vector* pOrigin);
    void SetViewModelModel(WearableModelArg_t arg1, WearableModelArg_t arg2);
    void AdjustViewModelMatrix(void* pUnused, float (*pMat)[4]);

    uint64_t m_nViewModelBaseAlign; // +0x0898 (8-byte alignment to schema +0x8a0)

    Vector m_vecLastFacing; // +0x08a0
    int32_t m_nViewModelIndex; // +0x08ac
    int32_t m_nAnimationParity; // +0x08b0
    CBaseHandle m_hLayerSequence; // +0x08b4
    int32_t m_nLayer; // +0x08b8
    float m_flAnimationStartTime; // +0x08bc
    CBaseHandle m_hWeapon; // +0x08c0
    CBaseHandle m_hOwner; // +0x08c4
    uint64_t m_Activity; // +0x08c8
    uint64_t m_sVMName; // +0x08d0
    uint64_t m_sAnimationPrefix; // +0x08d8
    CBaseHandle m_hWeaponModel; // +0x08e0
    int32_t m_iCameraAttachment; // +0x08e4
    Vector m_vecLastCameraAngles; // +0x08e8
    uint32_t m_previousElapsedDuration; // +0x08f4
    uint32_t m_previousCycle; // +0x08f8
    int32_t m_nOldAnimationParity; // +0x08fc
    CBaseHandle m_hOldLayerSequence; // +0x0900
    uint32_t m_oldLayer; // +0x0904
    uint8_t m_oldLayerStartTime[32]; // +0x0908
};
static_assert(offsetof(C_BaseViewModel, m_vecLastFacing) == 0x8a0, "C_BaseViewModel::m_vecLastFacing offset");
static_assert(sizeof(C_BaseViewModel) == 0x928, "C_BaseViewModel size");

class C_BaseFlex : public C_BaseAnimatingOverlay, public IBoneTransformOverride {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_BaseFlex(); // client.dll:0x7d2e40 (schema class ops 0x2fe6f0, 0x30e870)
    int OnBoneTransformOverride(CSkeletonInstance* pSkeleton, int nBoneIndex, const matrix3x4_t& matBoneToWorld, void* pTransform, bool* pbFlag, const matrix3x4_t* pParentToWorld, matrix3x4_t& matOut) override; // src: client.dll:0x7d6ce0
    virtual void InitPhonemeStrings(); // slot 261 (+0x828)
    virtual void v262(); virtual void v263(); virtual void v264(); virtual void v265();
    virtual bool OnClearAnimation(void* pState, int nArg2, bool bClear); // slot 266 (+0x850)
    virtual void v267(); virtual void v268();

    void OnViewTargetChanged(); // client.dll:0x7d6280 (change callback, registered at client.dll:0x2fe850)
    void SetFlexWeight(int iController, float flWeight);
    void BaseFlexPostDataA(); // src: client.dll:0x7d3740
    void BaseFlexPostDataB(); // src: client.dll:0x7d6300
    void OnNewModel(WearableModelArg_t a, WearableModelArg_t b); // src: client.dll:0x7d3890 (vtable slot 205)
    void OnFlexPostDataChanged(uint32_t nUpdateType);

    struct Emphasized_Phoneme {
        CUtlString m_sClassName;    // +0x00
        uint64_t m_nClassToken;     // +0x08
        uint64_t m_nClassMeta;      // +0x10 (m_sClassName schema span 24 B)
        float m_flAmount;           // +0x18
        bool m_bRequired;           // +0x1c
        bool m_bBasechecked;        // +0x1d
        bool m_bValid;              // +0x1e
        uint8_t m_bValidAlign;      // +0x1f
    };
    static_assert(sizeof(Emphasized_Phoneme) == 0x20, "C_BaseFlex::Emphasized_Phoneme size");

    uint8_t m_viewtarget[16]; // +0x08a0
    CWrappedInterpolatedVarStorage<Vector>* m_pViewTargetInterpolation; // +0x08b0 guess: name
    uint8_t m_flexWeight[24]; // +0x08b8
    uint8_t m_blinktoggle[104]; // +0x08d0
    int32_t m_nLastFlexUpdateFrameCount; // +0x0938
    uint8_t m_CachedViewTarget[20]; // +0x093c
    int32_t m_iBlink; // +0x0950
    uint32_t m_blinktime; // +0x0954
    uint32_t m_prevblinktoggle; // +0x0958
    int32_t m_iBlinkSlider; // +0x095c
    int32_t m_iJawOpen; // +0x0960
    float m_flJawOpenAmount; // +0x0964
    float m_flBlinkAmount; // +0x0968
    int32_t m_iMouthAttachment; // +0x096c
    int32_t m_iEyeAttachment; // +0x0970
    uint8_t m_bResetFlexWeightsOnModelChange[28]; // +0x0974
    int32_t m_iEyeLidUpDownPP; // +0x0990
    int32_t m_iEyeLidLeftRightPP; // +0x0994
    float m_flMinEyeUpDown; // +0x0998
    float m_flMaxEyeUpDown; // +0x099c
    float m_flMinEyeLeftRight; // +0x09a0
    float m_flMaxEyeLeftRight; // +0x09a4
    int32_t m_nEyeOcclusionRendererBone; // +0x09a8
    uint8_t m_mEyeOcclusionRendererCameraToBoneTransform[48]; // +0x09ac
    Vector m_vEyeOcclusionRendererHalfExtent; // +0x09dc
    class CSceneObject* m_pEyeOcclusionSceneObject; // +0x09e8 guess: name (not in the schema; destroyed by C_EconEntity::UpdateOnRemove 0x8e07b0, 0x7d3610, 0x631d80)
    union {
        uint64_t m_nEyeOcclusionTail;         // +0x09f0 guess: extent
        uint64_t m_nUnknown9F0;               // +0x09f0, unreflected
    };
    Emphasized_Phoneme m_PhonemeClasses[3]; // +0x09f8 (schema 96 B)
};
static_assert(offsetof(C_BaseFlex, m_pEyeOcclusionSceneObject) == 0x9e8, "eye occlusion scene object");
static_assert(offsetof(C_BaseFlex, m_PhonemeClasses) == 0x9f8, "C_BaseFlex::m_PhonemeClasses offset");
static_assert(sizeof(C_BaseFlex) == 0xa58, "C_BaseFlex size");

class C_BaseCombatCharacter : public C_BaseFlex {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_BaseCombatCharacter(); // client.dll:0x7c0790 (schema class ops 0x2fc830, 0x2fc6e0)
    class NetworkVar_m_hMyWeapons; // src: RTTI CNetworkUtlVectorBase<CHandle<C_BaseCombatWeapon>, C_BaseCombatCharacter::NetworkVar_m_hMyWeapons>

    virtual bool IsInFieldOfViewCone(const Vector& pos, float flCosHalfFov); // slot 269 (+0x868)
    virtual void v270(); virtual void v271(); virtual void v272();
    virtual bool FVisiblePos(const Vector& pos, int traceMask, C_BaseEntity* pTarget); // slot 273 (+0x888)
    virtual void v274(); virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279(); virtual void v280();
    virtual void v281(); virtual void v282();
    virtual void* ResolveWeaponByName(const char* pszName); // slot 283 (+0x8d8)
    virtual void v284(); virtual void v285();
    virtual bool Weapon_Switch(C_BaseCombatWeapon* pWeapon, int nViewModelIndex); // slot 286 (+0x8f0) client.dll:0x7a5500, public SDK name
    virtual void v287();
    virtual C_BaseCombatWeapon* GetActiveWeapon(); // slot 288 (+0x900)
    virtual C_BaseCombatWeapon* GetWeapon(int iIndex); // slot 289 (+0x908)
    virtual bool IsInFieldOfViewVec(const Vector& pos); // slot 290 (+0x910)
    virtual void v291();
    virtual QAngle BodyAnglesV();         // slot 292 (+0x920)
    virtual Vector BodyDirectionA();      // slot 293 (+0x928)
    virtual Vector BodyDirection3DV();    // slot 294 (+0x930)
    virtual Vector BodyDirectionB();      // slot 295 (+0x938)
    virtual Vector BodyDirectionC();      // slot 296 (+0x940)
    virtual Vector BodyDirection2DV();    // slot 297 (+0x948)
    virtual void v298();
    virtual void v299(int nIndex, int nOldCount, int nNewCount); // slot 299 (+0x958) called by OnAmmoChanged (client.dll:0x7c171a). guess: parameter names
    virtual void OnWearablesChanged();    // slot 300 (+0x960) src: str (registered with the thunk client.dll:0x302a34 at 0x2fca41)
    virtual void OnWeaponsChanged();      // slot 301 (+0x968) src: str (thunk client.dll:0x302a40, 0x2fca7c); the last slot of this class

    void UpdateOnRemove(); // slot 10, client.dll:0x7a5380
    void OnAmmoChanged(C_BaseEntity* pEntity, int nIndex, const int32_t* pNewValue); // src: client.dll:0x7c16f0, str (registered at 0x2fcab5). guess: parameter names

    void BaseSetModel(WearableModelArg_t arg1, WearableModelArg_t arg2); // src: client.dll:0x7d3890

    Vector GetBodyDirectionACopy();
    Vector GetBodyDirectionBCopy();
    Vector GetBodyDirectionCCopy();
    Vector BodyDirection3D();
    bool IsInFieldOfViewEntity(C_BaseEntity* pEnt);
    QAngle BodyAngles();
    void DoCharacterMuzzleFlash();
    bool FVisibleEntity(C_BaseEntity* pEnt, int traceMask);
    void SetCharacterModel(WearableModelArg_t arg1, WearableModelArg_t arg2);
    Vector BodyDirection2D();
    void OnCombatCharacterPostDataChanged(uint32_t nUpdateType);
    bool FInViewConeDot(const Vector& vecSpot);

    float m_flNextAttack; // +0x0a58
    int32_t m_iAmmo[32]; // +0x0a5c (MAX_AMMO_SLOTS ints; C_BaseCombatWeapon::HasPrimaryAmmo client.dll:0x7a9c90 indexes it; same as server CBaseCombatCharacter)
    CUtlVectorRaw m_hMyWeapons; // +0x0ae0
    CBaseHandle m_hActiveWeapon; // +0x0af8
    CUtlVector<CBaseHandle> m_hMyWearables; // +0x0b00
    int32_t m_bloodColor; // +0x0b18
    int32_t m_leftFootAttachment; // +0x0b1c
    int32_t m_rightFootAttachment; // +0x0b20
    int32_t m_nWaterWakeMode; // +0x0b24
    float m_flWaterWorldZ; // +0x0b28
    float m_flWaterNextTraceTime; // +0x0b2c
    float m_flFieldOfView; // +0x0b30
    uint32_t m_nFieldOfViewPad; // +0x0b34
    uint8_t m_footstepTimer[16]; // +0x0b38
    uint8_t m_waterWakeRunningParticleEffect[32]; // +0x0b48
    uint8_t m_waterWakeWalkingParticleEffect[32]; // +0x0b68
    uint8_t m_waterIdleParticleEffect[32]; // +0x0b88
};
static_assert(offsetof(C_BaseCombatCharacter, m_flNextAttack) == 0xa58, "C_BaseCombatCharacter::m_flNextAttack offset");
static_assert(offsetof(C_BaseCombatCharacter, m_flFieldOfView) == 0xb30, "C_BaseCombatCharacter::m_flFieldOfView offset");
static_assert(sizeof(C_BaseCombatCharacter) == 0xba8, "C_BaseCombatCharacter size");

class C_BasePlayer : public C_BaseCombatCharacter {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_BasePlayer(); // client.dll:0x7d9d80 (schema class ops 0x2fecb0)

    // public SDK c_baseplayer.h; the first two are expanded in the third
    class IClientVehicle* GetVehicle();
    void CacheVehicleView();
    void CalcVehicleView(class IClientVehicle* pVehicle, Vector& eyeOrigin, QAngle& eyeAngles, float& zNear, float& zFar, float& fov); // client.dll:0x7b4820

    // src: public SDK c_baseplayer.h inline accessor (CGameMovement::StayOnGround client.dll:0x85a060, StepMove 0x859610)
    float GetStepSize() const { return m_Local.m_flStepSize; }

    bool Weapon_Switch(C_BaseCombatWeapon* pWeapon, int nViewModelIndex) override; // slot 286, client.dll:0x7b29f0
    void OnRestore() override;       // slot 17, client.dll:0x7db910
    void OnFirstReceived() override; // slot 35, client.dll:0x7da580 (the body of the public SDK Spawn)
    bool ShouldDraw() override;      // slot 82, client.dll:0x7dd070
    void OnDataChanged(DataUpdateType_t updateType) override; // slot 86, client.dll:0x7dba00 (public SDK name)
    bool ShouldDrawThisPlayer();     // public SDK name, expanded in ShouldDraw
    bool OnFixAngle(const class CEntityMessageFixAngle& msg); // src: client.dll:0x7e0ee0 guess: name; handler of entity message 141
    void OnObserverTargetChanged();  // client.dll:0x7dff80 (change callback, registered at client.dll:0x2fefd5)
    C_BaseEntity* GetViewModel(int nIndex); // src: client.dll:0x7df5d0
    void NotifyViewModels();         // src: client.dll:0x7da880 guess: name
    int GetUserID();                 // src: client.dll:0x7def10 (public SDK name)
    void SharedSpawn();              // src: client.dll:0x7b4f80 (public SDK name)
    void UpdateOnRemove();           // slot 10, client.dll:0x7da650
    void TurnOffFlashlight();        // src: client.dll:0x7dcee0 guess: name; clears m_bFlashlightEnabled
    void DoMuzzleFlash() override;   // slot 251, client.dll:0x7b4da0 (public SDK name)
    void PhysicsSimulate() override; // slot 127 (+0x3f8): client.dll:0x7df8e0 (public SDK name)
    void GetRagdollInitBoneArrays(BonePoseCache<matrix3x4_t>& deltaBones0, BonePoseCache<matrix3x4_t>& deltaBones1,
                                  BonePoseCache<matrix3x4_t>& currentBones, float boneDt); // src: SDK c_baseplayer.h, client.dll:0x7e0060
    virtual void v302(); virtual void CalcView(Vector& eyeOrigin, QAngle& eyeAngles, float& zNear, float& zFar, float& fov); /* slot 303 (+0x978) client.dll:0x7b3d90; as client_hltv_camera.h */ virtual void CalcViewModelView(const Vector& eyeOrigin, const QAngle& eyeAngles); /* slot 304 (+0x980) client.dll:0x7b4040 */ virtual float CalcRoll(const QAngle& angles, const Vector& velocity, float rollangle, float rollspeed); /* slot 305 (+0x988): called at client.dll:0x7b49e2; public SDK c_baseplayer.h */
    virtual bool OnInEyeObserverCheck(); // slot 306 (+0x990); the result is tested at client.dll:0x7eb981
    virtual void SetPlayerUnderwater(bool bState); // slot 307 (+0x998) client.dll:0x7b5460, public SDK name
    virtual void v308(); virtual void v309(); virtual void v310();
    virtual void v311();
    virtual QAngle GetViewAnglesWithFlag(int nFlag); // slot 312 (+0x9c0)
    virtual void v313(); virtual void v314(); virtual void v315(); virtual void v316(); virtual void v317(); virtual void v318(); virtual void v319();
    virtual void PlayerUse(bool bUnk); // slot 320 (+0xa00) Source SDK name; called by ItemPreFrame client.dll:0x7b0e87; guess: argument
    virtual void v321();
    virtual C_BaseEntity* FindUseEntity(float flRange, float flArg2, float flArg3, void* pArg4, bool bFlag); // slot 322 (+0xa10)
    virtual void v323(); virtual void v324(); virtual void v325(); virtual void v326();
    virtual int GetObserverMode() const; // slot 327 (+0xa38) public SDK name
    virtual C_BaseEntity* GetObserverTarget(); // slot 328 (+0xa40)
    virtual bool IsHLTV(); // slot 329 (+0xa48)
    virtual void v330();
    virtual void OnLocalPlayerRestored(); // slot 331 (+0xa58)
    virtual void v332(); virtual void v333(); virtual void v334(); virtual void v335(); virtual void v336(); virtual void GetFlashlightOffset(const Vector& vecForward, const Vector& vecRight, const Vector& vecUp, Vector* pVecOffset) const; /* slot 337 (+0xa88) client.dll:0x848390, public SDK name (ConVars r_flashlightoffset*) */
    virtual void v338(); virtual void v339(); virtual void v340(); virtual C_BaseAnimating* GetRenderedWeaponModel(); /* slot 341 (+0xaa8) client.dll:0x7dede0, public SDK name */ virtual void v342(); virtual void v343(); virtual void v344(); virtual void v345(); virtual bool ShouldDrawLocalPlayer(); /* slot 346 (+0xad0) client.dll:0x7def00, public SDK name; asked first by GetRenderedWeaponModel */
    virtual int GetTimeOfDayIndex(); // src: guess - slot 347, client.dll:0x27d42a selects a time-of-day channel
    virtual void v348(); virtual void v349(); virtual void v350(); virtual void v351();
    virtual void PreThink();     // slot 352 (+0xb00) client.dll:0x7df110, public SDK name
    virtual void PostThink(); /* slot 353 (+0xb08) client.dll:0x7df1f0, public SDK name */
    virtual void ItemPreFrame(); // slot 354 (+0xb10) client.dll:0x7b0e70, public SDK name
    virtual void ItemPostFrame(); /* slot 355 (+0xb18) client.dll:0x7b0f50, public SDK name */ virtual void v356(); virtual void v357();
    virtual void Weapon_SetLast(C_BaseCombatWeapon* pWeapon); /* slot 358 (+0xb30) client.dll:0x7b28d0, public SDK name */ virtual bool Weapon_ShouldSetLast(C_BaseCombatWeapon* pOldWeapon, C_BaseCombatWeapon* pNewWeapon); /* slot 359 (+0xb38) returns true here, public SDK name */
    virtual bool CanSwitchToWeapon(C_BaseCombatWeapon* pWeapon); // slot 360 (+0xb40)
    virtual void v361();
    virtual void SelectWeaponItem(void* pWeapon); // slot 362 (+0xb50)
    virtual void v363();
    virtual void WaterMove(); // slot 364 (+0xb60) guess: name; PreThink calls it between ItemPreFrame and the water state as in the public SDK
    virtual float GetFOV(); // slot 365 (+0xb68)
    virtual float GetDefaultFOV(); // slot 366 (+0xb70)
    virtual void v367(); virtual void v368();
    virtual float GetZFarOverride(); // slot 369 (+0xb88): client.dll:0x7b5300 guess: name (CViewRender::GetZFar uses a positive value)
    virtual void v370(); virtual void v371(); virtual void v372();
    virtual void v373(); virtual void v374(); virtual const Vector GetPlayerMins() const; /* slot 375 (+0xbb8) client.dll:0x7b18e0, public SDK name */ virtual const Vector GetPlayerMaxs() const; /* slot 376 (+0xbc0) client.dll:0x7b19a0, public SDK name */ virtual void v377(); virtual void UpdateCollisionBounds(); /* slot 378 (+0xbd0) client.dll:0x7b1a60, public SDK name */
    virtual C_BaseEntity* GetVehicleEntity(); // slot 379 (+0xbd8)
    virtual void v380(); virtual void v381(); virtual void v382(); virtual void v383(); virtual const QAngle& GetPunchAngle(); /* slot 384 (+0xc00) client.dll:0x7dfa20, public SDK name */
    virtual bool CanJump(); // slot 385 (+0xc08): base returns true; CGameMovement::CheckJumpButton client.dll:0x85b2be // guess: name
    virtual void v386();
    virtual void UpdateStepSound(struct surfacedata_t* psurface, const Vector& vecOrigin, const Vector& vecVelocity); // slot 387 (+0xc18) client.dll:0x7b20b0, public SDK name
    virtual void PlayStepSound(const Vector& vecOrigin, struct surfacedata_t* psurface, float fvol, bool force); // slot 388 (+0xc20) client.dll:0x7b23e0, public SDK name
    virtual struct surfacedata_t* GetLadderSurface(const Vector& origin, const char* pszSurfaceName); // slot 389 (+0xc28) client.dll:0x7b2030, public SDK name; guess: the second name, UpdateStepSound passes "ladder"
    virtual void GetStepSoundVelocities(float* velwalk, float* velrun); /* slot 390 (+0xc30) client.dll:0x7b2710, public SDK name */ virtual void SetStepSoundTime(int iStepSoundTime, bool bWalking); /* slot 391 (+0xc38) client.dll:0x7b2760, public SDK name */ virtual void v392(); virtual void v393(); virtual void v394();
    virtual const fogparams_t* GetFogParams(); // slot 395 (+0xc58): Source SDK name; CViewRender::GetZFar client.dll:0x8a44e9 reads farz
    virtual void v396(); virtual void v397(); virtual void v398(); virtual void v399();
    virtual void CalcPlayerView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); /* slot 400 (+0xc80) client.dll:0x7b4160, public SDK name */ virtual void CalcObserverView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); /* slot 401 (+0xc88) client.dll:0x7b4c00, public SDK name */ virtual void v402(); virtual void CalcChaseCamView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); /* slot 403 (+0xc98) client.dll:0x7dd310, public SDK name */ virtual void CalcInEyeCamView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); /* slot 404 (+0xca0) client.dll:0x7de520, public SDK name */
    virtual void CalcDeathCamView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); // slot 405 (+0xca8) public SDK name and order; the OBS_MODE_DEATHCAM case of client.dll:0x7b4c00
    virtual void CalcRoamingView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); // slot 406 (+0xcb0) OBS_MODE_ROAMING and OBS_MODE_FIXED there
    virtual void CalcFreezeCamView(Vector& eyeOrigin, QAngle& eyeAngles, float& fov); // slot 407 (+0xcb8) OBS_MODE_FREEZECAM there
    virtual void v408(); virtual void v409();
    virtual void v410(); virtual void v411(); virtual void v412(); virtual C_BaseEntity* FindEntityClassForward(const char* pszClassname); /* slot 413 (+0xce8) public SDK player.cpp name; client.dll:0x7b5d87 */
    virtual C_BaseEntity* FindEntityForward(bool fHull); // slot 414 (+0xcf0) client.dll:0x7b5b50, public SDK player.cpp name (fHull picks the trace mask)
    virtual C_BaseEntity* FindPickerEntityClass(const char* pszClassname); // slot 415 (+0xcf8) client.dll:0x7b5d70, public SDK player.cpp name; slots 413..416 stand in its order
    virtual C_BaseEntity* FindPickerEntity(); // slot 416 (+0xd00): GetNextCommandEntity tail-calls it after dynamic_cast to C_BasePlayer (client.dll:0x79ed4e); server twin slot 561 // guess: name of the member
    virtual C_BaseEntity* FindEntityTypeForward(const CSchemaClassBinding* pClassBinding); // slot 417 (+0xd08): called by FindPickerEntityType (client.dll:0x7b6274) // guess: name
    virtual C_BaseEntity* FindPickerEntityType(const CSchemaClassBinding* pClassBinding);  // slot 418 (+0xd10): client.dll:0x7b6260 // guess: name

    bool BasePlayerShouldPredict(); // src: client.dll:0x7c7f90
    void RefreshLocalPlayer();      // src: client.dll:0x7e02f0
    void ComputeEyeDirection(Vector* pFwd, Vector* pRight, Vector* pUp); // src: client.dll:0x7b1c40
    void RunPlayerMove(void* pArg); // src: client.dll:0x867c30

    void OnTeamChanged();
    EntIndex_t GetUseEntityIndex();
    bool PostRestorePlayer();
    void UpdateVehicleView();
    void UpdatePlayerMove(void* pArg);
    void UpdateAllWeapons();
    void ForwardActiveWeaponEvent(void* pA, void* pB, int nC);
    int CheckInEyeObserver();
    Vector GetAimForwardVector();
    void SwitchToWeaponIfAllowed(C_BaseCombatWeapon* pWeapon);
    float ComputeDefaultFOV();
    void UpdateUnderwaterState(); // public SDK name, expanded in PreThink
    C_BaseCombatWeapon* GetActiveWeaponForSelection(); // slot 288 (+0x900) client.dll:0x7df6c0 guess: name

    virtual bool IsObserverModeNone();
    virtual bool IsNotDeathCam();
    virtual bool IsNotActiveWeapon(void* pWeapon);
    const QAngle& EyeAngles() override; // slot 170, client.dll:0x7b1430
    const QAngle& LocalEyeAngles() override; // slot 171, client.dll:0x7b15e0
    Vector EyePosition(); // slot 169 (+0x548), client.dll:0x7b15f0; public SDK name
    virtual QAngle GetEyeAnglesCopy();
    virtual void SelectItem(const char* pszName);
    virtual bool IsLocalClientPlayer();
    virtual bool ShouldPredict();
    virtual const char* GetPlayerName();
    virtual EntIndex_t GetVehicleEntIndex();

    int32_t m_nFieldBA8; // +0x0ba8 guess: name (zeroed at C_BasePlayer ctor client.dll:0x7d9de9)
    uint32_t m_nFieldBAC; // +0x0bac guess: name (bitfields cleared at client.dll:0x7d9daa..0x7d9dd8)
    Vector m_vecFlashlightOrigin; // +0x0bb0
    Vector m_vecFlashlightForward; // +0x0bbc
    Vector m_vecFlashlightUp; // +0x0bc8
    Vector m_vecFlashlightRight; // +0x0bd4
    bool m_bBehindLocalPlayer; // +0x0be0
    int32_t m_nBehindLocalPlayerFrame; // +0x0be4
    fogparams_t m_CurrentFog; // +0x0be8
    CBaseHandle m_hOldFogController; // +0x0c48
    uint8_t m_bOverrideFogColor[5]; // +0x0c4c
    uint8_t m_OverrideFogColor[20]; // +0x0c51
    uint8_t m_bOverrideFogStartEnd[7]; // +0x0c65
    uint8_t m_fOverrideFogStart[20]; // +0x0c6c
    uint8_t m_fOverrideFogEnd[20]; // +0x0c80
    int32_t m_StuckLast; // +0x0c94
    C_PlayerLocalData m_Local; // +0x0c98
    uint64_t m_hTonemapController; // +0x0e80
    C_PlayerState m_pl; // +0x0e88
    uint32_t m_iFOV; // +0x0ea0
    uint32_t m_iFOVStart; // +0x0ea4
    uint64_t m_afButtonLast; // +0x0ea8
    uint64_t m_afButtonPressed; // +0x0eb0
    uint64_t m_afButtonReleased; // +0x0eb8
    uint64_t m_nButtons; // +0x0ec0
    float m_surfaceFriction; // +0x0ec8
    int32_t m_nImpulse; // +0x0ecc
    uint32_t m_ladderSurfaceProps; // +0x0ed0
    int32_t m_flPhysics; // +0x0ed4
    float m_flFOVTime; // +0x0ed8
    float m_flWaterJumpTime; // +0x0edc
    float m_flSwimSoundTime; // +0x0ee0
    float m_flStepSoundTime; // +0x0ee4
    Vector m_vecLadderNormal; // +0x0ee8
    char m_szAnimExtension[32]; // +0x0ef4
    int32_t m_nOldTickBase; // +0x0f14
    int32_t m_iBonusProgress; // +0x0f18
    int32_t m_iBonusChallenge; // +0x0f1c
    float m_flMaxspeed; // +0x0f20
    CBaseHandle m_hZoomOwner; // +0x0f24
    CBaseHandle m_hVehicle; // +0x0f28
    CBaseHandle m_hLastWeapon; // +0x0f2c
    uint64_t m_hViewModel; // +0x0f30
    CBaseHandle m_hPropHMDAvatar; // +0x0f38
    CBaseHandle m_hPointHMDAnchor; // +0x0f3c
    int32_t m_VRControllerType; // +0x0f40
    bool m_fOnTarget; // +0x0f44
    uint32_t m_iDefaultFOV; // +0x0f48
    uint64_t m_afButtonDisabled; // +0x0f50
    uint64_t m_afButtonForced; // +0x0f58
    void* m_pCurrentCommand; // +0x0f60
    CBaseHandle m_hViewEntity; // +0x0f68
    CBaseHandle m_hConstraintEntity; // +0x0f6c
    Vector m_vecConstraintCenter; // +0x0f70
    float m_flConstraintRadius; // +0x0f7c
    float m_flConstraintWidth; // +0x0f80
    float m_flConstraintSpeedFactor; // +0x0f84
    bool m_bConstraintPastRadius; // +0x0f88
    uint8_t m_iObserverMode; // +0x0f89
    CBaseHandle m_hObserverTarget; // +0x0f8c
    float m_flObserverChaseDistance; // +0x0f90
    Vector m_vecFreezeFrameStart; // +0x0f94
    float m_flFreezeFrameStartTime; // +0x0fa0
    float m_flFreezeFrameDistance; // +0x0fa4
    bool m_bStartedFreezeFraming; // +0x0fa8
    bool m_bFinishedFreezeFraming; // +0x0fa9
    float m_flDeathTime; // +0x0fac
    CBaseHandle m_hOldVehicle; // +0x0fb0
    CBaseHandle m_hUseEntity; // +0x0fb4
    CBaseHandle m_hHeldEntity; // +0x0fb8
    Vector m_vecWaterJumpVel; // +0x0fbc
    QAngle m_vecOldViewAngles; // +0x0fc8 (schema QAngle)
    alignas(8) uint8_t m_angDemoViewAngles[24]; // +0x0fd8 (schema type 0x94, 8-aligned networked QAngle wrapper)
    bool m_bWasFrozen; // +0x0ff0
    uint32_t m_nTickBase; // +0x0ff4
    int32_t m_nFinalPredictedTick; // +0x0ff8
    bool m_bFlashlightEnabled; // +0x0ffc (public SDK name; a byte: client.dll:0x7dcee6, 0x7dd019)
    float m_flOldPlayerZ; // +0x1000
    float m_flOldPlayerViewOffsetZ; // +0x1004
    Vector m_vecVehicleViewOrigin; // +0x1008
    QAngle m_vecVehicleViewAngles; // +0x1014
    float m_flVehicleViewFOV; // +0x1020
    int32_t m_nVehicleViewSavedFrame; // +0x1024
    C_CommandContext m_CommandContext; // +0x1028
    float m_flWaterSurfaceZ; // +0x1380
    bool m_bResampleWaterSurface; // +0x1384
    uint64_t m_tWaterParticleTimer; // +0x1388
    bool m_bPlayerUnderwater; // +0x1390
    int32_t m_ArmorValue; // +0x1394
    float m_flNextAvoidanceTime; // +0x1398
    float m_flAvoidanceRight; // +0x139c
    float m_flAvoidanceForward; // +0x13a0
    float m_flAvoidanceDotForward; // +0x13a4
    float m_flAvoidanceDotRight; // +0x13a8
    float m_flLaggedMovementValue; // +0x13ac
    Vector m_vecPredictionError; // +0x13b0
    float m_flPredictionErrorTime; // +0x13bc
    Vector m_vecPreviouslyPredictedOrigin; // +0x13c0
    char m_szLastPlaceName[20]; // +0x13cc
    uint32_t m_surfaceProps; // +0x13e0 (CategorizeGroundSurface client.dll:0x857cf9 stores 32 bits)
    struct surfacedata_t* m_pSurfaceData; // +0x13e8 (same place in the public SDK; not in the schema)
    char m_chTextureType; // +0x13f0
    bool m_bSentFreezeFrame; // +0x13f1
    float m_flFreezeZOffset; // +0x13f4
    CUtlVectorRaw m_hSplitScreenPlayers; // +0x13f8
    int32_t m_nSplitScreenSlot; // +0x1410
    CBaseHandle m_hSplitOwner; // +0x1414
    bool m_bIsLocalPlayer; // +0x1418
    Vector m_movementCollisionNormal; // +0x141c (schema Vector at +0x141c)
    Vector m_groundNormal; // +0x1428
    Vector m_vOldOrigin; // +0x1434
    float m_flOldSimulationTime; // +0x1440
    uint32_t m_stuckCharacter; // +0x1444
    CBaseHandle m_hPostProcessCtrl; // +0x1448
    CBaseHandle m_hColorCorrectionCtrl; // +0x144c
    C_fogplayerparams_t m_PlayerFog; // +0x1450
    Vector m_vecElevatorFixup; // +0x1490
    int64_t m_nUnHoldableButtons; // +0x14a0
};
static_assert(offsetof(C_BasePlayer, m_bIsLocalPlayer) == 0x1418, "C_BasePlayer::m_bIsLocalPlayer offset");
static_assert(sizeof(C_BasePlayer) == 0x14a8, "C_BasePlayer size");

struct WeaponActTable_t {
    int32_t m_nBaseAct;
    int32_t m_nWeaponAct;
    bool m_bRequired;
    uint8_t m_nAlign[3];
};
static_assert(sizeof(WeaponActTable_t) == 0x0c, "WeaponActTable_t size");

struct SoundEventGuid_t {
    uint32_t m_nGuid;
};
static_assert(sizeof(SoundEventGuid_t) == 4, "SoundEventGuid_t size");

class ISoundEmitterSystemBase {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void StopSoundGuid(SoundEventGuid_t hGuid); // slot 15 (+0x78)
};
extern ISoundEmitterSystemBase* g_pSoundEmitterSystem; // src: client.dll:0x111bd40

struct WeaponReloadSound_t {
    SoundEventGuid_t m_hGuid;
    int32_t m_nFlags;
};
static_assert(sizeof(WeaponReloadSound_t) == 0x08, "WeaponReloadSound_t size");

class C_BaseCombatWeapon : public C_BaseAnimating, public IAttachmentOverride {
public:

    virtual bool IsPredicted(); // slot 260 (+0x820) guess: name (Source SDK C_BaseCombatWeapon; C_BasePlayer::ItemPreFrame client.dll:0x7b0f25)
    virtual void v261(); virtual void v262(); virtual void v263(); virtual void v264(); virtual void Equip(C_BaseCombatCharacter* pOwner); /* slot 265 (+0x848) client.dll:0x7a8fd0; public SDK name */ virtual void v266();
    virtual void OnPlayerWeaponUpdate(C_BasePlayer* pPlayer); // slot 267 (+0x858)
    virtual void v268();
    virtual bool CanBeSelected(); // slot 269 (+0x868)
    virtual bool VisibleInWeaponSelection(); // slot 270 (+0x870)
    virtual bool HasAmmo();    // slot 271 (+0x878)
    virtual void v272(); virtual void v273(); virtual void v274(); virtual void v275(); virtual void RescindAltFireHudHint(); /* slot 276 (+0x8a0) public SDK name */ virtual void v277(); virtual void v278(); virtual void RescindReloadHudHint(); /* slot 279 (+0x8b8) public SDK name */ virtual void v280();
    virtual void SetActivity(int nActivity); // slot 281 (+0x8c8)
    virtual void SendViewModelAnim(int nSequence); /* slot 282 (+0x8d0) client.dll:0x7a95e0; this and the next names: public SDK, in its order */ virtual void SetViewModel(); /* slot 283 (+0x8d8) client.dll:0x7a9a30 */ virtual void v284(); virtual void v285(); virtual void v286(); virtual bool HasAnyAmmo(); /* slot 287 (+0x8f8) client.dll:0x7a9c40; public SDK name */
    virtual bool HasPrimaryAmmo(); // slot 288 (+0x900)
    virtual bool HasSecondaryAmmo(); // slot 289 (+0x908)
    virtual bool CanHolster(); // slot 290 (+0x910)
    virtual bool DefaultDeploy(const char* pszViewModel, const char* pszWorldModel, int nActivity, const char* pszAnimPrefix); // slot 291 (+0x918) public SDK name
    virtual void v292(); virtual void v293(); virtual bool Holster(C_BaseCombatWeapon* pSwitchingTo = nullptr); /* slot 294 (+0x930) client.dll:0x7aa930 */ virtual C_BaseCombatWeapon* GetLastWeapon(); /* slot 295 (+0x938) returns this; public SDK name */ virtual void SetWeaponVisible(bool bVisible); /* slot 296 (+0x940) client.dll:0x7a9ee0 */ virtual bool IsWeaponVisible(); /* slot 297 (+0x948) client.dll:0x7aa070 */
    virtual bool ReloadOrSwitchWeapons(); // slot 298 (+0x950): client.dll:0x7aa230; public Source SDK basecombatweapon_shared.h
    void OnFireOnEmptyEvent() { ReloadOrSwitchWeapons(); } // alias for HandleFireOnEmpty (client.dll:0x7ab530)
    virtual void v299();
    virtual void ItemPreFrame(); // slot 300 (+0x960) Source SDK name; called by client.dll:0x7b0f35
    virtual void ItemPostFrame(); /* slot 301 (+0x968) client.dll:0x7aae00 */ virtual void ItemBusyFrame(); /* slot 302 (+0x970) client.dll:0x7ab610 */
    virtual void ItemHolsterFrame(); // slot 303 (+0x978) Source SDK name; called by client.dll:0x7b0ecf
    virtual void WeaponIdle(); /* slot 304 (+0x980) client.dll:0x7ac300 */ virtual void v305(); virtual void v306(); virtual void v307(); virtual void CheckReload(); /* slot 308 (+0x9a0) client.dll:0x7ac340 */ virtual void FinishReload(); /* slot 309 (+0x9a8) client.dll:0x7ac800 */
    virtual void v310(); virtual bool Reload(); /* slot 311 (+0x9b8) client.dll:0x7ac290 */ virtual void PrimaryAttack(); /* slot 312 (+0x9c0) client.dll:0x7acc20 */ virtual void SecondaryAttack(); /* slot 313 (+0x9c8) empty here */ virtual void v314(); virtual void v315(); virtual int GetPrimaryAttackActivity(); /* slot 316 (+0x9e0) client.dll:0x7ac310 returns ACT_VM_PRIMARYATTACK */ virtual void v317();
    virtual int GetDrawActivity(); // slot 318 (+0x9f0) public SDK name
    virtual void v319();
    virtual void v320(); virtual void v321(); virtual void v322(); virtual void v323(); virtual void v324(); virtual float GetFireRate(); /* slot 325 (+0xa28) returns 0 here */
    virtual int GetFireMode1(); // slot 326 (+0xa30)
    virtual int GetFireMode2(); // slot 327 (+0xa38)
    virtual void v328(); virtual void v329(); virtual void v330();
    virtual void WeaponSound(int nType, float flSoundTime); // slot 331 (+0xa58)
    virtual void SendWeaponAnim(int nAct); // slot 332 (+0xa60)
    virtual void v333(); virtual void v334(); virtual void v335(); virtual void v336(); virtual void v337(); virtual void v338(); virtual void SetActivityWithDuration(int nActivity, float flDuration); /* slot 339 (+0xa98) client.dll:0x7a9350 guess: name (the public SDK overload SetActivity(Activity, float)) */ virtual void v340(); virtual void v341(); virtual void v342();
    virtual void v343(); virtual void v344(); virtual void v345(); virtual void v346();
    virtual const class FileWeaponInfo_t& GetWpnData() const; // slot 347 (+0xad8)
    virtual const char* GetViewModel(int nViewModelIndex = 0) const; // slot 348 (+0xae0) public SDK name
    virtual const char* GetWorldModel() const; // slot 349 (+0xae8) public SDK name; client.dll:0x7a7f19 passes the result to SetModel
    virtual const char* GetAnimPrefix() const; // slot 350 (+0xaf0) public SDK name
    virtual void v351(); virtual void v352();
    virtual int32_t GetDefaultClip1(); // slot 353 (+0xb08)
    virtual int32_t GetDefaultClip2(); // slot 354 (+0xb10)
    virtual void v355(); virtual void v356(); virtual void v357();
    virtual int8_t GetWeaponFlags(); // slot 358 (+0xb30)
    virtual void v359(); virtual void v360(); virtual void v361(); virtual void v362();
    virtual const char* GetShootSound(int iIndex) const; // slot 363 (+0xb58) Source SDK name; client.dll:0x7a8720
    virtual void v364();
    virtual bool UsesClipsForAmmo1(); // slot 365 (+0xb68)
    virtual bool UsesClipsForAmmo2(); // slot 366 (+0xb70)
    virtual void v367(); virtual void v368();
    virtual void v369(); virtual void v370(); virtual void v371(); virtual void v372(); virtual void v373(); virtual void v374(); virtual void v375(); virtual void v376(); virtual void v377(); virtual void v378();
    virtual void v379(); virtual void v380(); virtual void v381(); virtual void v382(); virtual void v383(); virtual void v384(); virtual void v385(); virtual void v386();
    virtual WeaponActTable_t* ActivityList(); // slot 387 (+0xc18)
    virtual int ActivityListCount();          // slot 388 (+0xc20)
    virtual void v389(); virtual void v390(); virtual void v391(); virtual void v392(); virtual void v393(); virtual void v394(); virtual void v395();
    virtual bool ShouldDrawBase(); // slot 396 (+0xc60)
    virtual void v397(); virtual void v398(); virtual void v399(); virtual void v400(); virtual void v401(); virtual void v402(); virtual void v403(); virtual CWeakHandle<struct InfoForResourceTypeCModel> GetWorldModelIndex(); /* slot 404 (+0xca0) client.dll:0x7c1ac0 returns m_iWorldModelIndex; public SDK name */ virtual bool IsModelOverridden(); /* slot 405 (+0xca8) client.dll:0x7a5300 guess: name; the model differs from the world model */ virtual bool ShouldDrawWorldModelClone(); /* slot 406 (+0xcb0) client.dll:0x7c20f0 guess: name; the clone asks it in ShouldDraw, client.dll:0x7f00cd */
    virtual void v407(); virtual void v408(); virtual void v409(); virtual void HideThink(); /* slot 410 (+0xcd0) public SDK name; think function of Holster */
    virtual void LoadWeaponData(); // slot 411 (+0xcd8)

    void BaseWeaponOnDataChanged(uint32_t nUpdateType); // src: client.dll:0x5ff350
    void BaseWeaponPostModel();                         // src: client.dll:0x5ef4f0
    bool CheckCustomWeaponDraw();                       // src: client.dll:0x7c2300
    void DoCustomWeaponDraw();                          // src: client.dll:0x7c24c0

    int DrawModelOrCheck();
    void OnDormantStateChanged(int nOldState, int nNewState) override; // slot 11, client.dll:0x7c1840
    void OnRestore() override;                               // slot 17, client.dll:0x7c1a00
    uint32_t ShadowCastType() override;                      // slot 98, client.dll:0x7c1e80
    void OnFirstReceived() override;                         // slot 35, client.dll:0x7a75a0
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7, client.dll:0x7a7e20
    void GiveDefaultAmmo();                                  // public SDK name, expanded in both spawn functions
    void StopReloadSoundOnEvent(int nEvent);
    int GetWeaponModeScore();
    int ActivityOverride(int nBaseAct, bool* pRequired);
    void ReloadWeaponDefault();
    void OnWeaponDataChanged(uint32_t nUpdateType);
    void HandleFireOnEmpty();

    virtual void AbortReload();
    virtual bool ShouldDraw();
    virtual bool ShouldDrawPickup(); // slot 398 (+0xc70): client.dll:0x7c22d0; public SDK c_basecombatweapon.h
    virtual void UpdateOnRemove();
    virtual int GetMuzzleAttachmentIndex_1stPerson();
    virtual int OnActiveWeaponChanged(C_BaseCombatCharacter* pOwner);
    virtual bool ShouldDisplayAltFireHUDHint();
    virtual bool HasWeaponIdleTimeElapsed();
    virtual bool PostDataUpdateMuzzleFlash();
    virtual void MaintainIdealActivity();
    int LookupAttachmentOverride(CUtlStringToken nName, uint8_t* pnAttachment) override; // client.dll:0x7ad540
    int GetAttachmentOverride(bool bFlag, void* pArg, bool* pOutFlag) override;

    inline int32_t GetSkeletonModelSequence() const {
        CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
        ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
        HSequence hSequence = pCtrl->GetSequence();
        return hSequence.m_Value;
    }

    CBaseHandle m_hOwner; // +0x08a0
    int32_t m_nViewModelIndex; // +0x08a4
    float m_flNextPrimaryAttack; // +0x08a8
    float m_flNextSecondaryAttack; // +0x08ac
    int32_t m_nQueuedAttack; // +0x08b0
    float m_flTimeAttackQueued; // +0x08b4
    int64_t m_iViewModelIndex; // +0x08b8
    int64_t m_iWorldModelIndex; // +0x08c0
    int32_t m_iState; // +0x08c8
    int32_t m_iPrimaryAmmoType; // +0x08cc
    int32_t m_iSecondaryAmmoType; // +0x08d0
    int32_t m_iClip1; // +0x08d4
    int32_t m_iClip2; // +0x08d8
    uint32_t m_bOnlyPump; // +0x08dc
    float m_flTimeWeaponIdle; // +0x08e0
    float m_flNextEmptySoundTime; // +0x08e4
    uint32_t m_fMinRange1; // +0x08e8
    uint32_t m_fMinRange2; // +0x08ec
    uint32_t m_fMaxRange1; // +0x08f0
    uint32_t m_fMaxRange2; // +0x08f4
    uint32_t m_fFireDuration; // +0x08f8
    uint32_t m_fMinAdvanceToRange1; // +0x08fc
    uint32_t m_Activity; // +0x0900
    int32_t m_iPrimaryAmmoCount; // +0x0904
    int32_t m_iSecondaryAmmoCount; // +0x0908
    int64_t m_iszName; // +0x0910
    bool m_bRemoveable; // +0x0918
    bool m_bInReload; // +0x0919
    bool m_bFireOnEmpty; // +0x091a
    bool m_bFiresUnderwater; // +0x091b
    bool m_bAltFiresUnderwater; // +0x091c
    uint8_t m_bReloadsSingly[3]; // +0x091d
    CBaseHandle m_hIdealSequence; // +0x0920
    uint32_t m_IdealActivity; // +0x0924
    int32_t m_iSubType; // +0x0928
    float m_flUnlockTime; // +0x092c
    CBaseHandle m_hLocker; // +0x0930
    int32_t m_nTracerAttachmentIndex; // +0x0934
    void* m_pWeaponData;              // +0x0938 (inside schema m_nTracerAttachmentIndex span 20 B)
    int32_t m_nTracerAttachmentExtra[2]; // +0x0940 (schema span 20 B)
    int32_t m_iAltFireHudHintCount; // +0x0948
    int32_t m_iReloadHudHintCount; // +0x094c
    bool m_bAltFireHudHintDisplayed; // +0x0950
    uint8_t m_bReloadHudHintDisplayed[3]; // +0x0951
    float m_flHudHintPollTime; // +0x0954
    float m_flHudHintMinDisplayTime; // +0x0958
    bool m_bJustRestored; // +0x095c
    uint8_t m_bJustRestoredAlign; // +0x095d (schema span 2 B)
    int16_t m_nLastNetworkedModelIndex; // +0x095e
    int64_t m_nPreDataChangedModelIndex; // +0x0960
    C_CombatWeaponClone* m_pWorldModelClone; // +0x0968
    WeaponReloadSound_t m_nReloadSound; // +0x0970
    int64_t m_iOldState; // +0x0978
};
static_assert(offsetof(C_BaseCombatWeapon, m_iState) == 0x8c8, "C_BaseCombatWeapon::m_iState offset");
static_assert(offsetof(C_BaseCombatWeapon, m_iPrimaryAmmoType) == 0x8cc, "C_BaseCombatWeapon::m_iPrimaryAmmoType offset");
static_assert(offsetof(C_BaseCombatWeapon, m_flTimeWeaponIdle) == 0x8e0, "C_BaseCombatWeapon::m_flTimeWeaponIdle offset");
static_assert(offsetof(C_BaseCombatWeapon, m_Activity) == 0x900, "C_BaseCombatWeapon::m_Activity offset");
static_assert(offsetof(C_BaseCombatWeapon, m_bInReload) == 0x919, "C_BaseCombatWeapon::m_bInReload offset");
static_assert(offsetof(C_BaseCombatWeapon, m_hIdealSequence) == 0x920, "C_BaseCombatWeapon::m_hIdealSequence offset");
static_assert(offsetof(C_BaseCombatWeapon, m_nTracerAttachmentIndex) == 0x934, "C_BaseCombatWeapon::m_nTracerAttachmentIndex offset");
static_assert(offsetof(C_BaseCombatWeapon, m_iAltFireHudHintCount) == 0x948, "C_BaseCombatWeapon::m_iAltFireHudHintCount offset");
static_assert(offsetof(C_BaseCombatWeapon, m_bJustRestored) == 0x95c, "C_BaseCombatWeapon::m_bJustRestored offset");
static_assert(offsetof(C_BaseCombatWeapon, m_pWorldModelClone) == 0x968, "C_BaseCombatWeapon::m_pWorldModelClone offset");
static_assert(sizeof(C_BaseCombatWeapon) == 0x980, "C_BaseCombatWeapon size");

class C_PlayerResource : public C_BaseEntity, public IGameResources, public CGameEventListener {
public:
    void BaseResourceInit(); // src: client.dll:0x7c5380
    void ResetResource();    // src: client.dll:0x7fea30
    void FireGameEvent(IGameEvent* event) override; // src: client.dll:0x7fec90 (434 B, 4 chunks)
    void UpdatePlayer(int slot, IGameEvent* event); // src: str "C_PlayerResource::UpdatePlayer"

    void OnResourceCreated();
    const Color& GetPlayerColor(int iIndex) override;
    bool IsFakePlayer(int iIndex) override;
    bool IsLocalPlayer(int iIndex) override;
    const char* GetPlayerName(int iIndex) override; // client.dll:0x7fee50 (public SDK name)
    int GetPlayerScore(int iIndex) override;
    int GetPing(int iIndex) override;
    int GetDeaths(int iIndex) override;
    int GetHealth(int iIndex) override;

    CUtlSymbolLarge m_szName[34]; // +0x04f0 (ctor client.dll:0x7fe520 stores AllocSymbol("unconnected") 34 times; MAX_PLAYERS + 1)
    Color m_Colors[32]; // +0x0600
    int32_t m_iPing[34]; // +0x0680
    int32_t m_iScore[34]; // +0x0708
    int32_t m_iDeaths[34]; // +0x0790
    uint8_t m_bConnected[36]; // +0x0818
    uint8_t m_iTeam[136]; // +0x083c
    uint8_t m_bAlive[36]; // +0x08c4
    int32_t m_iHealth[34]; // +0x08e8
    bool m_bIsFakePlayer[36]; // +0x0970
    int32_t m_nEventPlayerInfo; // +0x0994
};
static_assert(offsetof(C_PlayerResource, m_szName) == 0x4f0, "C_PlayerResource::m_szName offset");
static_assert(sizeof(C_PlayerResource) == 0x998, "C_PlayerResource size");

extern C_PlayerResource* g_pPlayerResource; // src: client.dll:0x11420c8

class C_EconEntity : public C_BaseFlex, public IHasAttributes {
public:
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // op 0 of the schema class ops (guess name)
    C_EconEntity(); // client.dll:0x8e0400 (schema class ops 0x8e1ed0, 0x9365c0)

    // src: schema C_EconEntity::AttachedParticleInfo_t (0xc B) / C_EconEntity::AttachedModelData_t (0x10 B): element
    //      types of m_vecAttachedParticles / m_vecAttachedModels (sizes registered by op 0 of the class ops, 0x8e1ed0);
    //      public SDK econ_entity.h AttachedModelData_t { const model_t* m_pModel; int m_iModelDisplayFlags; }.
    struct AttachedParticleInfo_t {
        AttachedParticleInfo_t() : m_nAttachedParticleIndex(-1), m_customType(0) {} // src: client.dll:0x92b470
        int32_t m_nAttachedParticleIndex; // +0x00
        int32_t m_customType;             // +0x04
        bool m_bShouldDestroyImmediately; // +0x08
    };
    struct AttachedModelData_t {
        const void* m_pModel;         // +0x00 guess: SDK member (not a schema field)
        int32_t m_iModelDisplayFlags; // +0x08
    };
    // slots 269..292 (vtable client.dll:0xeabbc8 has 293 entries); names: public SDK econ_entity.h
    virtual void v269(); virtual void v270(); virtual void v271(); virtual void v272(); virtual void v273();
    virtual bool ShouldDrawParticleSystems(); // slot 274 (+0x890) client.dll:0x8e1020
    virtual void v275(); virtual void v276(); virtual void v277(); virtual void v278(); virtual void v279(); virtual void v280();
    virtual void v281(); virtual void v282(); virtual void v283(); virtual void v284(); virtual void v285(); virtual void v286();
    virtual void v287(); virtual void v288();
    virtual bool UpdateBodygroups(C_BaseCombatCharacter* pOwner, int iState); // slot 289 (+0x908) returns false; Equip passes 1 (client.dll:0x935d02)
    virtual void v290(); virtual void v291(); virtual void v292();

    void* ForwardEconModelDraw(void* pA, int32_t nB, void* pC, void* pD);

    void UpdateOnRemove();                                      // vtable slot 10: client.dll:0x8e07b0
    void PreDataUpdate(DataUpdateType_t updateType) override;   // vtable slot 12: client.dll:0x8e0b70
    void HandleAnimEvent(const ClientAnimEvent_t& event) override; // vtable slot 236: client.dll:0x8e1260
    uint8_t LookupAttachment(CUtlStringToken nName);              // vtable slot 280: client.dll:0x8e1a60 guess: name
    void BaseHandleAnimEvent(const ClientAnimEvent_t& event);   // src: client.dll:0x5ea860
    void UpdateAttachedParticles(int32_t nMode, bool bForce);   // src: client.dll:0x8e14f0 (C_EconWearable::ResetWearableEffect) guess: name

    CAttributeContainer m_AttributeManager; // +0x0a60
    uint32_t m_bClientside; // +0x0ba0
    int32_t m_nDisableMode; // +0x0ba4
    bool m_bParticleSystemsCreated; // +0x0ba8
    uint8_t m_bForceDestroyAttachedParticlesImmediately[7]; // +0x0ba9
    CUtlVectorRaw m_vecAttachedParticles; // +0x0bb0
    CBaseHandle m_hViewmodelAttachment; // +0x0bc8
    int32_t m_iOldTeam; // +0x0bcc
    bool m_bAttachmentDirty; // +0x0bd0
    uint8_t m_iOldStyle[3]; // +0x0bd1
    CBaseHandle m_hOldProvidee; // +0x0bd4
    CUtlVectorRaw m_vecAttachedModels; // +0x0bd8
};
static_assert(offsetof(C_EconEntity, m_bParticleSystemsCreated) == 0xba8, "C_EconEntity::m_bParticleSystemsCreated offset");
static_assert(sizeof(C_EconEntity) == 0xbf0, "C_EconEntity size");

struct CClientEntityIterator {
    void* m_pIdentity;
    void* m_pFilterA;
    void* m_pFilterB;
    void* m_pFilterC;

    CClientEntityIterator(void* pA, void* pB); // src: client.dll:0xa4b100
    C_BaseEntity* Next();                       // src: client.dll:0xa58330
};
static_assert(sizeof(CClientEntityIterator) == 0x20, "CClientEntityIterator size");

struct CResourceObject;
class CSceneLightObject; // scene_object.h

struct Ray_t;
class CGameTrace;

// src: guess - client.dll:0x79f138 initializes this query at rsp+0x30,
// then passes it to the profiled trace at 0x70dda0.
struct ClientTraceQuery {
    uint64_t m_nInteractsWith;
    uint64_t m_nInteractsExclude;
    uint64_t m_nInteractsAs;
    uint32_t m_nOwnerId;
    uint16_t m_nHierarchyId;
    uint8_t m_nCollisionGroup;
    uint8_t m_nFlags;
    uint32_t m_nObjectSetMask;
};
static_assert(sizeof(ClientTraceQuery) == 0x28, "ClientTraceQuery size");

// guess: names; the result CSource2Client slot 50 (client.dll:0x81d2d0) fills in.
struct EntitySoundToken_t {
    uint16_t m_nToken; // +0x00 C_BaseEntity::GetSoundToken()
    uint8_t m_nState;  // +0x02 what the sound token manager's slot 3 returns for a nonzero token
};
static_assert(sizeof(EntitySoundToken_t) == 0x4, "EntitySoundToken_t size");

struct AudioState_t; // clientmode_shared.h

struct CHLTVViewSetup;
struct ClientViewTransform_t;

struct CSplitScreenSlot; // tier1/convar.h

struct ClientMapEntry_t;
struct GameSessionConfiguration_t;
struct ScreenFade_t;
class IPrerequisiteRegistry;
class IWorldSession;

// src: RTTI .?AVISource2Client@@ and .?AVIFieldChangeLimitSpew@@, the two bases of CSource2Client. Only the first five slots.
class ISource2Client {
public:
    virtual void v00(); virtual void v01(); virtual void v02();
    virtual int Init();
    virtual void Shutdown();
};
class IFieldChangeLimitSpew { // vtable client.dll:0xe82f50, one slot (0x81fe80)
public:
    virtual void Unk_00();
};

enum ButtonCode_t : int;

class CSource2Client : public ISource2Client, public IFieldChangeLimitSpew {
public:
    void v00() override; void v01() override; void v02() override;
    int Init() override;      // slot 3 (+0x18): client.dll:0x81af10
    void Shutdown() override; // slot 4 (+0x20): client.dll:0x81b540, str "CSource2Client::Shutdown\n"
    virtual void v05();
    virtual const struct AppSystemInfo_t* GetDependencies(); // slot 6 (+0x30): public IAppSystem name; client.dll:0x819550, server twin 0x849da0
    virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void SetGlobals(CGlobalVarsClient* pGlobals); // slot 11 (+0x58): client.dll:0x819bc0 (public Source 2 SDK ISource2Client name)
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22();
    virtual bool GetClientMapEntry(unsigned int nKey, ClientMapEntry_t* pOut); // slot 23 (+0xb8): client.dll:0x81e6e0 guess: name
    virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27();
    virtual IWorldSession* ReceivedServerInfo(const GameSessionConfiguration_t& config, IPrerequisiteRegistry* pRegistry); // slot 28 (+0xe0): client.dll:0x81b460
    virtual void v29();
    virtual int HudVidInit(); /* slot 30 (+0xf0) client.dll:0x81b920 */ virtual void HudUpdate(bool bActive); /* slot 31 (+0xf8) client.dll:0x81b940 */ virtual void HudReset(); /* slot 32 (+0x100) client.dll:0x81bb10; public SDK names (IBaseClientDLL) */ virtual void v33(); virtual void v34();
    virtual bool IN_IsKeyDown(int nSlot, const char* name, bool& isdown); // slot 35 (+0x118): client.dll:0x81bc20 (Source SDK name)
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void View_Fade(ScreenFade_t* pSF); // slot 40 (+0x140): client.dll:0x81c390 (Source SDK name)
    virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void GetEntitySoundToken(EntitySoundToken_t* pOut, int32_t nEntIndex); // slot 50 (+0x190): client.dll:0x81d2d0 guess: name
    virtual void SetupAudioState(AudioState_t* pState, CSplitScreenSlot nSlot); // slot 51 (+0x198): client.dll:0x81d370 guess: name (Source SDK CHLClient::SetupAudioState)
    virtual void v52();
    virtual int32_t IN_KeyEvent(CSplitScreenSlot nSlot, int32_t nDown, int32_t nKeyNum, const char* pszBinding); // slot 53 (+0x1a8): client.dll:0x81bdc0 (Source SDK name)
    virtual void v54();
    virtual void v55(); virtual void v56();
    virtual void NotifyClientSignon(int nState); // slot 57 (+0x1c8): client.dll:0x81d4f0 guess: name
    virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62(); virtual void v63(); virtual void v64();
    virtual void OnDemoHook(void* pArg, void** ppOut); // slot 65 (+0x208)

    bool TraceRay(const Ray_t& ray, const ClientTraceQuery& query, CGameTrace* result);
    bool TraceRayInternal(const Ray_t& ray, ClientTraceQuery& query, CGameTrace* result); // src: str - client.dll:0x70dda0 Physics/TraceRay (Client)

    static void DisconnectResetA();                                            // src: client.dll:0xbf9e60
    static void DisconnectResetB();                                            // src: client.dll:0xa89c30
    static void DisconnectContext(void* pCtx, int32_t nId);                    // src: client.dll:0xc22c00
    static void PopActiveSessionScope();                                       // src: client.dll:0xc22bb0
    static void FinishDisconnect();                                            // src: client.dll:0xc063b0
    static void InitSessionTarget(void* pTarget, void* pData);                 // src: client.dll:0xaa6f80
    static void PushActiveSessionScope(void** ppTarget, int nMode);            // src: client.dll:0xc22b70
    static void NotifySessionActivated(void* pTarget, void* pData, int nMode); // src: client.dll:0xa89cf0

    virtual void v66();
    virtual void UpdateAllEntityShadows();
    virtual void PushActiveSession(void* pTarget, void* pData);
    virtual void OnDemoStart(void* pArg, void** ppOut);
    virtual void Disconnect();
    virtual void ReleaseResourceHandle(void* pUnused, CResourceObject** ppObj, int32_t* pOutStatus);
    virtual void v72(); virtual void v73(); virtual void v74(); virtual void v75(); virtual void v76();
    virtual void OnKeyBindingChanged(ButtonCode_t buttonCode, const char* pchKeyName, const char* pchNewBinding); // slot 77 (+0x268): client.dll:0x81e4b0; str "keybind_changed"; guess: name
    virtual void AccumulateMouse(int nDeltaX, int nDeltaY); /* slot 78 (+0x270) client.dll:0x818b90 guess: name; adds to the two mouse sums 0x1158ab8, 0x1158abc */ virtual void v79(); virtual void v80(); virtual void v81(); virtual void v82();
    // Slots 83..87: the position data of one entity by its index. guess: names; the bodies prove the types
    virtual bool GetEntityOrigin(CEntityIndex nEntity, Vector& vecOrigin);                       // slot 83 (+0x298) client.dll:0x818e40
    virtual float GetEntityScale(CEntityIndex nEntity);                                          // slot 84 (+0x2a0) client.dll:0x818f10
    virtual void GetEntityAngles(CEntityIndex nEntity, QAngle& angles);                          // slot 85 (+0x2a8) client.dll:0x818f90
    virtual bool GetEntityBounds(CEntityIndex nEntity, Vector& vecMins, Vector& vecMaxs);        // slot 86 (+0x2b0) client.dll:0x819060
    virtual bool GetEntityAttachment(CEntityIndex nEntity, Vector& vecOrigin, const CUtlStringToken& nAttachment); // slot 87 (+0x2b8) client.dll:0x8191d0
    virtual void GetListenerVectors(CSplitScreenSlot nSlot, Vector* pA, Vector* pB); // slot 88 (+0x2c0) guess: name
    virtual void v89(); virtual void v90();
    virtual CHLTVViewSetup* GetPlayerViewSetup(CSplitScreenSlot nSlot); // slot 91 (+0x2d8) guess: name

    bool GetPlayerViewTransform(void* pUnused, CSplitScreenSlot nSlot, ClientViewTransform_t* pOut); // vtable slot 79: client.dll:0x81ed60 guess: name
    void OnClientDisconnect(int nReasonCode);                                                        // vtable slot 114: client.dll:0x81d5f0
    void OnRestoreGame(void* pRestore);                                                              // vtable slot 131: client.dll:0x81fd80 guess: name (dispatches IGameSystem slot 32)

    CSceneLightObject* CreateOrUpdateSceneObject(void* pOwner, void* pDesc, CSceneLightObject** ppObj);
    bool CheckInterval();

    // +0x08: the vtable of IFieldChangeLimitSpew
    int32_t m_nDisconnectId;     // +0x10
    int32_t m_nDisconnectAlign;  // +0x14
    void* m_pDisconnectCtx;      // +0x18
    void* m_pSessionState;       // +0x20
    int32_t m_nActiveScopeDepth; // +0x28
    void* m_pStreamEntitiesVtable;   // +0x30 (IStreamEntitiesFromFileCompletion base vtable, RTTI +0x30)
    void* m_pStreamEntitiesHead;     // +0x38 (zeroed in g_Source2Client init 0x046c00)
    void* m_pStreamEntitiesTail;     // +0x40 (zeroed in 0x046c00)
    void* m_pStreamEntitiesCurrent;  // +0x48 (zeroed in 0x046c00)
    void* m_pStreamEntitiesUserData; // +0x50
    void* m_pStreamEntitiesCallback; // +0x58 (zeroed in 0x046c00)
#ifdef SOURCE2_GAME_SESSION_CONFIGURATION_H
    GameSessionConfiguration_t m_GameSessionConfig; // +0x60 (client.dll:0x81b460, 0x046c00)
#endif
};
static_assert(offsetof(CSource2Client, m_nDisconnectId) == 0x10, "CSource2Client::m_nDisconnectId offset");
static_assert(offsetof(CSource2Client, m_pDisconnectCtx) == 0x18, "CSource2Client::m_pDisconnectCtx offset");
static_assert(offsetof(CSource2Client, m_nActiveScopeDepth) == 0x28, "CSource2Client::m_nActiveScopeDepth offset");
#ifdef SOURCE2_GAME_SESSION_CONFIGURATION_H
static_assert(offsetof(CSource2Client, m_GameSessionConfig) == 0x60, "CSource2Client::m_GameSessionConfig offset");
#endif

class C_EconWearable : public C_EconEntity {
public:
    void ResetWearableEffect(int nMode, bool bForce);                         // src: client.dll:0x8e14f0
    void BaseSetModel(WearableModelArg_t arg1, WearableModelArg_t arg2);      // src: client.dll:0x7d3890
    bool IsWearableRenderHidden();                                            // src: client.dll:0x8e0e40
    void BasePostRenderUpdate();                                              // src: client.dll:0x7c5f30
    void BaseReleaseModel();                                                  // src: client.dll:0x2615a0

    void OnSpawn(CEntityKeyValues* pKeyValues);                               // slot 7: client.dll:0x632710
    void SetupItemAttributes();                                               // src: client.dll:0x935df0 guess: name
    void BaseAnimatingOnSpawn(CEntityKeyValues* pKeyValues);                  // src: client.dll:0x5e5800 (C_BaseAnimating vtable slot 7)

    void OnDormantStateChanged(int nOldState, int nNewState) override; // slot 11: client.dll:0x8e0b20
    void Precache(struct CEntityPrecacheContext* pContext);                   // slot 5: client.dll:0x935760
    void ClientThink() override;                                              // slot 126: client.dll:0x936410
    void SetWearableModel(WearableModelArg_t arg1, WearableModelArg_t arg2);  // slot 205: client.dll:0x9358b0
    void OnShadowEffectChanged() override;                                    // slot 81: client.dll:0x936380
    bool ShouldDrawParticleSystems() override;                                // slot 274: client.dll:0x936460
    // slots 293..301 (vtable client.dll:0xeb9518 has 302 entries); names: public SDK econ_wearable.h
    virtual void v293();
    virtual void RemoveFrom(C_BaseEntity* pOwner, bool bDelete); // slot 294 (+0x930) client.dll:0x935a10 guess: name and parameter names
    virtual bool CanEquip(C_BaseEntity* pOwner);                 // slot 295 (+0x938) returns true
    virtual void Equip(C_BaseEntity* pOwner);                    // slot 296 (+0x940) client.dll:0x935bb0
    virtual void UnEquip(C_BaseEntity* pOwner);                  // slot 297 (+0x948) client.dll:0x632560
    virtual void v298(); virtual void v299(); virtual void v300(); virtual void v301();
    void OnWearableDataChanged(int nUpdateType);
    int32_t ReleaseWearableComponent();

    void RefreshParticleSystems();  // vtable slot 276: client.dll:0x935920 guess: name
    void Equip();                   // vtable slot 292: client.dll:0x935d20 guess: name (Source SDK CEconWearable::Equip)
    int32_t GetLoadoutSlot();       // vtable slot 299: client.dll:0x9361d0 guess: name
    void FollowOwner(C_BaseEntity* pOwner); // src: client.dll:0x261700 guess: name

    int32_t m_nWearableState;     // +0xbf0 guess: name (Equip 0x935d20 clears 32 bits)
    uint32_t m_nWearableReserved; // +0xbf4 (schema C_EconWearable size 0xbf8)
};
static_assert(sizeof(C_EconWearable) == 0xbf8, "C_EconWearable size");

