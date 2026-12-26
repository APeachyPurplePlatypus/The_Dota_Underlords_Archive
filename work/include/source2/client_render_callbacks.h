#pragma once
// The render callbacks of a CRenderComponent and how an entity method finds the component.
// src: client.dll:0x2527e0 (register), 0x276e40 C_EnvSky::UpdateOnRemove and 0x28de50 C_LightEntity::UpdateOnRemove
//      (both expand the removal); component slot table of CEntityClassInfo at +0x58.
#include "client_entities.h"
#include "tier1_containers.h" // CUtlStringToken
#include "tier1/utlfixedlinkedlist.h"

extern int32_t g_nEnvSkyRenderComponentIdx;            // src: client.dll:0x10a99c0 (slot of CRenderComponent; name as in client_env_sky.h)

// One registered callback; its address is the handle the caller keeps. 0x58 bytes, 0x68 with the list links.
// guess: names of the type and members, from the registration client.dll:0x2527e0, 0x2d2c80
struct RenderCallbackEntry_t {
    union {
        void* m_pObject;           // +0x00
        uint32_t m_nLayer0MaterialGroup; // guess: name; the material group of an entry in layer 0 (client.dll:0x12ebed)
    };
    union {
        void (*m_pFunction)();     // +0x08
        uint32_t m_nMaterialGroup; // guess: name; the material group of an entry in layer 1 or 2 (client.dll:0x12ebe3)
        uint64_t m_nLayer0MeshGroupMask; // guess: name (client.dll:0x60076c)
    };
    uint64_t m_nMeshGroupMask;     // +0x10 guess: name; of an entry in layer 1 or 2 (client.dll:0x600766)
    uint64_t m_nUnreferenced18;    // +0x18 not read here
    void* m_pUserData;             // +0x20 what the registration passes for the callback; the scene object of a model state (client.dll:0x76f766)
    uint64_t m_nUnreferenced28[4]; // +0x28 entity and tint; not read here
    CUtlStringToken m_nLightGroup; // +0x48 guess: name; copy of C_BaseModelEntity::m_LightGroup (client.dll:0x88a188)
    uint8_t m_bEnabled : 1;        // +0x4c bit 0 guess: names of the two flags (client.dll:0x2527f0, 0x12ebf3)
    uint8_t m_bRegistered : 1;     //       bit 1
    uint16_t m_nUnreferenced4E : 2; // +0x4e use not known
    uint16_t m_nSplitscreenFlags : 4; //    bits 2..5 guess: name; copy of CRenderComponent::m_nSplitscreenFlags (client.dll:0x2c27a0)
    int16_t m_nForceLOD : 4;       //       bits 6..9 guess: name; copy of CModelState::m_nForceLOD (client.dll:0x631942)
    int m_nFrame;                  // +0x50 the frame the entry was last added to the active list
    int m_nActiveIndex : 24;       // +0x54 position in that list
    int m_nLayer : 8;              // +0x57
};
static_assert(offsetof(RenderCallbackEntry_t, m_pUserData) == 0x20, "m_pUserData offset");
static_assert(offsetof(RenderCallbackEntry_t, m_nFrame) == 0x50, "m_nFrame offset");
static_assert(sizeof(RenderCallbackEntry_t) == 0x58, "RenderCallbackEntry_t size");

class CRenderCallbackManager { // guess: name; client.dll:0x1150720
public:
    enum { NUM_LAYERS = 4 };

    void Remove(RenderCallbackEntry_t* pEntry); // guess: name. src: client.dll:0x2d2ee0
    void MarkChanged(RenderCallbackEntry_t* pEntry); // guess: name. src: client.dll:0x2d3040, adds the entry to the list of this frame

private:
    CUtlVector<RenderCallbackEntry_t*> m_Active[NUM_LAYERS][2]; // +0x000 the lists of the even and of the odd frames
    CUtlFixedLinkedList<RenderCallbackEntry_t> m_Entries;       // +0x0c0
    uint64_t m_nUnreferenced108;                                // +0x108 use not known
    int m_nFrame[NUM_LAYERS];                                   // +0x110
};

extern CRenderCallbackManager g_RenderCallbackManager; // src: client.dll:0x1150720

inline void CRenderCallbackManager::Remove(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame) {
        CUtlVector<RenderCallbackEntry_t*>& active = m_Active[pEntry->m_nLayer][nFrame & 1];
        active.Tail()->m_nActiveIndex = pEntry->m_nActiveIndex;
        active.FastRemove(pEntry->m_nActiveIndex);
    }
    m_Entries.Remove(reinterpret_cast<intptr_t>(pEntry));
}

struct EntityComponentSlots_t { // guess: name; the part of CEntityClassInfo that is read here
    uint64_t m_nUnreferenced00[11];
    uint16_t* m_pComponentSlots; // +0x58 offset of each component pointer in the entity, 0xffff: the class has none
};

// The first two members of CEntityIdentity
struct EntityComponentSource_t { // guess: name
    uint8_t* m_pInstance;
    EntityComponentSlots_t* m_pClassInfo;
};

inline CRenderComponent* GetRenderComponent(CEntityInstance* pEntity) { // guess: name
    EntityComponentSource_t* pSource = reinterpret_cast<EntityComponentSource_t*>(pEntity->m_pEntity);
    if (pSource->m_pInstance) {
        uint16_t nOffset = pSource->m_pClassInfo->m_pComponentSlots[g_nEnvSkyRenderComponentIdx];
        return (nOffset != 0xffff) ? *reinterpret_cast<CRenderComponent**>(pSource->m_pInstance + nOffset) : nullptr;
    }
    return nullptr;
}

inline void UnregisterRenderCallback(CRenderComponent* pRender, void* hRenderCallback) { // guess: name
    for (int i = 0; i < pRender->m_vecRenderCallbacks.Count(); ++i) {
        if (pRender->m_vecRenderCallbacks[i] == hRenderCallback) {
            g_RenderCallbackManager.Remove(static_cast<RenderCallbackEntry_t*>(hRenderCallback));
            pRender->m_vecRenderCallbacks.FastRemove(i);
            break;
        }
    }
}

// What a render component does when the entity changed what its callbacks draw: every active entry goes to the list of
// this frame. Expanded in 30 functions (client.dll:0x277250, 0x5c76d0, 0x6e4340 ...). guess: name
inline void MarkRenderCallbacksChanged(CRenderComponent* pRender) {
    if (pRender->m_bEnableRendering) {
        int nCount = pRender->m_vecRenderCallbacks.Count();
        for (int i = 0; i < nCount; ++i) {
            RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pRender->m_vecRenderCallbacks[i]);
            if (pEntry->m_bEnabled && pEntry->m_bRegistered)
                g_RenderCallbackManager.MarkChanged(pEntry);
        }
        if (pRender->m_hRenderableHandle == ~0ull) // the shipped code compares for equality and stores the same value
            pRender->m_hRenderableHandle = ~0ull;
    }
}

// A new light group goes to every entry of the component; an active entry is added to the list of this frame.
// Expanded in client.dll:0x3031a0 (change callback OnLightGroupChanged) and 0x88a140. guess: name
inline void SetRenderCallbacksLightGroup(CRenderComponent* pRender, CUtlStringToken nLightGroup) {
    int nCount = pRender->m_vecRenderCallbacks.Count();
    for (int i = 0; i < nCount; ++i) {
        RenderCallbackEntry_t* pEntry = static_cast<RenderCallbackEntry_t*>(pRender->m_vecRenderCallbacks[i]);
        if (nLightGroup.m_nHashCode != pEntry->m_nLightGroup.m_nHashCode) {
            pEntry->m_nLightGroup = nLightGroup;
            if (pEntry->m_bEnabled && pEntry->m_bRegistered)
                g_RenderCallbackManager.MarkChanged(pEntry);
        }
    }
}
