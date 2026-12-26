// src: RTTI (.?AVCKeyBindQueuedCommands@@, .?AVCLogicRelay@@, .?AVCBaseRecipeComponent@CEconTool_ItemDynamicRecipe@@,
//      .?AVC_Team@@, .?AVIGameSystem@@, .?AVCSceneObject@@, .?AVIGenericInterface@@)
// client.dll r44 ??_G batch 2 (4 functions, 870 B, build 552)
//   0x6ba3e0 (195 B) - CKeyBindQueuedCommands::??_G
//   0x736b80 (189 B) - CLogicRelay::??_G
//   0x91b160 (166 B) - CBaseRecipeComponent::??_G
//   0x8106a0 (320 B) - C_Team::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/tier0_memalloc.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

template <class T>
struct SimpleUtlMemory {
    T* m_pMemory;               // +0x00
    int32_t m_nAllocationCount; // +0x08
    int32_t m_nGrowSize;        // +0x0c

    bool IsExternallyAllocated() const { return (m_nGrowSize & 0xc0000000) != 0; }

    void Purge() {
        if (!IsExternallyAllocated()) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    ~SimpleUtlMemory() { Purge(); }
};

template <class T>
struct SimpleUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_Pad04;             // +0x04 // RULE-EXCEPTION: filler-member, alignment before m_Memory
    SimpleUtlMemory<T> m_Memory;  // +0x08

    void Purge() {
        m_Size = 0;
        m_Memory.Purge();
    }

    ~SimpleUtlVector() {
        Purge();
    }
};
static_assert(sizeof(SimpleUtlVector<int>) == 0x18, "SimpleUtlVector size");

struct SimpleUtlString {
    char* m_pString; // +0x00

    void Purge(); // src: client.dll:0xaf4d00

    ~SimpleUtlString() {
        if (m_pString) {
            Purge();
        }
    }
};

struct SimpleUtlStringVector {
    int32_t m_Size;                        // +0x00
    uint32_t m_Pad04;                      // +0x04 // RULE-EXCEPTION: filler-member, alignment before m_Memory
    SimpleUtlMemory<SimpleUtlString> m_Memory; // +0x08

    void PurgeAndDeleteElements() {
        for (int32_t i = m_Size - 1; i >= 0; --i) {
            m_Memory.m_pMemory[i].~SimpleUtlString();
        }
        m_Size = 0;
        m_Memory.Purge();
    }

    ~SimpleUtlStringVector() {
        PurgeAndDeleteElements();
    }
};
static_assert(sizeof(SimpleUtlStringVector) == 0x18, "SimpleUtlStringVector size");

struct SimpleLeanVector {
    void* m_pMemory;               // +0x00
    uint16_t m_nCount;             // +0x08
    uint16_t m_nCapacityAndFlags;  // +0x0a
    uint32_t m_Pad0c;              // +0x0c // RULE-EXCEPTION: filler-member, alignment

    ~SimpleLeanVector() {
        if (m_nCapacityAndFlags & 1) {
            g_pMemAlloc->Free(m_pMemory);
            m_nCapacityAndFlags &= static_cast<uint16_t>(~1u);
        }
        m_pMemory = nullptr;
        m_nCount = 0;
    }
};
static_assert(sizeof(SimpleLeanVector) == 0x10, "SimpleLeanVector size");

// ============================================================================
// 1. CKeyBindQueuedCommands (client.dll:0x6ba3e0, 195 B, sizeof=0x38)
// ============================================================================
class IGameSystem {
public:
    virtual ~IGameSystem() {}
    uint64_t m_Opaque08; // +0x08 // RULE-EXCEPTION: filler-member, opaque IGameSystem field
};

class CKeyBindQueuedCommands : public IGameSystem {
public:
    CKeyBindQueuedCommands();
    virtual ~CKeyBindQueuedCommands() = default;

    uint64_t m_Opaque10;                  // +0x10 // RULE-EXCEPTION: filler-member, opaque prefix before +0x18
    SimpleUtlStringVector m_Commands;     // +0x18
    uint64_t m_Opaque30;                  // +0x30 // RULE-EXCEPTION: filler-member, opaque tail
};
static_assert(offsetof(CKeyBindQueuedCommands, m_Commands) == 0x18, "m_Commands");
static_assert(sizeof(CKeyBindQueuedCommands) == 0x38, "CKeyBindQueuedCommands size");

CKeyBindQueuedCommands::CKeyBindQueuedCommands() {}

// ============================================================================
// 2. CLogicRelay (client.dll:0x736b80, 189 B, sizeof=0x530)
// ============================================================================
class C_BaseEntityBase {
public:
    virtual ~C_BaseEntityBase(); // src: client.dll:0x7c4ba0
    uint8_t m_Opaque08[0x4d0]; // +0x08..+0x4d8 // RULE-EXCEPTION: filler-member, opaque C_BaseEntity prefix
};

class CLogicRelay : public C_BaseEntityBase {
public:
    CLogicRelay();
    virtual ~CLogicRelay() = default;

    uint8_t m_Opaque4d8[0x18];   // +0x4d8..+0x4f0 // RULE-EXCEPTION: filler-member, opaque relay prefix
    SimpleLeanVector m_Vec4f0;   // +0x4f0
    uint8_t m_Opaque500[0x18];   // +0x500..+0x518 // RULE-EXCEPTION: filler-member, opaque relay mid
    SimpleLeanVector m_Vec518;   // +0x518
    uint64_t m_Opaque528;        // +0x528 // RULE-EXCEPTION: filler-member, opaque relay tail
};
static_assert(offsetof(CLogicRelay, m_Vec4f0) == 0x4f0, "m_Vec4f0");
static_assert(offsetof(CLogicRelay, m_Vec518) == 0x518, "m_Vec518");
static_assert(sizeof(CLogicRelay) == 0x530, "CLogicRelay size");

CLogicRelay::CLogicRelay() {}

// ============================================================================
// 3. CEconTool_ItemDynamicRecipe::CBaseRecipeComponent (client.dll:0x91b160, 166 B, sizeof=0x68)
// ============================================================================
struct RecipeSubObject {
    uint8_t m_Opaque00[0x20]; // +0x00..+0x20 // RULE-EXCEPTION: filler-member, opaque subobject body
    ~RecipeSubObject();       // src: client.dll:0x922d40
};

class CEconTool_ItemDynamicRecipe {
public:
    class CBaseRecipeComponent {
    public:
        virtual ~CBaseRecipeComponent();

        uint8_t m_Opaque08[0x10];            // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque prefix
        SimpleUtlVector<uint64_t> m_Vec18;   // +0x18
        uint8_t m_Opaque30[0x18];            // +0x30..+0x48 // RULE-EXCEPTION: filler-member, opaque mid
        RecipeSubObject m_Sub48;             // +0x48
    };
};
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_Vec18) == 0x18, "m_Vec18");
static_assert(offsetof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent, m_Sub48) == 0x48, "m_Sub48");
static_assert(sizeof(CEconTool_ItemDynamicRecipe::CBaseRecipeComponent) == 0x68, "CBaseRecipeComponent size");

CEconTool_ItemDynamicRecipe::CBaseRecipeComponent::~CBaseRecipeComponent() {}

// ============================================================================
// 5. C_Team (client.dll:0x8106a0, 320 B, sizeof=0x588)
// ============================================================================
class IPredictionCopyable {
public:
    virtual void PredictionCopyable_Slot0();
};

class IParticlePropertyOuter {
public:
    virtual void ParticlePropertyOuter_Slot0();
};

class C_BaseEntity {
public:
    virtual ~C_BaseEntity(); // src: client.dll:0x7c4ba0
    uint8_t m_Opaque08[0x30]; // +0x08..+0x38 // RULE-EXCEPTION: filler-member, opaque entity prefix
};

class C_BaseEntityTeam : public C_BaseEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint8_t m_Opaque48[0x490]; // +0x48..+0x4d8 // RULE-EXCEPTION: filler-member, opaque entity body
};
static_assert(sizeof(C_BaseEntityTeam) == 0x4d8, "C_BaseEntityTeam size");

template <class T>
struct GlobalUtlVector {
    int32_t m_Size;               // +0x00
    uint32_t m_Pad04;             // +0x04 // RULE-EXCEPTION: filler-member, alignment
    SimpleUtlMemory<T> m_Memory;  // +0x08

    int Find(const T& elem) const {
        for (int i = 0; i < m_Size; ++i) {
            if (m_Memory.m_pMemory[i] == elem) {
                return i;
            }
        }
        return -1;
    }

    void Remove(int elem) {
        int numToMove = m_Size - elem - 1;
        if (numToMove > 0) {
            memmove(&m_Memory.m_pMemory[elem], &m_Memory.m_pMemory[elem + 1], static_cast<size_t>(numToMove) * sizeof(T));
        }
        --m_Size;
    }

    bool FindAndRemove(const T& elem) {
        int i = Find(elem);
        if (i != -1) {
            Remove(i);
            return true;
        }
        return false;
    }
};

class C_Team;
extern GlobalUtlVector<C_Team*> g_Teams; // src: client.dll:0x115abd8

class C_Team : public C_BaseEntityTeam {
public:
    virtual ~C_Team();

    SimpleUtlVector<uint64_t> m_Players; // +0x4d8
    uint8_t m_Opaque4f0[0x98];           // +0x4f0..+0x588 // RULE-EXCEPTION: filler-member, opaque C_Team tail
};
static_assert(offsetof(C_Team, m_Players) == 0x4d8, "m_Players");
static_assert(sizeof(C_Team) == 0x588, "C_Team size");

C_Team::~C_Team() {
    g_Teams.FindAndRemove(this);
}
