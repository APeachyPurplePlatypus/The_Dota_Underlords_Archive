// src: RTTI (.?AVCViewAngleAnimation@@ in client.dll:0x8a9e10, 269 B)
//      imp tier0.dll!g_pMemAlloc
//      client.dll:0x7c4ba0 (C_BaseEntity::~C_BaseEntity)
// Canonical Source 2 CViewAngleAnimation scalar deleting dtor (size 0x510).

#include <stddef.h>
#include <stdint.h>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Alloc(size_t nSize) = 0;
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0;
    virtual void* Realloc(void* pMem, size_t nSize) = 0;
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;
    virtual void Free(void* pMem) = 0;
};
extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc; // src: imp:tier0.dll!g_pMemAlloc

template <typename T>
struct CClientUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    void Purge() {
        if ((m_nGrowSize & static_cast<int32_t>(0xC0000000u)) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~CClientUtlMemory() { Purge(); }
};

struct CViewAngleEvent {
    uint8_t m_aData[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque 0x20-byte keyframe entry
};
static_assert(sizeof(CViewAngleEvent) == 0x20, "CViewAngleEvent size");

template <typename T>
struct CClientUtlVectorOwnedPtr {
    int32_t m_Size;                // +0x00
    uint32_t m_nAlign04;           // +0x04
    CClientUtlMemory<T*> m_Memory; // +0x08

    void PurgeAndDeleteElements() {
        for (int i = m_Size - 1; i >= 0; --i) {
            delete m_Memory.m_pMemory[i];
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    ~CClientUtlVectorOwnedPtr() {
        PurgeAndDeleteElements();
    }
};

class IPredictionCopyable {
public:
    virtual void Sub38() = 0;
};

class IParticlePropertyOuter {
public:
    virtual void Sub40() = 0;
};

class C_GameEntity {
public:
    virtual ~C_GameEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_aPrim08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque entity prefix
};

class C_BaseEntity : public C_GameEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    void Sub38() override {}
    void Sub40() override {}
    ~C_BaseEntity() override = default;
};

class CViewAngleAnimation : public C_BaseEntity {
public:
    uint8_t m_aMid48[0x498];                     // +0x48..+0x4e0 // RULE-EXCEPTION: filler-member, opaque scalar fields
    CClientUtlVectorOwnedPtr<CViewAngleEvent> m_vec4e0; // +0x4e0
    uint8_t m_aTail4f8[0x18];                    // +0x4f8..+0x510 // RULE-EXCEPTION: filler-member, opaque scalar tail

    CViewAngleAnimation();
    void Sub38() override {}
    void Sub40() override {}
    ~CViewAngleAnimation() override {}
};
static_assert(offsetof(CViewAngleAnimation, m_vec4e0) == 0x4e0, "m_vec4e0");
static_assert(sizeof(CViewAngleAnimation) == 0x510, "CViewAngleAnimation size");

// Emit implicit scalar deleting dtor (client.dll:0x8a9e10, 269 B)
CViewAngleAnimation::CViewAngleAnimation() {}
