// src: RTTI (.?AVC_AI_BaseNPC@@)
// client.dll r47 (build 552):
//   0x7bee30 (296 B) - C_AI_BaseNPC::??_G

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlvector.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

struct AINPCEntry {
    uint64_t m_Opaque00; // +0x00 // RULE-EXCEPTION: filler-member, opaque entry
};

class C_AI_BaseNPCBase {
public:
    virtual ~C_AI_BaseNPCBase(); // src: client.dll:0x7c0a90
    uint8_t m_Opaque08[0xba8]; // +0x08..+0xbb0 // RULE-EXCEPTION: filler-member, opaque base NPC body
};
static_assert(sizeof(C_AI_BaseNPCBase) == 0xbb0, "C_AI_BaseNPCBase size");

class C_AI_BaseNPC : public C_AI_BaseNPCBase {
public:
    CUtlVector<AINPCEntry> m_Vec1; // +0xbb0
    CUtlVector<AINPCEntry> m_Vec2; // +0xbc8
    uint8_t m_OpaqueBE0[0x30];     // +0xbe0..+0xc10 // RULE-EXCEPTION: filler-member, opaque NPC tail

    C_AI_BaseNPC();
    virtual ~C_AI_BaseNPC() override = default;
};
static_assert(offsetof(C_AI_BaseNPC, m_Vec1) == 0xbb0, "m_Vec1");
static_assert(offsetof(C_AI_BaseNPC, m_Vec2) == 0xbc8, "m_Vec2");
static_assert(sizeof(C_AI_BaseNPC) == 0xc10, "C_AI_BaseNPC size");

C_AI_BaseNPC::C_AI_BaseNPC() {}
