// src: RTTI (derived from C_BaseFlex client.dll:0x7d31b0)
// client.dll:0x8e05a0 (345 B, build 552) - guess: CBaseFlexDerivedDtor::~CBaseFlexDerivedDtor

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier0_memalloc.h"

template <class T>
struct FdUtlMemory {
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    T* m_pMemory;           // +0x00
    int m_nAllocationCount; // +0x08
    int m_nGrowSize;        // +0x0c

    ~FdUtlMemory() { Purge(); }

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
struct FdUtlVector {
    int m_Size;               // +0x00
    FdUtlMemory<T> m_Memory;  // +0x08

    ~FdUtlVector() {
        m_Size = 0;
        m_Memory.Purge();
    }
};
static_assert(sizeof(FdUtlVector<void*>) == 0x18, "FdUtlVector");

struct FdChunk64 {
    uint64_t a, b, c, d, e, f, g, h;
};
struct FdChunk512 {
    FdChunk64 c0, c1, c2, c3, c4, c5, c6, c7;
};

class IHandleEntity {
public:
    virtual void HandleEntityAnchor() {}
    uint64_t m_nBase08[6]; // +0x08..+0x37
};
class IPredictionCopyable {
public:
    virtual void PredictionCopyableAnchor() {}
};
class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuterAnchor() {}
    FdChunk512 m_Lo048;
    FdChunk512 m_Mid248;
    FdChunk512 m_Mid448;
    FdChunk512 m_Hi648;
    FdChunk64 m_Tail848;
    uint64_t m_nTail888;
    uint64_t m_nTail890;
};
class IBoneTransformOverride {
public:
    virtual void BoneTransformOverrideAnchor() {}
    FdChunk64 m_Bone8A0;
    FdChunk64 m_Bone8E0;
    FdChunk64 m_Bone920;
    FdChunk64 m_Bone960;
    FdChunk64 m_Bone9A0;
    FdChunk64 m_Bone9E0;
    uint64_t m_nBoneA20[7];
};
static_assert(sizeof(IBoneTransformOverride) == 0x1c0, "IBoneTransformOverride");

class C_BaseFlex
    : public IHandleEntity
    , public IPredictionCopyable
    , public IParticlePropertyOuter
    , public IBoneTransformOverride {
public:
    ~C_BaseFlex(); // src: client.dll:0x7d31b0
};
static_assert(sizeof(C_BaseFlex) == 0xa58, "C_BaseFlex");

class IExtraBaseA58 {
public:
    virtual void ExtraAnchor() {}
};

struct FdMemberA60 {
    ~FdMemberA60(); // src: client.dll:0x8dbc80
    FdChunk64 m_Data00;
    uint64_t m_nData40[5];
};
static_assert(sizeof(FdMemberA60) == 0x68, "FdMemberA60");

struct FdMemberAC8 {
    ~FdMemberAC8(); // src: client.dll:0x9311b0
    FdChunk64 m_Data00;
    FdChunk64 m_Data40;
    FdChunk64 m_Data80;
    uint64_t m_nDataC0[5];
};
static_assert(sizeof(FdMemberAC8) == 0xe8, "FdMemberAC8");

struct FdTailMemBD8 {
    int m_Size;
    FdUtlMemory<void*> m_Memory;

    void ClearAndPurge() {
        m_Size = 0;
        m_Memory.Purge();
    }
};

class CBaseFlexDerivedDtor
    : public C_BaseFlex
    , public IExtraBaseA58 {
public:
    void HandleEntityAnchor() override {}
    void PredictionCopyableAnchor() override {}
    void ParticlePropertyOuterAnchor() override {}
    void BoneTransformOverrideAnchor() override {}
    void ExtraAnchor() override {}
    ~CBaseFlexDerivedDtor();

    FdMemberA60 m_MemA60;        // +0xa60
    FdMemberAC8 m_MemAC8;        // +0xac8
    FdUtlVector<void*> m_VecBB0; // +0xbb0
    uint64_t m_nGapBC8;          // +0xbc8
    uint64_t m_nGapBD0;          // +0xbd0
    FdUtlVector<void*> m_VecBD8; // +0xbd8
};
static_assert(offsetof(CBaseFlexDerivedDtor, m_MemA60) == 0xa60, "m_MemA60");
static_assert(offsetof(CBaseFlexDerivedDtor, m_MemAC8) == 0xac8, "m_MemAC8");
static_assert(offsetof(CBaseFlexDerivedDtor, m_VecBB0) == 0xbb0, "m_VecBB0");
static_assert(offsetof(CBaseFlexDerivedDtor, m_VecBD8) == 0xbd8, "m_VecBD8");

CBaseFlexDerivedDtor::~CBaseFlexDerivedDtor() {
}
