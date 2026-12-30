#pragma once
// The game system that owns one physics world per spawn group.
// src: RTTI .?AVCPhysicsGameSystem@@ and the map instance name
//      CUtlMap<unsigned int, CPhysicsGameSystem::PhysicsSpawnGroups_t, unsigned short, ...> (server.dll:0x416c40);
//      size 0x1a0 from its factory (server.dll:0x40fe20). guess: member names.

#include <stddef.h>
#include <stdint.h>

#include "world_group_id.h"
#include "entity_common.h"
#include "entityindex.h"
#include "mathlib/vector.h"
#include "resource_strong_handle.h"
#include "scene_node_handle.h"
#include "tier1_containers.h" // CUtlStringToken
#include "tier1/utlhashtable.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

class IVPhysics2World;
IVPhysics2World* GetFirstPhysicsWorld(); // guess: name; src: server.dll:0x3f81b0, client.dll:0x2b8770
struct ResourceBindingBase_t;
class InfoForResourceTypeCPhysAggregateData; // guess: name; the resource is "maps/%s/world_physics.vphys" (server.dll:0x3f6f38)

// The object that the second table holds for a spawn group, as far as the game system calls it. guess: every name here;
// it may be IVPhysics2World.
class IPhysicsSpawnGroupWorld;

class IPhysicsObjectBody;
class CResourceManifestPrerequisite;

// guess: name. Debug/world object associated with each PhysicsWorld_t (slot 1 called in GameShutdown server.dll:0x3f6da2).
class IPhysicsWorldAux {
public:
    virtual void AuxSlot0() = 0;
    virtual void Release() = 0; // slot 1 (+0x08) // src: guess - server.dll:0x3f6da2
};

// src: public Source SDK vphysics_interface.h
struct physrecreateparams_t {
    IPhysicsObjectBody* pOldObject;
    IPhysicsObjectBody* pNewObject;
};
struct physprerestoreparams_t {
    int recreatedObjectCount;
    physrecreateparams_t recreatedObjectList[1];
};

// The second base of CPhysicsGameSystem (RTTI name)
class IPhysicsWorldEventListener {
public:
    virtual void OnWorldFlagChanged(IPhysicsSpawnGroupWorld* pWorld, bool bFlag) = 0; // slot 0: server.dll:0x3fde10, guess: name
};

struct RnQueryAttr_t;
struct RnCollisionAttr_t;

// guess: names. Which collision groups of a world collide (intersection controller).
class IPhysicsCollisionGroups {
public:
    virtual void GroupsSlot0() = 0;
    virtual void SetCollisionGroupPair(int nCollisionGroup0, int nCollisionGroup1, bool bCollide) = 0; // slot 1 (+0x08) // src: guess - CPhysicsGameSystem::GameInit (server.dll:0x3f6baf)
    // slot 2 (+0x10): flags of the pair, bit 0 = the groups collide (client.dll:0x70dcb0)
    virtual uint32_t GetPairFlags(int nCollisionGroup0, int nCollisionGroup1) = 0;
    virtual void SetCollisionGroupFlags(int nCollisionGroup, uint32_t nFlags) = 0;         // slot 3 (+0x18) // src: guess
    virtual uint32_t GetCollisionGroupFlags(int nCollisionGroup) = 0;                      // slot 4 (+0x20) // src: guess
    virtual void RegisterCollisionLayer(const char* pszLayerName, uint64_t nMask) = 0;     // slot 5 (+0x28) // src: guess
    virtual uint64_t FindCollisionLayer(const char* pszLayerName) = 0;                     // slot 6 (+0x30) // src: guess
    virtual void SetLayerInteraction(uint64_t nLayer0, uint64_t nLayer1, bool bAllow) = 0; // slot 7 (+0x38) // src: guess
    virtual bool GetLayerInteraction(uint64_t nLayer0, uint64_t nLayer1) = 0;              // slot 8 (+0x40) // src: guess
    virtual void ResetCollisionRules() = 0;                                                // slot 9 (+0x48) // src: guess - CPhysicsGameSystem::GameWorldInit (server.dll:0x3f6b78)
    virtual void DumpStatus() = 0;                                                         // slot 10 (+0x50) // src: str "phys_dump_intersection_controller" (server.dll:0x3ff68c)
    virtual uint16_t ShouldCollide(const RnQueryAttr_t& queryAttr, const RnCollisionAttr_t& collisionAttr) = 0; // slot 11 (+0x58) // src: guess - server.dll:0x74fc06, client.dll:0x70da76
};

class IPhysicsSpawnGroupWorld {
public:
    virtual void WorldSlot0() = 0; virtual void WorldSlot1() = 0; virtual void WorldSlot2() = 0; virtual void WorldSlot3() = 0;
    virtual void WorldSlot4() = 0; virtual void WorldSlot5() = 0; virtual void WorldSlot6() = 0; virtual void WorldSlot7() = 0;
    virtual void WorldSlot8() = 0; virtual void WorldSlot9() = 0; virtual void WorldSlot10() = 0; virtual void WorldSlot11() = 0;
    virtual void WorldSlot12() = 0; virtual void WorldSlot13() = 0; virtual void WorldSlot14() = 0; virtual void WorldSlot15() = 0;
    // slot 16 (+0x80): server.dll:0xad7e8, client.dll:0x252317. guess: names
    virtual class IPhysAggregateInstance* CreateAggregate(const void* pAggregateData, const struct CTransform& transform, float flScale, uint32_t hOwner, int nMotionType) = 0;
    virtual void DestroyAggregate(class IPhysAggregateInstance* pAggregate) = 0; // slot 17 (+0x88): server.dll:0x787d07, guess: name
    virtual IPhysicsCollisionGroups* GetCollisionGroups() = 0; // slot 18 (+0x90): client.dll:0x70dc9a, guess: name
    virtual void WorldSlot19() = 0;
    virtual void WorldSlot20() = 0; virtual void WorldSlot21() = 0; virtual void WorldSlot22() = 0; virtual void WorldSlot23() = 0;
    virtual void SetGravity(const Vector& vecGravity) = 0; // slot 24 (+0xc0): server.dll:0x3f7e07
    virtual void WorldSlot25() = 0; virtual void WorldSlot26() = 0; virtual void WorldSlot27() = 0;
    virtual void WorldSlot28() = 0; virtual void WorldSlot29() = 0; virtual void WorldSlot30() = 0; virtual void WorldSlot31() = 0;
    virtual void WorldSlot32() = 0; virtual void WorldSlot33() = 0; virtual void WorldSlot34() = 0; virtual void WorldSlot35() = 0;
    virtual void DrawDebug(void* pDebugOverlay) = 0; // slot 36 (+0x120): server.dll:0x3fc358, guess: name
    virtual void VFunc_37(void* pArgument) = 0; // slot 37 (+0x128): server.dll:0x3fdf7f
    virtual void WorldSlot38() = 0; virtual void WorldSlot39() = 0; virtual void WorldSlot40() = 0; virtual void WorldSlot41() = 0;
    virtual void WorldSlot42() = 0; virtual void WorldSlot43() = 0; virtual void WorldSlot44() = 0; virtual void WorldSlot45() = 0;
    virtual void WorldSlot46() = 0; virtual void WorldSlot47() = 0;
    // slots 48, 49: called with the handles of two entities by the functions whose warnings name them PhysDisableEntityCollisions
    // (server.dll:0x8cdbcb) and PhysEnableEntityCollisions (0x8cdd6b); true when the pair changed. guess: names
    virtual bool DisableEntityCollisions(uint32_t hEntity0, uint32_t hEntity1) = 0;
    virtual bool EnableEntityCollisions(uint32_t hEntity0, uint32_t hEntity1) = 0;
    // slot 50 (+0x190): returns true when collisions between the two entity handles are disabled
    // (server.dll:0x790e5a, 0x790f9a; client.dll:0x79f054). guess: name
    virtual bool AreEntityCollisionsDisabled(uint32_t hEntity0, uint32_t hEntity1) = 0;
    virtual void WorldSlot51() = 0; virtual void WorldSlot52() = 0; virtual void WorldSlot53() = 0;
    virtual void WorldSlot54() = 0; virtual void WorldSlot55() = 0; virtual void WorldSlot56() = 0; virtual void WorldSlot57() = 0;
    virtual void WorldSlot58() = 0; virtual void WorldSlot59() = 0; virtual void WorldSlot60() = 0; virtual void WorldSlot61() = 0;
    
    virtual void SetEventListener(IPhysicsWorldEventListener* pListener) = 0; // slot 62 (+0x1f0): server.dll:0x3f7dd7
    virtual void WorldSlot63() = 0; virtual void WorldSlot64() = 0; virtual void WorldSlot65() = 0;
    virtual void WorldSlot66() = 0; virtual void WorldSlot67() = 0; virtual void WorldSlot68() = 0; virtual void WorldSlot69() = 0;
    virtual void WorldSlot70() = 0; virtual void WorldSlot71() = 0; virtual void WorldSlot72() = 0; virtual void WorldSlot73() = 0;
    virtual void WorldSlot74() = 0; virtual void WorldSlot75() = 0; virtual void WorldSlot76() = 0; virtual void WorldSlot77() = 0;
    virtual void WorldSlot78() = 0; virtual void WorldSlot79() = 0; virtual void WorldSlot80() = 0; virtual void WorldSlot81() = 0;
    virtual void WorldSlot82() = 0; virtual void WorldSlot83() = 0; virtual void WorldSlot84() = 0; virtual void WorldSlot85() = 0;
    virtual void WorldSlot86() = 0; virtual void WorldSlot87() = 0; virtual void WorldSlot88() = 0; virtual void WorldSlot89() = 0;
    virtual void WorldSlot90() = 0; virtual void WorldSlot91() = 0;
    virtual void VFunc_92(void* pObject) = 0; // slot 92 (+0x2e0): server.dll:0x4011c9
    virtual void WorldSlot93() = 0;
    virtual void DestroyCloth(class IModelStateSkeletonSource* pCloth) = 0; // slot 94, client.dll:0x7706e7 guess: name
    virtual void WorldSlot95() = 0; virtual void WorldSlot96() = 0;
    virtual void WorldSlot97() = 0; virtual void WorldSlot98() = 0; virtual void WorldSlot99() = 0; virtual void WorldSlot100() = 0;
    virtual void WorldSlot101() = 0; virtual void WorldSlot102() = 0; virtual void WorldSlot103() = 0; virtual void WorldSlot104() = 0;
    virtual void WorldSlot105() = 0; virtual void WorldSlot106() = 0; virtual void WorldSlot107() = 0; virtual void WorldSlot108() = 0;
    virtual void WorldSlot109() = 0; virtual void WorldSlot110() = 0; virtual void WorldSlot111() = 0; virtual void WorldSlot112() = 0;
    virtual void WorldSlot113() = 0; virtual void WorldSlot114() = 0; virtual void WorldSlot115() = 0;
    virtual void DestroyConstraint(void* pConstraint) = 0; // slot 116 (+0x3a0): server.dll:0x3eebab; name as in server_phys_constraint.h
    virtual void WorldSlot117() = 0; virtual void WorldSlot118() = 0;
    virtual void VFunc_119() = 0; // slot 119 (+0x3b8): server.dll:0x3fa00e
    virtual void VFunc_120() = 0; // slot 120 (+0x3c0): server.dll:0x3fa14e
    virtual void WorldSlot121() = 0; virtual void WorldSlot122() = 0; virtual void WorldSlot123() = 0; virtual void WorldSlot124() = 0;
    virtual void WorldSlot125() = 0; virtual void WorldSlot126() = 0; virtual void WorldSlot127() = 0; virtual void WorldSlot128() = 0;
    virtual void WorldSlot129() = 0; virtual void WorldSlot130() = 0; virtual void WorldSlot131() = 0; virtual void WorldSlot132() = 0;
    virtual void WorldSlot133() = 0; virtual void WorldSlot134() = 0; virtual void WorldSlot135() = 0; virtual void WorldSlot136() = 0;
    virtual void WorldSlot137() = 0; virtual void WorldSlot138() = 0; virtual void WorldSlot139() = 0; virtual void WorldSlot140() = 0;
    virtual void WorldSlot141() = 0; virtual void WorldSlot142() = 0; virtual void WorldSlot143() = 0; virtual void WorldSlot144() = 0;
    virtual void WorldSlot145() = 0; virtual void WorldSlot146() = 0; virtual void WorldSlot147() = 0; virtual void WorldSlot148() = 0;
    virtual void WorldSlot149() = 0; virtual void WorldSlot150() = 0; virtual void WorldSlot151() = 0; virtual void WorldSlot152() = 0;
    virtual void WorldSlot153() = 0; virtual void WorldSlot154() = 0; virtual void WorldSlot155() = 0; virtual void WorldSlot156() = 0;
    virtual void WorldSlot157() = 0; virtual void WorldSlot158() = 0; virtual void WorldSlot159() = 0; virtual void WorldSlot160() = 0;
    virtual void WorldSlot161() = 0; virtual void WorldSlot162() = 0; virtual void WorldSlot163() = 0; virtual void WorldSlot164() = 0;
    virtual void WorldSlot165() = 0; virtual void WorldSlot166() = 0; virtual void WorldSlot167() = 0; virtual void WorldSlot168() = 0;
    virtual void WorldSlot169() = 0; virtual void WorldSlot170() = 0; virtual void WorldSlot171() = 0; virtual void WorldSlot172() = 0;
    virtual void WorldSlot173() = 0; virtual void WorldSlot174() = 0; virtual void WorldSlot175() = 0; virtual void WorldSlot176() = 0;
    virtual void WorldSlot177() = 0; virtual void WorldSlot178() = 0; virtual void WorldSlot179() = 0; virtual void WorldSlot180() = 0;
    virtual void WorldSlot181() = 0;
    virtual void SetDebugName(const char* pszName) = 0; // slot 182 (+0x5b0): server.dll:0x3f7e2a ("SV GameInit", "SV")
    virtual void WorldSlot183() = 0; virtual void WorldSlot184() = 0; virtual void WorldSlot185() = 0; virtual void WorldSlot186() = 0;
    virtual void WorldSlot187() = 0; virtual void WorldSlot188() = 0; virtual void WorldSlot189() = 0; virtual void WorldSlot190() = 0;
    virtual void WorldSlot191() = 0; virtual void WorldSlot192() = 0; virtual void WorldSlot193() = 0; virtual void WorldSlot194() = 0;
    virtual void WorldSlot195() = 0; virtual void WorldSlot196() = 0; virtual void WorldSlot197() = 0; virtual void WorldSlot198() = 0;
    virtual void WorldSlot199() = 0; virtual void WorldSlot200() = 0; virtual void WorldSlot201() = 0; virtual void WorldSlot202() = 0;
    virtual void WorldSlot203() = 0; virtual void WorldSlot204() = 0; virtual void WorldSlot205() = 0; virtual void WorldSlot206() = 0;
    virtual void WorldSlot207() = 0; virtual void WorldSlot208() = 0; virtual void WorldSlot209() = 0;
    virtual void PreRestore(const physprerestoreparams_t& params) = 0; // slot 210 (+0x690): server.dll:0x8c95c1; guess: name after the public SDK IPhysicsEnvironment
    virtual void WorldSlot211() = 0;
    virtual void PostRestore() = 0; // slot 212 (+0x6a0): server.dll:0x8c9b9f; guess: name after the public SDK IPhysicsEnvironment
};

// Sum of the clock cycles spent in one step and the number of calls. guess: names
struct PhysicsStepCounter_t {
    void AddCall(uint64_t nCycles) {
        m_nCycles += nCycles;
        ++m_nCalls;
    }

    uint64_t m_nCycles;
    uint64_t m_nCalls;
};

struct PhysicsStepTimes_t {
    uint8_t m_Opaque0[0x1d0];             // +0x00..+0x1d0 // RULE-EXCEPTION: filler-member, counters that no recorded function reads
    PhysicsStepCounter_t m_FinishStep;    // +0x1d0
    PhysicsStepCounter_t m_Step;          // +0x1e0
};

// The two spawn group events that the game system reads. guess: struct and member names
struct EventPreSpawnGroupLoad_t {
    CUtlString m_sSpawnGroupName; // +0x00
    CUtlString m_sLandmarkName;   // +0x08 a spawn group with one is ignored here
    uint32_t m_nUnreferenced10;      // +0x10
    uint32_t m_hSpawnGroup;          // +0x14 SpawnGroupHandle_t
};

struct EventPostSpawnGroupUnload_t {
    CUtlString m_sSpawnGroupName; // +0x00
    CUtlString m_sLandmarkName;   // +0x08
    uint32_t m_hSpawnGroup;          // +0x10 SpawnGroupHandle_t
};

// src: public Source SDK game/server/physics.cpp physicssound::impactsound_t; layout from server.dll:0x3fa590
struct impactsound_t {
    CHandle<class CBaseEntity> hGameData; // +0x00
    CEntityIndex entityIndex{-1};   // +0x04
    float volume;                 // +0x08
    float impactSpeed;            // +0x0c
    CUtlStringToken surfaceProps;    // +0x10
    CUtlStringToken surfacePropsHit; // +0x14
    Vector origin;                // +0x18
};
static_assert(sizeof(impactsound_t) == 0x24, "impactsound_t size");

class CPhysicsGameSystem : public IGameSystem, public IPhysicsWorldEventListener { // bases: RTTI (server.dll:0xe36870)
public:
    // Type name: RTTI .?AUPhysicsWorld_t@CPhysicsGameSystem@@ (vftable server.dll:0xe36eb8). guess: member names
    struct PhysicsWorld_t {
        PhysicsWorld_t() : m_pWorld(nullptr), m_pUnk10(nullptr), m_bFlag18(false) {}
        explicit PhysicsWorld_t(IPhysicsSpawnGroupWorld* pWorld) : m_pWorld(pWorld), m_pUnk10(nullptr), m_bFlag18(false) {}
        PhysicsWorld_t(const PhysicsWorld_t& other) : m_pWorld(other.m_pWorld), m_pUnk10(other.m_pUnk10), m_bFlag18(other.m_bFlag18) {}
        virtual ~PhysicsWorld_t() {}

        IPhysicsSpawnGroupWorld* m_pWorld; // +0x08
        IPhysicsWorldAux* m_pUnk10;        // +0x10
        bool m_bFlag18;                    // +0x18 last value of OnWorldFlagChanged
    };
    static_assert(sizeof(PhysicsWorld_t) == 0x20, "CPhysicsGameSystem::PhysicsWorld_t size");

    // The instance name in server.dll:0x417440 gives the key type.
    class CPhysicsWorldMap : public CUtlMap<CUtlStringToken, PhysicsWorld_t> {
    public:
        typedef bool (*TokenLessFunc_t)(const CUtlStringToken&, const CUtlStringToken&);
        CPhysicsWorldMap(TokenLessFunc_t pfnLess) : CUtlMap<CUtlStringToken, PhysicsWorld_t>(pfnLess) {}

        IndexType_t InsertWithDupes(const CUtlStringToken& key, const PhysicsWorld_t& insert) // public SDK CUtlMap method
        {
            Node_t node;
            node.key = key;
            node.elem = insert;
            return m_Tree.InsertAllowDuplicates(node);
        }
    };

    CPhysicsGameSystem(); // server.dll:0x3f5fe0, client.dll:0x2b6550

    // Overrides of IGameSystem; each logs its own name ("%s:  CPhysicsGameSystem::GameActivate\n")
    void GameInit(const EventGameInit_t& event) override;                         // slot 3, server.dll:0x3f67d0
    void GameShutdown(const EventGameShutdown_t& event) override;                 // slot 4, server.dll:0x3f6bf0
    void GameActivate(const EventGameActivate_t& event) override;                 // slot 8, server.dll:0x3f79e0, client.dll:0x2b7ed0
    void PreSpawnGroupLoad(const EventPreSpawnGroupLoad_t& event) override;       // slot 14, server.dll:0x3f7730, client.dll:0x2b7c20
    void PostSpawnGroupUnload(const EventPostSpawnGroupUnload_t& event) override; // slot 17, server.dll:0x3f78b0, client.dll:0x2b7da0

    // guess: names
    void NotifySlot119(const uint32_t* pSpawnGroup); // server.dll:0x3f9f50, null: every spawn group
    // public Source SDK game/server/physics.cpp physicssound::AddImpactSound, here a member that owns the list
    void AddImpactSound(void* pGameData, CEntityIndex entityIndex, class IPhysicsObjectBody* pObject, CUtlStringToken surfaceProps,
                        CUtlStringToken surfacePropsHit, float volume, float impactSpeed); // server.dll:0x3fa590
    void NotifySlot120(const uint32_t* pSpawnGroup); // server.dll:0x3fa090, null: every spawn group
    void FlushSlot37(void* pArgument);               // server.dll:0x3fdf00
    void StepWorlds(void* pArgument); // server.dll:0x3fc1c0
    void FinishStepWorlds();          // server.dll:0x3fc3b0
    PhysicsWorld_t* CreateSpawnGroupWorld(CUtlStringToken hSpawnGroup, const char* pszName); // server.dll:0x3f7d80, client.dll:0x2b8340

    // guess: name. The world of a spawn group and world group, made on first use
    PhysicsWorld_t* GetWorld(WorldGroupId_t worldGroupId, uint32_t hSpawnGroup); // server.dll:0x3f7e90, client.dll:0x2b8450

    void RemoveHierarchyConstraint(class CSkeletonInstance* pSkeleton); // server.dll:0x3fcdf0 guess: name
    void AddUpdater(class CSkeletonInstance* pSkeleton); // server.dll:0x3fcc40 guess: name
    // Expanded in server.dll:0x7877c0 and client.dll:0x76a8c0, a function of its own in the Linux client (0x9ea1d0). guess: name
    void InstallUpdater(class CSkeletonInstance* pSkeleton, class IPhysAggregateInstance* pAggregate);
    void RemoveUpdater(class CSkeletonInstance* pSkeleton) { m_vecUpdaters.FindAndFastRemove(pSkeleton); } // expanded in server.dll:0x787bf0 guess: name
    void QueueScaledNode(const CGameSceneNodeHandle& hNode) { m_vecScaledNodes.AddToTail(hNode); } // guess: name; expanded in server.dll:0x78c1e0
    void MoveHierarchyConstraint(class CSkeletonInstance* pSkeleton, bool bTeleport); // server.dll:0x3fd660 guess: name and the second parameter
    void LogUpdater(const char* pszAction, const class CSkeletonInstance* pSkeleton); // server.dll:0x3fe120 guess: name

    void CreateSpawnGroupPhysics(uint32_t hSpawnGroup);  // server.dll:0x3f6e10 guess: name
    void DestroySpawnGroupPhysics(uint32_t hSpawnGroup); // server.dll:0x3f7370 guess: name

    void OnWorldFlagChanged(IPhysicsSpawnGroupWorld* pWorld, bool bFlag) override; // server.dll:0x3fde10, client.dll:0x2bebe0

    void RemoveClothUpdater(CSkeletonInstance* pOwner) // src: guess - client.dll:0x7705ab
    {
        m_vecClothUpdaters.FindAndFastRemove(pOwner);
    }

    PhysicsWorld_t* FindSpawnGroupWorld(const CUtlStringToken& hSpawnGroup) // guess: name; expanded in server.dll:0x3f9f50, 0x4010f0
    {
        int i = m_mapSpawnGroupWorlds.FindKey(hSpawnGroup);
        if (i == m_mapSpawnGroupWorlds.InvalidIndex())
            return nullptr;
        return &m_mapSpawnGroupWorlds[i];
    }

    struct alignas(16) PhysicsSpawnGroups_t {
        CStrongHandle<InfoForResourceTypeCPhysAggregateData> m_hWorldModel; // +0x00; released with the map: server.dll:0x4146b0, client.dll:0x2d7920
        IVPhysics2World* m_pWorld;            // +0x08
        bool m_bFlag;                         // +0x10
        void* m_pExtra;                       // +0x18
        alignas(16) float m_Transform[8];     // +0x20
    };
    static_assert(sizeof(PhysicsSpawnGroups_t) == 0x40, "CPhysicsGameSystem::PhysicsSpawnGroups_t size");

    friend IVPhysics2World* GetFirstPhysicsWorld();

private:
    uint64_t m_nReserved18;                                   // +0x18
    CUtlMap<uint32_t, PhysicsSpawnGroups_t> m_mapSpawnGroups; // +0x20
    uint64_t m_nUnk48;                                        // +0x48 not read yet
#ifdef CLIENT_DLL
    // The client's class is 0x18 bytes longer from here on (all offsets below + 0x18): client.dll:0x2c19d0, 0x2ba850, 0x2bd0b0.
    CUtlVector<void*> m_vecUnk50;                             // +0x50..+0x68, client.dll only, guess: element type
#endif
    CPhysicsWorldMap m_mapSpawnGroupWorlds;                     // +0x50 (client.dll: +0x68) 0x30-byte nodes
    // guess: names, from the material names in GameActivate (server.dll:0x3f79e0, client.dll:0x2b7ed0)
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hWireframeMaterial;        // +0x78 "materials/physics/wireframe_basic.vmat"
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hWireframeHiddenMaterial;  // +0x80 "materials/physics/wireframe_hidden.vmat"
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hFlatMaterial;             // +0x88 "materials/physics/flat_basic.vmat"
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hWireframeNoDepthMaterial; // +0x90 "materials/tools/show_collision_geometry_wire_nodepth.vmat"
    int32_t m_nUnk98;                                         // +0x98 not read yet
    CUtlVector<CGameSceneNodeHandle> m_vecScaledNodes;        // +0xa0 guess: name; server.dll:0x78c4a4 appends (0x411950)
    CResourceManifestPrerequisite* m_pUnkB8;                  // +0xb8 src: RTTI CResourceManifestPrerequisite (server.dll:0x3f698e)
    void* m_pUnkC0;                                           // +0xc0 not read yet
    int m_nSubSteps;                                          // +0xc8 guess: name
    float m_flTimeStep;                                       // +0xcc guess: name
    // guess: names. The constraint that server.dll:0x3fcdf0 destroys together with the entry of its skeleton
    CUtlHashtable<CSkeletonInstance*, void*> m_mapHierarchyConstraints; // +0xd0
    CUtlVector<CSkeletonInstance*> m_vecUpdaters;             // +0xf0 server.dll:0x3fcc40 appends here
    CUtlVector<CSkeletonInstance*> m_vecHierarchyUpdaters;    // +0x108
    CUtlVector<CSkeletonInstance*> m_vecClothUpdaters;        // +0x120 (client +0x138) guess: name
    CUtlVector<impactsound_t> m_impactSounds;                 // +0x138 impact sounds of this frame; public SDK soundlist_t::impactSounds
    CUtlVector<void*> m_vecUnk150;                            // +0x150
    CUtlVector<void*> m_vecUnk168;                            // +0x168
    void* m_pUnk180;                                          // +0x180 not read yet
    PhysicsStepTimes_t* m_pStepTimes;                         // +0x188
    uint8_t m_bFlushPending : 1;                              // +0x190 bit 0
};

extern CPhysicsGameSystem* g_pPhysicsGameSystem; // src: server.dll:0x125e688, client.dll:0x1131fc8
