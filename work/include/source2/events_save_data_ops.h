#pragma once
// src: RTTI (.?AVCEventsSaveDataOps@@ in server.dll & client.dll);
//      disasm server.dll:0xb34a80 & client.dll:0xa6b370 (136 B x2 = 272 B, exact-refs, entity2 >= 0xb0fe80, zero /d2).
// Canonical Source 2 CEventsSaveDataOps header.

#include <stddef.h>
#include <stdint.h>

struct EventAction_t {
    uint8_t m_OpaqueAction[0x30]; // +0x00..+0x30 // RULE-EXCEPTION: filler-member, opaque EventAction_t payload before m_pNext (+0x30)
    EventAction_t* m_pNext;       // +0x30
};
static_assert(offsetof(EventAction_t, m_pNext) == 0x30, "EventAction_t::m_pNext offset");

struct CBaseEntityOutput {
    virtual ~CBaseEntityOutput();
    virtual bool HasExtraState(); // slot 1 (+0x08)
    EventAction_t* m_ActionList;  // +0x08

    int NumberOfElements() const {
        int nCount = 0;
        for (EventAction_t* pAct = m_ActionList; pAct != nullptr; pAct = pAct->m_pNext) {
            ++nCount;
        }
        return nCount;
    }
};
static_assert(offsetof(CBaseEntityOutput, m_ActionList) == 0x08, "CBaseEntityOutput::m_ActionList offset");

struct EventTypeDesc_t {
    uint8_t m_OpaqueHead[0x14]; // +0x00..+0x14 // RULE-EXCEPTION: filler-member, opaque typedescription_t prefix before fieldSize (+0x14)
    uint16_t m_nFieldSize;      // +0x14
    uint8_t m_OpaqueMid[0x2a];  // +0x16..+0x40 // RULE-EXCEPTION: filler-member, opaque typedescription_t fields before fieldStride (+0x40)
    int32_t m_nFieldStride;     // +0x40
};
static_assert(offsetof(EventTypeDesc_t, m_nFieldSize) == 0x14, "EventTypeDesc_t::m_nFieldSize offset");
static_assert(offsetof(EventTypeDesc_t, m_nFieldStride) == 0x40, "EventTypeDesc_t::m_nFieldStride offset");

struct EventsSaveFieldInfo_t {
    void* m_pField;               // +0x00
    void* m_pOwner;               // +0x08
    EventTypeDesc_t* m_pTypeDesc; // +0x10
};
static_assert(offsetof(EventsSaveFieldInfo_t, m_pTypeDesc) == 0x10, "EventsSaveFieldInfo_t::m_pTypeDesc offset");

class CEventsSaveDataOps {
public:
    virtual bool IsEmpty(const EventsSaveFieldInfo_t& fieldInfo); // src: server.dll:0xb34a80, client.dll:0xa6b370
};
