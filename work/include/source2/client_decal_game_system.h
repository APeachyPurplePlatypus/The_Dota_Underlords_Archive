#pragma once
// src: RTTI .?AVCDecalGameSystem@@ (vtable client.dll:0xe86430, second base CUtlSlot at +0x10), constructor client.dll:0x83d1e0,
//      str "CDecalGameSystem::LoopInit" (0x83db60, slot 3) and the console command names of the constructor.

#include <stddef.h>
#include <stdint.h>

#include "concommand_member_accessor.h"
#include "entity_common.h" // CAutoGameSystem
#include "tier1/utldelegate.h"
#include "tier1/utlhash.h"
#include "tier1/utlintrusivelist.h"
#include "tier1/utlrbtree.h"
#include "tier1/utlsignalslot.h"
#include "tier1/utlsymbollarge.h"
#include "tier1/utlvector.h"

#include "interfaces/irenderdevice.h"
#include "resource_manifest_prerequisite.h"

class CDecalGameSystemDebugVisualizer;
class CDecalInfo;
class CSceneObject;
class CSkeletonInstance;
class PlaceDecalEvent_t;
class CMsgClearDecalsForSkeletonInstanceEvent;
class CMsgClearEntityDecalsEvent;
class CMsgClearWorldDecalsEvent;

typedef CUtlIntrusiveDListWithTailPtr<CDecalInfo> CDecalList;

// The decals of one skeleton instance, an element of the two hash tables. guess: names
struct SkeletonInstanceDecals_t {
    SkeletonInstanceDecals_t() : m_nEntityHandleIndex(0xffffffff) {} // client.dll:0x855088, the invalid handle
    SkeletonInstanceDecals_t(uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash) {
        m_nEntityHandleIndex = nEntityHandleIndex;
        m_nSkeletonInstanceHash = nSkeletonInstanceHash;
    }

    uint32_t m_nEntityHandleIndex;    // +0x00 client.dll:0x83edb7
    uint32_t m_nSkeletonInstanceHash; // +0x04 client.dll:0x83edb3
    CDecalList m_Decals;              // +0x08
    void* m_pUnused18;                // +0x18 not set by the key constructor (client.dll:0x842580), use not known
};
static_assert(sizeof(SkeletonInstanceDecals_t) == 0x20, "SkeletonInstanceDecals_t size");
typedef CUtlHash<SkeletonInstanceDecals_t> CSkeletonInstanceDecalHash;

// The settings of one decal material. The names are the keys that client.dll:0x83f630 reads for them, the defaults are client.dll:0x83fe86.
struct DecalMaterialInfo_t {
    DecalMaterialInfo_t() {
        m_flWidth = 64.0f;
        m_flHeight = 64.0f;
        m_flDepth = 16.0f;
        m_flScale = 1.0f;
        m_flScaleVariation = 0.25f;
        m_flStartFadeTime = 10.0f;
        m_flFadeDuration = 3.0f;
    }

    float m_flWidth;             // +0x00 guess: name; from the texture sheet
    float m_flHeight;            // +0x04 guess: name
    float m_flDepth;             // +0x08 "decalDepth"
    float m_flScale;             // +0x0c "decalScale"
    float m_flScaleVariation;    // +0x10 "decalScaleVariation"
    float m_flStartFadeTime;     // +0x14 "decalStartFadeTime"
    float m_flFadeDuration;      // +0x18 "decalFadeDuration"
    float m_flAnimationScale;    // +0x1c "animationScale"
    float m_flAnimationLifeSpan; // +0x20 "animationLifeSpan"
    CUtlSymbolLarge m_Name;      // +0x28
};
static_assert(sizeof(DecalMaterialInfo_t) == 0x30, "DecalMaterialInfo_t size");

// The index of a decal material by the token of its name (client.dll:0x83ff7c). guess: names
struct DecalMaterialIndex_t {
    DecalMaterialIndex_t() {}
    DecalMaterialIndex_t(CUtlStringToken name, int nIndex) : m_Name(name), m_nIndex(nIndex) {}

    CUtlStringToken m_Name; // +0x00 cleared by the default constructor (client.dll:0x201438), the hash of client.dll:0x83fc72
    int m_nIndex;           // +0x04
};
typedef CUtlHash<DecalMaterialIndex_t> CDecalMaterialIndexHash;

// Which of the three vertex buffers holds a decal (client.dll:0x8422a5). guess: names
enum DecalVertexBufferType_t {
    DECAL_VB_WORLD = 0,
    DECAL_VB_ENTITY = 1,
    DECAL_VB_TRANSLUCENT = 2,
    DECAL_VB_COUNT = 3,
};

class CDecalGameSystem : public CAutoGameSystem, public CUtlSlot {
public:
    CDecalGameSystem(); // client.dll:0x83d1e0

    uint64_t m_nReserved48;                               // +0x048 not set by the constructor
    CConCommandMemberAccessor<CDecalGameSystem> m_DebugCommand;            // +0x050 "cl_decal_debug"
    CConCommandMemberAccessor<CDecalGameSystem> m_ShootCommand;            // +0x0e8 "cl_decal_shoot"
    CConCommandMemberAccessor<CDecalGameSystem> m_ClearAllCommand;         // +0x180 "r_cleardecals"
    CConCommandMemberAccessor<CDecalGameSystem> m_ClearWorldCommand;       // +0x218 "cl_decal_clear_world"
    CConCommandMemberAccessor<CDecalGameSystem> m_ClearAllEntitiesCommand; // +0x2b0 "cl_decal_clear_all_entities"
    CConCommandMemberAccessor<CDecalGameSystem> m_PrintInfoCommand;        // +0x348 "r_printdecalinfo"
    CUtlSymbolTableLarge m_DecalMaterialNames;                    // +0x3e0 guess: name; client.dll:0x83ff4d
    CUtlVector<DecalMaterialInfo_t> m_DecalMaterials;                // +0x460 guess: name; client.dll:0x83fd83
    CDecalMaterialIndexHash m_DecalMaterialIndices;                  // +0x478 guess: name; client.dll:0x83ff7c
    CDecalList m_WorldDecals;                             // +0x4a8 guess: name; "cl_decal_clear_world" clears it (client.dll:0x842bf0)
    uint64_t m_nReserved4b8;                              // +0x4b8
    CSkeletonInstanceDecalHash m_UnskinnedDecals;         // +0x4c0 guess: name; decals with boneindex < 0 (client.dll:0x83ed99)
    CSkeletonInstanceDecalHash m_BoneDecals;              // +0x4f0 guess: name; the ones with a bone (client.dll:0x83ede8)
    CUtlVector<CDecalInfo*> m_VBSlots[DECAL_VB_COUNT];    // +0x520 guess: name; the owner of each CDecalInfo::m_nVBSlot
    int m_nVBSearchStart[DECAL_VB_COUNT];                 // +0x568 guess: name; set to 0 with the slots (client.dll:0x841c83)
    RenderVertexBuffer_t* m_pVertexBuffers[DECAL_VB_COUNT]; // +0x578 client.dll:0x83e007
    RenderIndexBuffer_t* m_pIndexBuffer;                  // +0x590 client.dll:0x83e047
    CSceneObject* m_pSceneObjects[DECAL_VB_COUNT];        // +0x598 client.dll:0x83e027
    CDecalGameSystemDebugVisualizer* m_pDebugVisualizer;  // +0x5b0 src: client.dll:0x842710
    CResourceManifestPrerequisite* m_pManifest;           // +0x5b8 client.dll:0x83dbcb
    CUtlVector<int> m_DecalMaterialMapping;               // +0x5c0 guess: name; index by decalmaterialindex, client.dll:0x840137
    float m_flDefaultTextureScale;                        // +0x5d8 guess: name from the key "Hammer/DefaultTextureScale", client.dll:0x83d69e
    int m_nVBSlotsUsed[DECAL_VB_COUNT];                   // +0x5dc guess: name; one less for each freed slot (client.dll:0x8422d3)
    bool m_bLoadedMappings;                               // +0x5e8 guess: name; client.dll:0x83ec9a
    CUtlRBTree<int> m_WarnedDecals;                       // +0x5f0 guess: name; a set of int, looked up before a warning (client.dll:0x840941)

    // Slots of IGameSystem in this build: 3 (LoopInit), 4, 8 and 11. guess: the names of the last two, the pair of LoopInit / LoopShutdown;
    // public SDK order has GameActivate and GameDeactivate at 8 and 11, entity_common.h has other names there.
    void LoopInit(const EventGameInit_t& msg); // src: client.dll:0x83db60, str "CDecalGameSystem::LoopInit"
    void LoopShutdown();   // src: client.dll:0x83dcf0
    void LoopActivate();   // src: client.dll:0x83dd20
    void LoopDeactivate(); // src: client.dll:0x83de70

    // The four handlers of the game event system. guess: names from the message types
    bool OnPlaceDecal(const PlaceDecalEvent_t& msg);                                                 // client.dll:0x83ec90
    bool OnClearDecalsForSkeletonInstance(const CMsgClearDecalsForSkeletonInstanceEvent& msg);       // client.dll:0x83ee20
    bool OnClearWorldDecals(const CMsgClearWorldDecalsEvent& msg);                                   // client.dll:0x83ee40
    bool OnClearEntityDecals(const CMsgClearEntityDecalsEvent& msg);                                 // client.dll:0x83ee60

    int FindDecalMaterial(CUtlStringToken name) const; // -1 without an entry; expanded in client.dll:0x83fc30 guess: name
    // guess: name; client.dll:0x83fc30
    void AddDecalMaterial(const char* pszName, float flWidth, float flHeight, float flDepth, float flScale, float flScaleVariation,
                          float flStartFadeTime, float flFadeDuration, float flAnimationScale, float flAnimationLifeSpan);

    // The entity's skeleton whose name has this hash, the first one for 0. guess: name
    CSkeletonInstance* FindSkeletonInstance(uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash) const; // client.dll:0x8411c0

    // The new decal is not in a list yet; null when it cannot be placed. bWorld is true for a decal without an entity. guess: names
    CDecalInfo* CreateDecal(const PlaceDecalEvent_t& decalEvent, float flPlaceTime, bool bWorld);    // client.dll:0x83ffb0
    // guess: name; the link drops `this`, which is not read
    SkeletonInstanceDecals_t& FindOrAddSkeletonInstanceDecals(uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash,
                                                              CSkeletonInstanceDecalHash& hash);     // client.dll:0x83f420

    // Fills m_DecalMaterialMapping: the material of each decal index of the decal emitter system. guess: name
    void SetDecalMappings(const CUtlVector<CUtlString>& decalNames, const CUtlVector<int>& decalIndices); // client.dll:0x83e8e0

    void SetMaxDecals(int nMaxDecals);                                                               // client.dll:0x841ab0 guess: name
    void CreateRenderObjects(int nMaxDecals);                                                        // client.dll:0x8416d0 guess: name
    void BuildAtlasLayout(HRenderTexture hTexture);                                                  // client.dll:0x83f630 guess: name

    // guess: names. A decal is removed when one of its flags is in nFlagsToClear.
    void ClearDecals(CDecalList& decals, uint32_t nFlagsToClear);                                    // client.dll:0x842200
    void ClearUnskinnedDecals(uint32_t nFlagsToClear);                                               // client.dll:0x842320
    void ClearBoneDecals(uint32_t nFlagsToClear);                                                    // client.dll:0x842430
    void RemoveUnskinnedDecal(CDecalInfo* pDecal);                                                   // client.dll:0x841cd0
    void RemoveBoneDecal(CDecalInfo* pDecal);                                                        // client.dll:0x841e80
    void AssignVBSlot(CDecalInfo* pDecal, DecalVertexBufferType_t nType);                            // client.dll:0x842030, evicts the oldest decal when full
    void ClearDecalsForSkeletonInstance(uint32_t nEntityHandleIndex, uint32_t nSkeletonInstanceHash,
                                        uint32_t nFlagsToClear);                                     // client.dll:0x842540

    // console commands
    void ClearAllDecalsCommand(const CCommandContext& context, const CCommand& args);                // "r_cleardecals", client.dll:0x842bb0
    void ClearAllEntityDecalsCommand(const CCommandContext& context, const CCommand& args);          // "cl_decal_clear_all_entities", client.dll:0x842c10
    void ShootDecalCommand(const CCommandContext& context, const CCommand& args);                    // "cl_decal_shoot", client.dll:0x8428c0
    void ClearWorldDecalsCommand(const CCommandContext& context, const CCommand& args);              // "cl_decal_clear_world", client.dll:0x842bf0
    void PrintDecalInfoCommand(const CCommandContext& context, const CCommand& args);                // "r_printdecalinfo", client.dll:0x843070
    void ShowDebugVisualizer(bool bShow); // src: client.dll:0x842710 guess: name
    void OnDebugVisualizerCommand(const CCommandContext& context, const CCommand& args);             // "cl_decal_debug", client.dll:0x842810 guess: name

private:
    // expanded in client.dll:0x841cd0, 0x841e80, 0x842030 and 0x842200. guess: name
    void FreeVBSlot(CDecalInfo* pDecal);

    // expanded in client.dll:0x83de70 and 0x841ab0
    void DestroyRenderObjects();
};
static_assert(offsetof(CDecalGameSystem, m_WorldDecals) == 0x4a8, "CDecalGameSystem::m_WorldDecals");
static_assert(offsetof(CDecalGameSystem, m_pManifest) == 0x5b8, "CDecalGameSystem::m_pManifest");
static_assert(offsetof(CDecalGameSystem, m_nVBSlotsUsed) == 0x5dc, "CDecalGameSystem::m_nVBSlotsUsed");
static_assert(sizeof(CDecalGameSystem) == 0x618, "CDecalGameSystem size");

extern CDecalGameSystem* g_pDecalGameSystem; // src: client.dll:0x11422d0 guess: name
