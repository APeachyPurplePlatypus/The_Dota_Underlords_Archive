// src: RTTI (.?AVCPostProcessingVolume@@ in server.dll:0x3d3ac0, 252 B)
//      server.dll:0x3a36f0 (base dtor)
// Canonical Source 2 CPostProcessingVolume scalar deleting dtor (size 0x820).

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at server.dll:0x3d3b27
    volatile int32_t m_nRefCount; // +0x18
};

class IResourceSystemMat {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void FreeResource(MaterialBindingData* pData) = 0; // +0x10
    virtual void Slot3() = 0;
    virtual void NotifyRelease(MaterialBindingData* pData, int32_t nMode, MaterialBindingData** ppHandle) = 0; // +0x20
};
extern IResourceSystemMat* g_pResourceSystemMat; // src: server.dll:0x1254368

struct CStrongHandleMat {
    MaterialBindingData* m_pData;
    ~CStrongHandleMat() {
        if (m_pData && g_pResourceSystemMat) {
            if (m_pData->m_nFlags & 0x20u) {
                g_pResourceSystemMat->NotifyRelease(m_pData, 2, &m_pData);
            }
            // volatile: atomic refcount decremented via lock dec at server.dll:0x3d3b27
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
        }
    }
};

class IGameEventManager2 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void RemoveListener(void* pListener) = 0; // +0x28
};
extern IGameEventManager2* g_pGameEventManager; // src: server.dll:0x12b3870

class IGameEventListener2 {
public:
    virtual ~IGameEventListener2() {}
};

class CGameEventListener : public IGameEventListener2 {
public:
    ~CGameEventListener() override {
        if (m_bRegistered) {
            if (g_pGameEventManager) {
                g_pGameEventManager->RemoveListener(this);
            }
            m_bRegistered = false;
        }
    }
    bool m_bRegistered;    // +0x08
    uint8_t m_aPad[0x07];  // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
};

class CBaseTrigger {
public:
    virtual ~CBaseTrigger(); // src: server.dll:0x3a36f0
    uint8_t m_aBase[0x7d8]; // +0x08..+0x7e0 // RULE-EXCEPTION: filler-member, opaque trigger base
};

class CPostProcessingVolume : public CBaseTrigger, public CGameEventListener {
public:
    CStrongHandleMat m_hPostProcess; // +0x7f0
    uint8_t m_aTail[0x28];           // +0x7f8..+0x820 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CPostProcessingVolume();
    ~CPostProcessingVolume() override {}
};
static_assert(offsetof(CPostProcessingVolume, m_hPostProcess) == 0x7f0, "m_hPostProcess");
static_assert(sizeof(CPostProcessingVolume) == 0x820, "CPostProcessingVolume size");

// Emit implicit scalar deleting dtor (server.dll:0x3d3ac0, 252 B)
CPostProcessingVolume::CPostProcessingVolume() {}
