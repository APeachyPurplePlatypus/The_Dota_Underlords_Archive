// src: RTTI (.?AVCBaseCubemap@@ in server.dll:0x3b3810, 175 B)
// Canonical Source 2 CBaseCubemap scalar deleting dtor (size 0xe0).

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

struct MaterialBindingData {
    uint8_t m_aHead[0x10]; // +0x00..+0x10 // RULE-EXCEPTION: filler-member, opaque resource binding header
    uint8_t m_nFlags;      // +0x10
    uint8_t m_aMid[0x07];  // +0x11..+0x18 // RULE-EXCEPTION: filler-member, opaque padding
    // volatile: atomic refcount decremented via lock dec at server.dll:0x3b385d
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
            // volatile: atomic refcount decremented via lock dec at server.dll:0x3b385d
            _InterlockedDecrement(reinterpret_cast<volatile long*>(&m_pData->m_nRefCount));
            if (g_pResourceSystemMat && m_pData->m_nRefCount == 0) {
                g_pResourceSystemMat->FreeResource(m_pData);
            }
            m_pData = nullptr;
        }
    }
};

class IToolObject {
public:
    virtual ~IToolObject() {}
};

class CBaseCubemap : public IToolObject {
public:
    uint8_t m_aHead08[0x08];   // +0x08..+0x10 // RULE-EXCEPTION: filler-member, opaque scalar field
    CStrongHandleMat m_hMat10; // +0x10
    uint8_t m_aTail18[0xc8];   // +0x18..+0xe0 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CBaseCubemap();
    ~CBaseCubemap() override {}
};
static_assert(offsetof(CBaseCubemap, m_hMat10) == 0x10, "m_hMat10");
static_assert(sizeof(CBaseCubemap) == 0xe0, "CBaseCubemap size");

// Emit implicit scalar deleting dtor (server.dll:0x3b3810, 175 B)
CBaseCubemap::CBaseCubemap() {}
