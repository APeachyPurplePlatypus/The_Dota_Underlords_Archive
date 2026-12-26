// src: RTTI (.?AVC_BaseCombatCharacter@@ at client.dll:0xe64b28/0xe654a0/0xe64af0/0xe64b10)
// client.dll:0x7c0a90 (553 B, build 552) - C_BaseCombatCharacter::~C_BaseCombatCharacter

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

struct EntRefNode_t;
struct EntRefTarget_t {
    uint64_t m_nHeader;
    EntRefNode_t* m_pHead; // +0x08
};

struct EntRefNode_t {
    EntRefNode_t* m_pNext;     // +0x00
    EntRefNode_t* m_pPrev;     // +0x08
    EntRefTarget_t* m_pTarget; // +0x10

    ~EntRefNode_t() {
        if (m_pTarget) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pTarget->m_pHead == this) {
                EntRefNode_t* pNext = m_pNext;
                m_pTarget->m_pHead = pNext;
                if (pNext) {
                    pNext->m_pPrev = nullptr;
                }
            }
            m_pPrev = nullptr;
            m_pNext = nullptr;
            m_pTarget = nullptr;
        }
    }
};
static_assert(sizeof(EntRefNode_t) == 0x18, "EntRefNode_t");

template <class T>
struct EntUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~EntUtlMemory() { Purge(); }

    void Purge() {
        if ((m_nGrowSize & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }
};

template <class T>
struct EntUtlVector {
    int m_Size;               // +0x00
    EntUtlMemory<T> m_Memory; // +0x08

    ~EntUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(EntUtlVector<void*>) == 0x18, "EntUtlVector");

class IHandleEntity {
public:
    virtual void HandleEntityAnchor() {}
    uint64_t m_nBase08[6]; // +0x08..+0x37
};
static_assert(sizeof(IHandleEntity) == 0x38, "IHandleEntity");

class IPredictionCopyable {
public:
    virtual void PredictionCopyableAnchor() {}
};

struct ParticleOuterChunk64 {
    uint64_t a, b, c, d, e, f, g, h;
};
struct ParticleOuterChunk512 {
    ParticleOuterChunk64 c0, c1, c2, c3, c4, c5, c6, c7;
};

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuterAnchor() {}
    ParticleOuterChunk512 m_Lo048; // +0x048..+0x247
    ParticleOuterChunk512 m_Mid248; // +0x248..+0x447
    ParticleOuterChunk512 m_Mid448; // +0x448..+0x647
    ParticleOuterChunk512 m_Hi648; // +0x648..+0x847
    ParticleOuterChunk64 m_Tail848; // +0x848..+0x887
    uint64_t m_nTail888, m_nTail890;
};
static_assert(sizeof(IParticlePropertyOuter) == 0x858, "IParticlePropertyOuter");

class IBoneTransformOverride {
public:
    virtual void BoneTransformOverrideAnchor() {}
    ParticleOuterChunk512 m_Lo8A0; // +0x8a0..+0xa9f
    ParticleOuterChunk64 m_TailAA0; // +0xaa0..+0xadf
};
static_assert(sizeof(IBoneTransformOverride) == 0x248, "IBoneTransformOverride");

class C_BaseFlex
    : public IHandleEntity
    , public IPredictionCopyable
    , public IParticlePropertyOuter
    , public IBoneTransformOverride {
public:
    ~C_BaseFlex(); // src: client.dll:0x7d31b0
};
static_assert(sizeof(C_BaseFlex) == 0xae0, "C_BaseFlex");

class C_BaseCombatCharacter : public C_BaseFlex {
public:
    void HandleEntityAnchor() override {}
    void PredictionCopyableAnchor() override {}
    void ParticlePropertyOuterAnchor() override {}
    void BoneTransformOverrideAnchor() override {}
    ~C_BaseCombatCharacter();

    EntUtlVector<void*> m_VecAE0; // +0xae0
    uint64_t m_nGapAF8;           // +0xaf8
    EntUtlVector<void*> m_VecB00; // +0xb00
    uint64_t m_nGapB18;           // +0xb18
    uint64_t m_nGapB20;           // +0xb20
    uint64_t m_nGapB28;           // +0xb28
    uint64_t m_nGapB30;           // +0xb30
    uint64_t m_nGapB38;           // +0xb38
    uint64_t m_nGapB40;           // +0xb40
    EntRefNode_t m_RefB48;        // +0xb48
    uint64_t m_nGapB60;           // +0xb60
    EntRefNode_t m_RefB68;        // +0xb68
    uint64_t m_nGapB80;           // +0xb80
    EntRefNode_t m_RefB88;        // +0xb88
};
static_assert(offsetof(C_BaseCombatCharacter, m_VecAE0) == 0xae0, "m_VecAE0");
static_assert(offsetof(C_BaseCombatCharacter, m_VecB00) == 0xb00, "m_VecB00");
static_assert(offsetof(C_BaseCombatCharacter, m_RefB48) == 0xb48, "m_RefB48");
static_assert(offsetof(C_BaseCombatCharacter, m_RefB68) == 0xb68, "m_RefB68");
static_assert(offsetof(C_BaseCombatCharacter, m_RefB88) == 0xb88, "m_RefB88");

C_BaseCombatCharacter::~C_BaseCombatCharacter() {
}
