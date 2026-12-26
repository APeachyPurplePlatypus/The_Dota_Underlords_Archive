#pragma once
// src: RTTI .?AVCLightDescriptorSetManager@@ (client vtable 0xe1ab40, 39 slots: a CAutoGameSystem), str "CLightDescriptorSetManager";
//      the source is game/client/c_env_deferred_light.cpp (the file name its mutex is locked with). The projected textures of the
//      deferred lights: up to 32 in one texture array, counted by resource id. guess: member and method names
#include <stddef.h>
#include "source2/entity_common.h"
#include "source2/interfaces/iresourcesystem.h"
#include "source2/resource_strong_handle.h"
#include "source2/tier0_threadtools.h"
#include "source2/tier1/utlhashtable.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

struct RenderTextureArray_t; // guess: name

// One texture of the array. guess: names
struct TextureArrayElement_t {
    ResourceHandle_t m_hTexture; // +0x00
    uint64_t m_nUnknown08[3];    // +0x08
};

// Where a texture stands in the array and how many lights use it.
struct LightTextureSlot_t {
    int16_t m_nIndex;    // +0x00
    int16_t m_nRefCount; // +0x02
};

// public SDK tier1/utlhashtable.h CUtlHashtable from resource id to slot; the functions are declared in the form client.dll has them.
struct LightTextureTable_t {
    typedef UtlHashtableEntry_t<uint64_t, LightTextureSlot_t> Entry_t;

    static uint32_t Hash(uint64_t nKey) { // public SDK Mix64HashFunctor
        nKey = (~nKey) + (nKey << 21);
        nKey = nKey ^ (nKey >> 24);
        nKey = (nKey + (nKey << 3)) + (nKey << 8);
        nKey = nKey ^ (nKey >> 14);
        nKey = (nKey + (nKey << 2)) + (nKey << 4);
        nKey = nKey ^ (nKey >> 28);
        nKey = nKey + (nKey << 31);
        return static_cast<uint32_t>(nKey);
    }
    int Find(uint64_t nKey) const;                                              // src: client.dll:0x5c9b00
    int DoInsert(uint64_t nKey, const LightTextureSlot_t& slot, uint32_t nHash); // src: client.dll:0x5ca040
    int DoRemove(uint64_t nKey, uint32_t nHash);                                // src: client.dll:0x2e6640
    int Insert(uint64_t nKey, const LightTextureSlot_t& slot) { return DoInsert(nKey, slot, Hash(nKey)); }
    bool IsValidHandle(int i) const { return static_cast<uint32_t>(i) < static_cast<uint32_t>(m_table.m_nAllocationCount) && m_table[i].IsValid(); }
    void RemoveAt(int i) { DoRemove(m_table[i].m_KV.m_Key, m_table[i].m_nFlagsAndHash & Entry_t::MASK_HASH); }

    CUtlMemory<Entry_t, int> m_table; // +0x00
    int m_nUsed;                      // +0x10
    int m_nMinSize;                   // +0x14
    bool m_bSizeLocked;               // +0x18
};
static_assert(sizeof(LightTextureTable_t::Entry_t) == 0x14, "LightTextureTable_t::Entry_t size");

// public SDK CAutoLock for the mutex, with the place of the lock. guess: name
class CLightDescriptorSetLock {
public:
    CLightDescriptorSetLock(CThreadMutex& mutex, int nLine) : m_Mutex(mutex) {
        m_Mutex.Lock("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\client\\c_env_deferred_light.cpp", nLine);
    }
    ~CLightDescriptorSetLock() { m_Mutex.Unlock(nullptr, -1); }

private:
    CThreadMutex& m_Mutex;
};

class CLightDescriptorSetManager : public CAutoGameSystem {
public:
    typedef CWeakHandle<InfoForResourceTypeCTextureBase> HTexture;

    void GameInit(const EventGameInit_t& msg) override;         // slot 3: client.dll:0x5c99b0
    void GameShutdown(const EventGameShutdown_t& msg) override; // slot 4: client.dll:0x5c99c0

    void CreateTextureArray();                    // src: client.dll:0x5c8b10
    int AddTexture(const HTexture& hTexture);     // src: client.dll:0x5c8f50, returns the index in the array
    void ReleaseTexture(const HTexture& hTexture); // src: client.dll:0x5c9250

    bool HasTextureArray() {
        if (!m_bCreated)
            CreateTextureArray();
        return m_pTextureArray != nullptr;
    }

    uint64_t m_nUnreferenced10;                                                  // +0x010
    CUtlLinkedList<int16_t, uint16_t> m_FreeIndices;                             // +0x018
    LightTextureTable_t m_Slots;                                                 // +0x040
    CStrongHandle<InfoForResourceTypeCTextureBase> m_hTextures[32];              // +0x060
    CUtlVectorFixedGrowable<ResourceHandle_t, 32> m_ReleasedTextures;            // +0x160 dropped once the array is updated
    RenderTextureArray_t* m_pTextureArray;                                       // +0x278
    uint64_t m_nUnreferenced280;                                                 // +0x280
    CUtlVector<TextureArrayElement_t> m_Textures;                                // +0x288
    bool m_bDirty;                                                               // +0x2a0
    bool m_bCreated;                                                             // +0x2a1
    alignas(8) CThreadMutex m_Mutex;                                             // +0x2a8 its CRITICAL_SECTION holds pointers
};
static_assert(offsetof(CLightDescriptorSetManager, m_FreeIndices) == 0x18, "CLightDescriptorSetManager::m_FreeIndices");
static_assert(offsetof(CLightDescriptorSetManager, m_Slots) == 0x40, "CLightDescriptorSetManager::m_Slots");
static_assert(offsetof(CLightDescriptorSetManager, m_hTextures) == 0x60, "CLightDescriptorSetManager::m_hTextures");
static_assert(offsetof(CLightDescriptorSetManager, m_ReleasedTextures) == 0x160, "CLightDescriptorSetManager::m_ReleasedTextures");
static_assert(offsetof(CLightDescriptorSetManager, m_pTextureArray) == 0x278, "CLightDescriptorSetManager::m_pTextureArray");
static_assert(offsetof(CLightDescriptorSetManager, m_Textures) == 0x288, "CLightDescriptorSetManager::m_Textures");
static_assert(offsetof(CLightDescriptorSetManager, m_bDirty) == 0x2a0, "CLightDescriptorSetManager::m_bDirty");
static_assert(offsetof(CLightDescriptorSetManager, m_Mutex) == 0x2a8, "CLightDescriptorSetManager::m_Mutex");

extern CLightDescriptorSetManager g_LightDescriptorSetManager; // src: client.dll:0x10ae2c8
