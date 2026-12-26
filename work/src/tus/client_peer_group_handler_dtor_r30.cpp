// src: RTTI (.?AVIPeerGroupHandler@@ at client.dll:0xe7d530)
// client.dll:0x7fba70 (401 B, build 552) - CPeerGroupHandlerBase::~CPeerGroupHandlerBase

#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

extern void PeerGroupSub20_Clear(void* pSub); // src: client.dll:0x2eac80

struct PeerGroupSub20_t {
    uint64_t m_nField00;          // +0x00
    CUtlMemory<uint8_t> m_Memory; // +0x08..+0x17

    ~PeerGroupSub20_t() {
        PeerGroupSub20_Clear(this);
    }
};
static_assert(sizeof(PeerGroupSub20_t) == 0x18, "PeerGroupSub20_t");

class IPeerGroupHandler {
public:
    virtual ~IPeerGroupHandler() {}

    uint64_t m_nField08[3];   // +0x08..+0x1f
    PeerGroupSub20_t m_Sub20; // +0x20..+0x37
};
static_assert(offsetof(IPeerGroupHandler, m_Sub20) == 0x20, "m_Sub20");
static_assert(sizeof(IPeerGroupHandler) == 0x38, "IPeerGroupHandler");

class __declspec(novtable) CPeerGroupHandlerDerived : public IPeerGroupHandler {
public:
    ~CPeerGroupHandlerDerived() override;

    uint64_t m_nField38[4];       // +0x38..+0x57
    CUtlVector<uint8_t> m_Vec58;  // +0x58..+0x6f
    uint64_t m_nField70[2];       // +0x70..+0x7f
    CUtlVector<uint8_t> m_Vec80;  // +0x80..+0x97
    CUtlVector<uint8_t> m_Vec98;  // +0x98..+0xaf
};
static_assert(offsetof(CPeerGroupHandlerDerived, m_Vec58) == 0x58, "m_Vec58");
static_assert(offsetof(CPeerGroupHandlerDerived, m_Vec80) == 0x80, "m_Vec80");
static_assert(offsetof(CPeerGroupHandlerDerived, m_Vec98) == 0x98, "m_Vec98");

CPeerGroupHandlerDerived::~CPeerGroupHandlerDerived() {
}
