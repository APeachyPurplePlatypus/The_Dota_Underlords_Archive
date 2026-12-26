// src: RTTI (.?AVC_BaseFlex@@) / called by C_BaseCombatCharacter::~C_BaseCombatCharacter (client.dll:0x7c0a90)
// client.dll:0x7d31b0 (1,112 B, build 552) - C_BaseFlex::~C_BaseFlex

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

void __cdecl operator delete(void* p, size_t n);

template <class T>
struct FlexUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~FlexUtlMemory() { Purge(); }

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
struct FlexUtlVector {
    int m_Size;                  // +0x00
    FlexUtlMemory<T> m_Memory;   // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~FlexUtlVector() {
        Purge();
    }
};
static_assert(sizeof(FlexUtlVector<void*>) == 0x18, "FlexUtlVector");

struct FlexOwnedStr {
    void* m_pData; // +0x00

    void Clear(); // src: client.dll:0xaf4d00

    ~FlexOwnedStr() {
        if (m_pData) {
            Clear();
        }
    }
};

struct FlexItem24 {
    FlexOwnedStr m_Str; // +0x00
    uint64_t m_nVal08;  // +0x08
    uint64_t m_nVal10;  // +0x10
};
static_assert(sizeof(FlexItem24) == 0x18, "FlexItem24");

struct FlexStr32 {
    FlexOwnedStr m_Str;  // +0x00
    uint64_t m_nVal08;   // +0x08
    uint64_t m_nVal10;   // +0x10
    uint64_t m_nVal18;   // +0x18
};
static_assert(sizeof(FlexStr32) == 0x20, "FlexStr32");

struct FlexEntry60 {
    uint64_t m_nData[12];
};
static_assert(sizeof(FlexEntry60) == 0x60, "FlexEntry60");

struct FlexSubArray28 {
    void CleanupSlot(int idx); // src: client.dll:0x30d5d0
    void Destroy();            // src: client.dll:0x7e2d90

    ~FlexSubArray28() {
        for (int i = 0; i < 2; ++i) {
            CleanupSlot(i);
        }
        Destroy();
    }

    uint64_t m_nData[8]; // +0x00..+0x3f
};
static_assert(sizeof(FlexSubArray28) == 0x40, "FlexSubArray28");

class FlexSubObj68 {
public:
    virtual void Anchor() { m_nData08[0] = 0; }
    ~FlexSubObj68() {}

    uint64_t m_nData08[4];    // +0x08..+0x27
    FlexSubArray28 m_Array28; // +0x28..+0x67
};
static_assert(sizeof(FlexSubObj68) == 0x68, "FlexSubObj68");

struct FlexMap908 {
    void RemoveAll(); // src: client.dll:0x7e1c70

    uint64_t m_nLessFunc;        // +0x00
    FlexUtlMemory<void*> m_Mem;  // +0x08
    uint16_t m_Root;             // +0x18
    uint16_t m_Count;            // +0x1a
    uint16_t m_FirstFree;        // +0x1c
    uint16_t m_LastAlloc;        // +0x1e
    uint64_t m_pElements;        // +0x20

    ~FlexMap908() {
        RemoveAll();
        m_FirstFree = 0xFFFF;
        m_Mem.Purge();
        m_LastAlloc = 0xFFFF;
    }
};
static_assert(sizeof(FlexMap908) == 0x28, "FlexMap908");

struct FlexChunk64 {
    uint64_t a, b, c, d, e, f, g, h;
};
struct FlexChunk512 {
    FlexChunk64 c0, c1, c2, c3, c4, c5, c6, c7;
};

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

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuterAnchor() {}
    FlexChunk512 m_Lo048; // +0x048..+0x247
    FlexChunk512 m_Mid248; // +0x248..+0x447
    FlexChunk512 m_Mid448; // +0x448..+0x647
    FlexChunk512 m_Hi648; // +0x648..+0x847
    FlexChunk64 m_Tail848; // +0x848..+0x887
    uint64_t m_nTail888;
    uint64_t m_nTail890;
};
static_assert(sizeof(IParticlePropertyOuter) == 0x858, "IParticlePropertyOuter");

class C_BaseEntity
    : public IHandleEntity
    , public IPredictionCopyable
    , public IParticlePropertyOuter {
public:
    void HandleEntityAnchor() override { m_nBase08[0] = 0; }
    void PredictionCopyableAnchor() override { m_nBase08[1] = 0; }
    void ParticlePropertyOuterAnchor() override { m_nBase08[2] = 0; }
    ~C_BaseEntity(); // src: client.dll:0x081f60
};
static_assert(sizeof(C_BaseEntity) == 0x898, "C_BaseEntity");

class C_BaseAnimating : public C_BaseEntity {
public:
    void HandleEntityAnchor() override { m_nBase08[0] = 1; }
    void PredictionCopyableAnchor() override { m_nBase08[1] = 1; }
    void ParticlePropertyOuterAnchor() override { m_nBase08[2] = 1; }
    ~C_BaseAnimating() {}
};
static_assert(sizeof(C_BaseAnimating) == 0x898, "C_BaseAnimating");

class IBoneTransformOverride {
public:
    virtual void BoneTransformOverrideAnchor() {}
    uint64_t m_nBoneA0; // +0x8a0
    uint64_t m_nBoneA8; // +0x8a8
};
static_assert(sizeof(IBoneTransformOverride) == 0x18, "IBoneTransformOverride");

struct FlexItemVec {
    int m_Size;
    FlexUtlMemory<FlexItem24> m_Memory;

    ~FlexItemVec() {
        for (int i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].m_Str.~FlexOwnedStr();
        }
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(FlexItemVec) == 0x18, "FlexItemVec");

struct FlexSubObjOwner {
    FlexSubObj68* m_pPtr; // +0x00

    ~FlexSubObjOwner() {
        delete m_pPtr;
    }
};
static_assert(sizeof(FlexSubObjOwner) == 0x08, "FlexSubObjOwner");

class C_BaseFlex
    : public C_BaseAnimating
    , public IBoneTransformOverride {
public:
    void HandleEntityAnchor() override { m_nBase08[3] = 0; }
    void PredictionCopyableAnchor() override { m_nBase08[4] = 0; }
    void ParticlePropertyOuterAnchor() override { m_nBase08[5] = 0; }
    void BoneTransformOverrideAnchor() override { m_nBoneA0 = 0; }
    ~C_BaseFlex();

    FlexSubObjOwner m_SubObj8B0;          // +0x8b0
    FlexUtlVector<void*> m_Vec8B8;       // +0x8b8
    uint64_t m_nGap8D0;                  // +0x8d0
    FlexUtlVector<FlexEntry60*> m_Vec8D8; // +0x8d8
    FlexUtlVector<void*> m_Vec8F0;       // +0x8f0
    FlexMap908 m_Map908;                 // +0x908
    FlexUtlVector<void*>* m_pVec930;     // +0x930
    FlexChunk64 m_State938;              // +0x938..+0x977
    FlexItemVec m_Vec978;                // +0x978
    FlexChunk64 m_State990;              // +0x990..+0x9cf
    uint64_t m_nState9D0[5];             // +0x9d0..+0x9f7
    FlexStr32 m_Strs9F8[3];              // +0x9f8..+0xa57
};
static_assert(offsetof(C_BaseFlex, m_SubObj8B0) == 0x8b0, "m_SubObj8B0");
static_assert(offsetof(C_BaseFlex, m_Vec8B8) == 0x8b8, "m_Vec8B8");
static_assert(offsetof(C_BaseFlex, m_Vec8D8) == 0x8d8, "m_Vec8D8");
static_assert(offsetof(C_BaseFlex, m_Vec8F0) == 0x8f0, "m_Vec8F0");
static_assert(offsetof(C_BaseFlex, m_Map908) == 0x908, "m_Map908");
static_assert(offsetof(C_BaseFlex, m_pVec930) == 0x930, "m_pVec930");
static_assert(offsetof(C_BaseFlex, m_Vec978) == 0x978, "m_Vec978");
static_assert(offsetof(C_BaseFlex, m_Strs9F8) == 0x9f8, "m_Strs9F8");

C_BaseFlex::~C_BaseFlex() {
    m_Map908.RemoveAll();
    for (int i = 0; i < m_Vec8D8.m_Size; ++i) {
        delete m_Vec8D8.m_Memory.m_pMemory[i];
    }
    m_Vec8D8.Purge();
    if (m_pVec930) {
        delete m_pVec930;
        m_pVec930 = nullptr;
    }
}
