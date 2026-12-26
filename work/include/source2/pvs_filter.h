#pragma once
// src: RTTI (.?AVCPVSFilter@@ in server.dll & client.dll);
//      disasm server.dll:0x766d30 & client.dll:0x743600 (92 B x2 = 184 B, exact-refs).
// Canonical Source 2 CPVSFilter header.

#include <stddef.h>
#include <stdint.h>

struct PVSPlayerSlot_t {
    int32_t m_nVal;
    explicit PVSPlayerSlot_t(int32_t nVal) : m_nVal(nVal) {}
};
static_assert(sizeof(PVSPlayerSlot_t) == 0x04, "PVSPlayerSlot_t size");

class CPVSFilter {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual int GetRecipientCount() const;                      // slot 4 (+0x20)
    virtual PVSPlayerSlot_t GetRecipientIndex(int nSlot) const; // src: server.dll:0x766d30, client.dll:0x743600

    uint8_t m_OpaqueFilter[0x10]; // +0x08..+0x18 // RULE-EXCEPTION: filler-member, opaque CRecipientFilter header before m_pRecipients (+0x18)
    int32_t* m_pRecipients;       // +0x18
};
static_assert(offsetof(CPVSFilter, m_pRecipients) == 0x18, "CPVSFilter::m_pRecipients offset");
