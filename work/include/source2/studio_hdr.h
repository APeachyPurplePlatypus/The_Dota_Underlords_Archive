#pragma once
// CStudioHdr with the sequence group it reads (the callers' view without members is in navlib_p20.h: do not include both)
// src: server.dll:0xba03e0 (pSeqdesc), 0xb9f220 (IsValidSequence), 0xb9cf80 (Studio_SetPoseParameter); public Source SDK
//      2013 public/studio.h (CStudioHdr, mstudioposeparamdesc_t)
#include "kv3_transfer_load_context.h"
#include "studio_sequence.h"
#include "tier1_containers.h" // CUtlSymbolLarge
#include "tier1/utlhashdict.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

struct mstudioposeparamdesc_t { // SDK name; the name and flags of the SDK record are not in these 24 bytes
    float start;               // +0x00
    float end;                 // +0x04
    float loop;                // +0x08
    uint32_t m_nUnreferenced0c; // guess: use not known
    uint64_t m_nUnreferenced10; // guess: use not known
};
static_assert(sizeof(mstudioposeparamdesc_t) == 0x18, "mstudioposeparamdesc_t size");

// guess: name. The object at CStudioHdr+0x330 with the sequences and pose parameters of the model.
class IStudioSequenceGroup {
public:
    virtual void Unk_00(); virtual void Unk_01(); virtual void Unk_02(); virtual void Unk_03();
    virtual void Unk_04(); virtual void Unk_05(); virtual void Unk_06();
    virtual CUtlSymbolLarge GetName() const;                    // slot 7 (+0x38) guess: name
    virtual void Unk_08(); virtual void Unk_09();
    virtual const CUtlHashDict<short>& GetSequenceNames() const; // slot 10 (+0x50) guess: name
    virtual void Unk_11();
    virtual const CUtlVector<ISequence*>& GetSequences() const; // slot 12 (+0x60) guess: name

    uint64_t m_Unreferenced08[24];                      // +0x08 not reached by the code here
    CUtlVector<mstudioposeparamdesc_t> m_PoseParameters; // +0xc8 guess: name
    CUtlHashDict<short> m_PoseParameterNames;            // +0xe0 guess: name
};
static_assert(offsetof(IStudioSequenceGroup, m_PoseParameters) == 0xc8, "m_PoseParameters offset");

class CEmptySequence : public IVSSequence {}; // RTTI name
extern CEmptySequence g_EmptySequence;        // src: server.dll:0x1135c38, client.dll:0x104b930

class CActivityToSequenceMapping;

struct CHitBoxSet; // schema class: m_name +0x00, m_nNameHash +0x08, m_HitBoxes +0x10
// guess: name. A hit box set and the index of the mesh it belongs to (server.dll:0xb9e5c3, 0xb9e5cb)
struct HitBoxSetOfMesh_t {
    const CHitBoxSet* m_pHitBoxSet; // +0x00
    int m_nMesh;                    // +0x08
};
static_assert(sizeof(HitBoxSetOfMesh_t) == 0x10, "HitBoxSetOfMesh_t size");

class CStudioHdr {
public:
    bool SequencesAvailable() const { return m_pSequenceGroup != nullptr; } // SDK name
    int GetNumSeq() const { return m_pSequenceGroup->GetSequences().Count(); } // SDK name
    bool IsValidSequence(HSequence hSequence) const;                         // src: server.dll:0xb9f220
    const char* pszName() const;                                             // SDK name. src: server.dll:0x734ec0
    CUtlSymbolLarge GetSequenceGroupName() const;                            // src: server.dll:0xb9d630 guess: name; null without sequences
    HSequence GetFirstSequence() const;                                      // src: server.dll:0xb9d5e0 guess: name; -1 without sequences
    HSequence GetNextSequence(HSequence hSequence) const;                    // src: client.dll:0xaee4c0 guess: name; -1 after the last one
    ISequence* pSeqdesc(HSequence hSequence) const;                          // src: server.dll:0xba03e0
    ISequence* GetSequenceOrFirst(HSequence hSequence) const;                // guess: name; inline in studio_hdr_sequences.cpp

    int GetNumPoseParameters() const; // SDK name. src: server.dll:0xb9ec70
    const mstudioposeparamdesc_t& pPoseParameter(int i) const; // SDK name. src: server.dll:0xba03b0

    HSequence LookupSequence(const char* pszName) const;     // SDK name (animation.cpp). src: server.dll:0xb9f420
    int LookupPoseParameter(const char* pszName) const;      // SDK name (animation.cpp). src: server.dll:0xb9f300
    int FindBodygroupByName(const char* pszName) const;      // SDK name (animation.cpp). src: server.dll:0xb9dfa0
    // src: server.dll:0x7877c0 (all four). guess: names
    bool HasPhysicsData() const;                             // src: server.dll:0xb9f180 (pointer at +0xd0)
    const struct ModelSkeletonData_t& GetSkeletonData() const; // src: server.dll:0xb9f580 (+0x128)
    int GetModelPart348Count() const;                        // src: server.dll:0xb9e110 (count at +0x348), use not known
    int GetModelPart300Count() const;                        // src: server.dll:0xb9f610 (count at +0x300), use not known
    int GetNumBodyGroups() const;                            // SDK name. src: server.dll:0xb9ec60
    const char* GetBodygroupName(int nGroup) const;          // SDK name (animation.cpp). src: server.dll:0xb9e0c0
    int GetBodygroupCount(int nGroup) const;                 // SDK name (animation.cpp). src: server.dll:0xb9ec30
    uint64_t GetBodygroupMask(int nGroup) const;             // src: server.dll:0xb9e050 guess: name
    uint64_t GetBodygroupChoiceMask(int nGroup, int nChoice) const; // src: server.dll:0xb9e080 guess: name
    uint64_t GetDefaultMeshGroupMask() const;                // src: server.dll:0xb9e3e0 guess: name
    CActivityToSequenceMapping* GetActivityToSequence();     // src: server.dll:0xba0e30 guess: name
    // guess: name. The hit box sets of the meshes in the mask with this name hash, 0 = any name
    void GetHitBoxSets(CUtlVectorFixedGrowable<HitBoxSetOfMesh_t, 16>& sets, uint64_t nMeshGroupMask, uint32_t nNameHash) const; // src: server.dll:0xb9e450
    uint64_t FindMeshGroupMask(const char* pszName) const;   // src: server.dll:0xb9e890 guess: name; all bits without a match

    struct MovementSettings_t GetMovementSettings();         // src: server.dll:0xb9eae0 guess: name, from its warning; the defaults without a block

    int EntryNode(HSequence hSequence) const;                // src: server.dll:0xb9d0a0
    int ExitNode(HSequence hSequence) const;                 // src: server.dll:0xb9d120
    int GetTransition(int nFrom, int nTo) const;             // SDK name. src: server.dll:0xb9ec10
    const char* pszNodeName(int nNode) const;                // SDK name. src: server.dll:0xba0440
    bool IsSequenceLooping(HSequence hSequence) const;       // src: server.dll:0xb9f1a0 guess: name
    void GetSequenceBounds(HSequence hSequence, class Vector& mins, class Vector& maxs) const; // src: server.dll:0xb9ef40, client.dll:0xaedd30 guess: name

    // The first member is the hash of the name (CUtlStringToken). guess: struct and member names
    struct Bodygroup_t {
        uint32_t m_nNameHash;              // +0x00
        const char* m_pszName;             // +0x08 (server.dll:0xb9e0c0)
        CUtlVector<uint64_t> m_ChoiceMasks; // +0x10 the mesh groups of each choice (server.dll:0xb9e080)
        uint64_t m_nMeshGroupMask;         // +0x28 the mesh groups of all choices (server.dll:0xb9e050)
        uint64_t m_Unreferenced30;         // use not known
    };

    uint64_t m_Unreferenced00;                   // +0x000 not reached by the code here
    CUtlString m_sModelName;                     // +0x008 guess: name (text of server.dll:0xb9eae0)
    uint64_t m_Unreferenced10[0xa];              // +0x010 not reached by the code here
    CDAC_KV3Value m_KeyValues;                   // +0x060 guess: name; holds "MovementSettings"
    uint64_t m_Unreferenced70[0x3b];             // +0x070 not reached by the code here
    CUtlVector<uint32_t> m_MeshGroupNameHashes;  // +0x248 guess: name; at most 64, one bit of the mask each
    CUtlVector<Bodygroup_t> m_Bodygroups;        // +0x260 guess: name
    uint64_t m_Unreferenced278[0x17];            // +0x278 not reached by the code here
    IStudioSequenceGroup* m_pSequenceGroup; // +0x330 guess: name
    CActivityToSequenceMapping* m_pActivityToSequence; // +0x338 SDK name; built at the first use (server.dll:0xba0e30)
};

// public SDK name of the model behind a model handle; its accessors are those of CStudioHdr here (server.dll:0x7877c0, 0x3fe120)
class Vector;
struct CRenderMesh;
class CModel : public CStudioHdr {
public:
    void GetPhysicsBounds(Vector* pMins, Vector* pMaxs) const; // server.dll:0xb9ecb0 guess: name; the box around the physics parts, inverted when there are none
    void GetBounds(Vector* pMins, Vector* pMaxs) const;        // server.dll:0xb9ea30, host.dll:0x29b300 (tier1_resource_helpers.cpp)
    int GetNumMeshes() const;                                  // server.dll:0x095230, client.dll:0xaeda90 (count at +0x70)
    const CRenderMesh* GetMesh(int nMesh) const;               // server.dll:0xb9ea10, client.dll:0xaed830 (array at +0x78)
};
static_assert(sizeof(CStudioHdr::Bodygroup_t) == 0x38, "Bodygroup_t size");
static_assert(offsetof(CStudioHdr, m_Bodygroups) == 0x260, "m_Bodygroups offset");
static_assert(offsetof(CStudioHdr, m_pSequenceGroup) == 0x330, "m_pSequenceGroup offset");
