// src: RTTI (.?AVC_PostProcessingVolume@@ in client.dll:0x291320, 274 B)
//      client.dll:0x5fea50 (base dtor)
// Canonical Source 2 C_PostProcessingVolume scalar deleting dtor (size 0x730). Twin of server.dll:0x3d3ac0.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at client.dll:0x29139d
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
extern IResourceSystemMat* g_pResourceSystemMat; // src: client.dll:0x111bc68

struct CStrongHandleMat {
    MaterialBindingData* m_pData;
    ~CStrongHandleMat() {
        if (m_pData && g_pResourceSystemMat) {
            if (m_pData->m_nFlags & 0x20u) {
                g_pResourceSystemMat->NotifyRelease(m_pData, 2, &m_pData);
            }
            // volatile: atomic refcount decremented via lock dec at client.dll:0x29139d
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
extern IGameEventManager2* g_pGameEventManager; // src: client.dll:0x118d6a0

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
    bool m_bRegistered;   // +0x08
    uint8_t m_aPad[0x07]; // +0x09..+0x10 // RULE-EXCEPTION: filler-member, opaque alignment
};

class IPredictionCopyable {
public:
    virtual void PlaceholderPred() {}
};

class IParticlePropertyOuter {
public:
    virtual void PlaceholderPart() {}
    uint8_t m_aMid[0x6a8]; // +0x48..+0x6f0 // RULE-EXCEPTION: filler-member, opaque trigger fields
};

class C_BaseTrigger {
public:
    virtual ~C_BaseTrigger(); // src: client.dll:0x5fea50
    uint8_t m_aPad08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque base prefix
};

class C_PostProcessingVolume : public C_BaseTrigger, public IPredictionCopyable, public IParticlePropertyOuter, public CGameEventListener {
public:
    CStrongHandleMat m_hPostProcess; // +0x700
    uint8_t m_aTail[0x28];           // +0x708..+0x730 // RULE-EXCEPTION: filler-member, opaque scalar tail

    C_PostProcessingVolume();
    ~C_PostProcessingVolume() override {}
};
static_assert(offsetof(C_PostProcessingVolume, m_hPostProcess) == 0x700, "m_hPostProcess");
static_assert(sizeof(C_PostProcessingVolume) == 0x730, "C_PostProcessingVolume size");

// Emit implicit scalar deleting dtor (client.dll:0x291320, 274 B)
C_PostProcessingVolume::C_PostProcessingVolume() {}

