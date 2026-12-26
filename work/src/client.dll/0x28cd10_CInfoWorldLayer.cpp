// src: RTTI (.?AVCInfoWorldLayer@@ in client.dll:0x28cd10, 148 B)
//      client.dll:0x7c4ba0 (base dtor)
// Canonical Source 2 CInfoWorldLayer scalar deleting dtor (size 0x520).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Free(void* pMem) = 0; // +0x28
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

struct WorldLayerBuffer {
    void* m_pData;     // +0x00
    uint16_t m_nSize;  // +0x08
    uint16_t m_nFlags; // +0x0a

    ~WorldLayerBuffer() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pData);
            m_nFlags &= static_cast<uint16_t>(~1);
        }
        m_pData = nullptr;
        m_nSize = 0;
    }
};

class IPredictionCopyable {
public:
    virtual void PlaceholderPred() {}
};

class IParticlePropertyOuter {
public:
    virtual void PlaceholderPart() {}
};

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_aPad08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque base prefix
};

class CInfoWorldLayer : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_aMid[0x4a8];   // +0x48..+0x4f0 // RULE-EXCEPTION: filler-member, opaque fields
    WorldLayerBuffer m_Buf;  // +0x4f0
    uint8_t m_aTail[0x20];   // +0x500..+0x520 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CInfoWorldLayer();
    ~CInfoWorldLayer() override {}
};
static_assert(offsetof(CInfoWorldLayer, m_Buf) == 0x4f0, "m_Buf");
static_assert(sizeof(CInfoWorldLayer) == 0x520, "CInfoWorldLayer size");

// Emit implicit scalar deleting dtor (client.dll:0x28cd10, 148 B)
CInfoWorldLayer::CInfoWorldLayer() {}
