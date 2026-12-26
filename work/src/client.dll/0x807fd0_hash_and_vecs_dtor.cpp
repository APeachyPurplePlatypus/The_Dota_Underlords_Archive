// src: guess - destructor of container struct owning 3 CUtlVectors and 1 CUtlHashtable
// client.dll:0x807fd0 (487 B, build 552)

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/tier1/utlvector.h"

struct HashEntry16 {
    int m_nFlag;
    uint32_t m_nKey;
    uint64_t m_nValue;
};
static_assert(sizeof(HashEntry16) == 0x10, "HashEntry16");

struct SimpleHashtable16 {
    CUtlMemory<HashEntry16> m_Table;
    int m_nCount;
    int m_nReserved;

    static int InvalidFlag() { return static_cast<int>(0x80000000); }

    void RemoveAll() {
        int nRemaining = m_nCount;
        if (nRemaining) {
            intptr_t i = m_Table.NumAllocated() - 1;
            if (i >= 0) {
                HashEntry16* p = m_Table.Base() + i;
                do {
                    if (p->m_nFlag >= 0) {
                        p->m_nFlag = InvalidFlag();
                        if (--nRemaining == 0) {
                            break;
                        }
                    }
                    --p;
                    --i;
                } while (i >= 0);
            }
            m_nCount = 0;
        }
    }

    ~SimpleHashtable16() {
        RemoveAll();
    }
};

struct HashAndVecsOwner {
    void* m_pOwner00;               // +0x00
    uint64_t m_nField08;            // +0x08
    uint64_t m_nField10;            // +0x10
    uint64_t m_nField18;            // +0x18
    uint64_t m_nField20;            // +0x20
    uint64_t m_nField28;            // +0x28
    uint64_t m_nField30;            // +0x30
    uint64_t m_nField38;            // +0x38
    uint64_t m_nField40;            // +0x40
    uint64_t m_nField48;            // +0x48
    uint64_t m_nField50;            // +0x50
    uint64_t m_nField58;            // +0x58
    uint64_t m_nField60;            // +0x60
    uint64_t m_nField68;            // +0x68
    uint64_t m_nField70;            // +0x70
    CUtlVector<void*> m_Vec78;      // +0x78
    CUtlVector<void*> m_Vec90;      // +0x90
    CUtlVector<void*> m_VecA8;      // +0xa8
    SimpleHashtable16 m_TableC0;    // +0xc0

    ~HashAndVecsOwner();
};
static_assert(offsetof(HashAndVecsOwner, m_Vec78) == 0x78, "m_Vec78");
static_assert(offsetof(HashAndVecsOwner, m_Vec90) == 0x90, "m_Vec90");
static_assert(offsetof(HashAndVecsOwner, m_VecA8) == 0xa8, "m_VecA8");
static_assert(offsetof(HashAndVecsOwner, m_TableC0) == 0xc0, "m_TableC0");

HashAndVecsOwner::~HashAndVecsOwner() {
}
