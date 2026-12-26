// src: RTTI (.?AVCPhysicsGameSystem@@, .?AUPhysicsWorld_t@CPhysicsGameSystem@@) - two-pass world step (client.dll:0x2b8d20, 232 B)
// Canonical game recipe: --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlmemory.h"

// src: guess - physics world virtual subset exposing slots at +0x3b8 (0x77) and +0x3c0 (0x78)
class IPhysicsWorld_2b8d20 {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot0a() = 0; virtual void Slot0b() = 0;
    virtual void Slot0c() = 0; virtual void Slot0d() = 0; virtual void Slot0e() = 0; virtual void Slot0f() = 0;
    virtual void Slot10() = 0; virtual void Slot11() = 0; virtual void Slot12() = 0; virtual void Slot13() = 0;
    virtual void Slot14() = 0; virtual void Slot15() = 0; virtual void Slot16() = 0; virtual void Slot17() = 0;
    virtual void Slot18() = 0; virtual void Slot19() = 0; virtual void Slot1a() = 0; virtual void Slot1b() = 0;
    virtual void Slot1c() = 0; virtual void Slot1d() = 0; virtual void Slot1e() = 0; virtual void Slot1f() = 0;
    virtual void Slot20() = 0; virtual void Slot21() = 0; virtual void Slot22() = 0; virtual void Slot23() = 0;
    virtual void Slot24() = 0; virtual void Slot25() = 0; virtual void Slot26() = 0; virtual void Slot27() = 0;
    virtual void Slot28() = 0; virtual void Slot29() = 0; virtual void Slot2a() = 0; virtual void Slot2b() = 0;
    virtual void Slot2c() = 0; virtual void Slot2d() = 0; virtual void Slot2e() = 0; virtual void Slot2f() = 0;
    virtual void Slot30() = 0; virtual void Slot31() = 0; virtual void Slot32() = 0; virtual void Slot33() = 0;
    virtual void Slot34() = 0; virtual void Slot35() = 0; virtual void Slot36() = 0; virtual void Slot37() = 0;
    virtual void Slot38() = 0; virtual void Slot39() = 0; virtual void Slot3a() = 0; virtual void Slot3b() = 0;
    virtual void Slot3c() = 0; virtual void Slot3d() = 0; virtual void Slot3e() = 0; virtual void Slot3f() = 0;
    virtual void Slot40() = 0; virtual void Slot41() = 0; virtual void Slot42() = 0; virtual void Slot43() = 0;
    virtual void Slot44() = 0; virtual void Slot45() = 0; virtual void Slot46() = 0; virtual void Slot47() = 0;
    virtual void Slot48() = 0; virtual void Slot49() = 0; virtual void Slot4a() = 0; virtual void Slot4b() = 0;
    virtual void Slot4c() = 0; virtual void Slot4d() = 0; virtual void Slot4e() = 0; virtual void Slot4f() = 0;
    virtual void Slot50() = 0; virtual void Slot51() = 0; virtual void Slot52() = 0; virtual void Slot53() = 0;
    virtual void Slot54() = 0; virtual void Slot55() = 0; virtual void Slot56() = 0; virtual void Slot57() = 0;
    virtual void Slot58() = 0; virtual void Slot59() = 0; virtual void Slot5a() = 0; virtual void Slot5b() = 0;
    virtual void Slot5c() = 0; virtual void Slot5d() = 0; virtual void Slot5e() = 0; virtual void Slot5f() = 0;
    virtual void Slot60() = 0; virtual void Slot61() = 0; virtual void Slot62() = 0; virtual void Slot63() = 0;
    virtual void Slot64() = 0; virtual void Slot65() = 0; virtual void Slot66() = 0; virtual void Slot67() = 0;
    virtual void Slot68() = 0; virtual void Slot69() = 0; virtual void Slot6a() = 0; virtual void Slot6b() = 0;
    virtual void Slot6c() = 0; virtual void Slot6d() = 0; virtual void Slot6e() = 0; virtual void Slot6f() = 0;
    virtual void Slot70() = 0; virtual void Slot71() = 0; virtual void Slot72() = 0; virtual void Slot73() = 0;
    virtual void Slot74() = 0; virtual void Slot75() = 0; virtual void Slot76() = 0;
    virtual void FinishStep() = 0; // slot 0x77 (+0x3b8)
    virtual void BeginStep() = 0;  // slot 0x78 (+0x3c0)
};

// src: RTTI (.?AUPhysicsWorld_t@CPhysicsGameSystem@@)
struct PhysicsWorldEntry_2b8d20 {
    uint64_t m_nKey;
    void* m_pVtable;
    IPhysicsWorld_2b8d20* m_pWorld; // +0x10 inside entry (+0x18 inside RBNode)
    uint64_t m_aFields[2];
};
static_assert(sizeof(PhysicsWorldEntry_2b8d20) == 0x28, "PhysicsWorldEntry_2b8d20 size");

template <class I>
struct RBLinks_2b8d20 {
    I m_Left;
    I m_Right;
    I m_Parent;
    I m_Tag;
};

template <class T, class I>
struct RBNode_2b8d20 : public RBLinks_2b8d20<I> {
    T m_Data;
};

template <class T, class I = unsigned short>
struct RBTreePhysicsWorld_2b8d20 {
    typedef CUtlMemory<RBNode_2b8d20<T, I>, I> Mem_t;

    void* m_pLessFunc;
    Mem_t m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename Mem_t::Iterator_t m_LastAlloc;

    static I InvalidIndex() { return static_cast<I>(~0); }
    I MaxElement() const { return static_cast<I>(m_Elements.NumAllocated()); }
    I LeftChild(I i) const { return (i != InvalidIndex()) ? m_Elements[i].m_Left : InvalidIndex(); }

    bool IsValidIndex(I i) const {
        if (!m_Elements.IsIdxValid(i)) {
            return false;
        }
        if (m_Elements.IsIdxAfter(i, m_LastAlloc)) {
            return false;
        }
        return LeftChild(i) != i;
    }
};

// src: RTTI (.?AVCPhysicsGameSystem@@)
class CPhysicsGameSystem {
public:
    uint8_t m_bBase[0x68];
    RBTreePhysicsWorld_2b8d20<PhysicsWorldEntry_2b8d20, uint16_t> m_WorldMap; // +0x68

    // src: RTTI (.?AVCPhysicsGameSystem@@) - client.dll:0x2b8d20 (232 B)
    void UpdateAllWorlds();
};
static_assert(offsetof(CPhysicsGameSystem, m_WorldMap.m_Elements.m_pMemory) == 0x70, "m_pMemory");
static_assert(offsetof(CPhysicsGameSystem, m_WorldMap.m_Elements.m_nAllocationCount) == 0x78, "m_nAllocationCount");
static_assert(offsetof(CPhysicsGameSystem, m_WorldMap.m_LastAlloc) == 0x86, "m_LastAlloc");

void CPhysicsGameSystem::UpdateAllWorlds() {
    for (uint16_t i = 0; i < m_WorldMap.MaxElement(); ++i) {
        if (m_WorldMap.IsValidIndex(i)) {
            m_WorldMap.m_Elements[i].m_Data.m_pWorld->BeginStep();
        }
    }
    for (uint16_t i = 0; i < m_WorldMap.MaxElement(); ++i) {
        if (m_WorldMap.IsValidIndex(i)) {
            m_WorldMap.m_Elements[i].m_Data.m_pWorld->FinishStep();
        }
    }
}
