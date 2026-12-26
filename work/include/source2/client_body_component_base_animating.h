#pragma once
// src: RTTI (.?AVC_BodyComponentBaseAnimating@@, .?AVCBodyComponentSkeletonInstance@@,
//            .?AVCBodyComponent@@, .?AVCEntityComponent@@ in client.dll:0x5f2de0)
//      schema (work/schemas/client.dll.json: CBodyComponent sizeof 64 [2 fields],
//              CBodyComponentSkeletonInstance sizeof 1312 [2 fields],
//              C_BodyComponentBaseAnimating sizeof 2448 [2 fields])
// Canonical Source 2 C_BodyComponentBaseAnimating hierarchy header (reads client_entities.h
// & client_base_animating_controller.h read-only; zero opaque filler, zero shadow structs).

#include <stddef.h>
#include <stdint.h>

#include "client_entities.h"
#include "tier1/utlleanvector.h"
#include "client_base_animating_controller.h"

extern void AnimModel_LookupSequence(void* pModel, int32_t* pOutSeq, const char* pszName); // src: client.dll:0xaee320

// src: guess - server.dll 0x0adfc0 / 0x0ae1b0 and client.dll 0x2531d0 clear the count before releasing storage.
struct SceneNodeEntryStorage {
    void** m_pElements;
    ~SceneNodeEntryStorage() {
        g_pMemAlloc->Free(m_pElements);
        m_pElements = nullptr;
    }
};

struct SceneNodeEntries {
    int32_t m_nCount;
    SceneNodeEntryStorage m_Storage;
    ~SceneNodeEntries() {
        m_nCount = 0;
    }
};
static_assert(sizeof(SceneNodeEntries) == 0x10, "SceneNodeEntries size");

class CBodyComponent : public CEntityComponent {
public:
    ~CBodyComponent() {}

    // slots 0..2 come from CEntityComponent (Schema_DynamicBinding, GetDataDescMap, GetScriptDesc)
    virtual ISkeletonAnimationController* GetAnimationController(); // slot 3 (+0x18)
    virtual void v04();
    virtual void SetSequence(int32_t nSequence);                    // slot 5 (+0x28)

    CGameSceneNode* m_pSceneNode;        // +0x0008 (schema span 24 B: +0x0008..+0x0020)
    SceneNodeEntries m_SceneNodeEntries; // +0x0010
    CNetworkVarChainer __m_pChainEntity; // +0x0020..+0x0038 (schema span 32 B)
    uint64_t m_nBodyChainTail38;         // +0x0038
};
static_assert(offsetof(CBodyComponent, m_pSceneNode) == 0x0008, "CBodyComponent::m_pSceneNode");
static_assert(offsetof(CBodyComponent, __m_pChainEntity) == 0x0020, "CBodyComponent::__m_pChainEntity");
static_assert(sizeof(CBodyComponent) == 0x0040, "CBodyComponent size");

class CBodyComponentSkeletonInstance : public CBodyComponent {
public:
    CSkeletonInstance m_skeletonInstance; // +0x0040..+0x0500 (schema span 1216 B)
    CNetworkVarChainer __m_pChainEntity;  // +0x0500..+0x0518 (schema span 32 B)
    uint64_t m_nSkeletonChainTail518;     // +0x0518
};
static_assert(offsetof(CBodyComponentSkeletonInstance, m_skeletonInstance) == 0x0040, "m_skeletonInstance");
static_assert(offsetof(CBodyComponentSkeletonInstance, __m_pChainEntity) == 0x0500, "__m_pChainEntity");
static_assert(sizeof(CBodyComponentSkeletonInstance) == 0x0520, "CBodyComponentSkeletonInstance size");

class C_BodyComponentBaseAnimating : public CBodyComponentSkeletonInstance {
public:
    C_BaseAnimatingController m_animationController; // +0x0520..+0x0970 (schema span 1104 B)
    CNetworkVarChainer __m_pChainEntity;             // +0x0970..+0x0988 (schema span 32 B)
    uint64_t m_nAnimChainTail988;                    // +0x0988

    void SetSequenceByName(const char* pszName); // src: client.dll:0x5f2de0
};
static_assert(offsetof(C_BodyComponentBaseAnimating, m_animationController) == 0x0520, "m_animationController");
static_assert(offsetof(C_BodyComponentBaseAnimating, __m_pChainEntity) == 0x0970, "__m_pChainEntity");
static_assert(sizeof(C_BodyComponentBaseAnimating) == 2448, "C_BodyComponentBaseAnimating size");
