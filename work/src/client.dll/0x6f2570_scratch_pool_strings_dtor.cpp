// src: guess - destructor of container owning CUtlScratchMemoryPool, CMemoryStack*, CUtlStrings, and CUtlVectors
// client.dll:0x6f2570 (512 B, build 552)

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/memstack.h"
#include "source2/tier1/utlscratchmemory.h"

struct NamedBlockEntry50 {
    CUtlString m_Name;      // +0x00
    uint64_t m_nField08;    // +0x08
    uint64_t m_nField10;    // +0x10
    uint64_t m_nField18;    // +0x18
    uint64_t m_nField20;    // +0x20
    uint64_t m_nField28;    // +0x28
    uint64_t m_nField30;    // +0x30
    uint64_t m_nField38;    // +0x38
    uint64_t m_nField40;    // +0x40
    uint64_t m_nField48;    // +0x48
};
static_assert(sizeof(NamedBlockEntry50) == 0x50, "NamedBlockEntry50");

struct OwnedMemStackSlot {
    CMemoryStack* m_pMemStack; // +0x00
    int m_nField08;            // +0x08

    ~OwnedMemStackSlot() {
        if (m_pMemStack) {
            delete m_pMemStack;
        }
        m_pMemStack = nullptr;
        m_nField08 = 0;
    }
};

struct ScratchPoolStringsOwner {
    uint64_t m_nField00;                    // +0x00
    CUtlVector<void*> m_Vec08;              // +0x08
    uint64_t m_nField20;                    // +0x20
    CUtlString m_Str28;                     // +0x28
    CUtlString m_Str30;                     // +0x30
    CUtlString m_Str38;                     // +0x38
    CUtlString m_Str40;                     // +0x40
    CUtlString m_Str48;                     // +0x48
    CUtlString m_Str50;                     // +0x50
    uint64_t m_nField58;                    // +0x58
    CUtlString m_Str60;                     // +0x60
    uint64_t m_nField68;                    // +0x68
    CUtlString m_Str70;                     // +0x70
    uint64_t m_nField78;                    // +0x78
    uint64_t m_nField80;                    // +0x80
    OwnedMemStackSlot m_MemStack;           // +0x88
    uint64_t m_nField98;                    // +0x98
    uint64_t m_nFieldA0;                    // +0xa0
    uint64_t m_nFieldA8;                    // +0xa8
    CUtlString m_StrB0;                     // +0xb0
    CUtlVector<NamedBlockEntry50> m_Entries; // +0xb8
    uint64_t m_nFieldD0;                    // +0xd0
    uint64_t m_nFieldD8;                    // +0xd8
    CUtlScratchMemoryPool m_Pool;           // +0xe0
    CUtlString m_StrF0;                     // +0xf0

    ~ScratchPoolStringsOwner();
};
static_assert(offsetof(ScratchPoolStringsOwner, m_Vec08) == 0x08, "m_Vec08");
static_assert(offsetof(ScratchPoolStringsOwner, m_Str28) == 0x28, "m_Str28");
static_assert(offsetof(ScratchPoolStringsOwner, m_Str60) == 0x60, "m_Str60");
static_assert(offsetof(ScratchPoolStringsOwner, m_Str70) == 0x70, "m_Str70");
static_assert(offsetof(ScratchPoolStringsOwner, m_MemStack) == 0x88, "m_MemStack");
static_assert(offsetof(ScratchPoolStringsOwner, m_StrB0) == 0xb0, "m_StrB0");
static_assert(offsetof(ScratchPoolStringsOwner, m_Entries) == 0xb8, "m_Entries");
static_assert(offsetof(ScratchPoolStringsOwner, m_Pool) == 0xe0, "m_Pool");
static_assert(offsetof(ScratchPoolStringsOwner, m_StrF0) == 0xf0, "m_StrF0");

ScratchPoolStringsOwner::~ScratchPoolStringsOwner() {
}
