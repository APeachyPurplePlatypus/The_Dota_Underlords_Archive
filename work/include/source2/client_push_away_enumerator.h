#pragma once
// src: RTTI (.?AVCPushAwayEnumerator@@ in client.dll:0x867960)
// Canonical Source 2 CPushAwayEnumerator header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

struct CPushAwayEntityInfo {
    uint8_t m_Opaque00[0x56]; // +0x00..+0x56 // RULE-EXCEPTION: filler-member, opaque entity info prefix before m_nCategory (+0x56)
    uint8_t m_nCategory;      // +0x56
};
static_assert(offsetof(CPushAwayEntityInfo, m_nCategory) == 0x56, "CPushAwayEntityInfo::m_nCategory");

class IPushAwayEntity {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26();
    virtual CPushAwayEntityInfo* GetEntityInfo(); // slot 27 (+0xd8)
};

class CPushAwayEnumerator {
public:
    uint64_t m_nReserved00;       // +0x00
    IPushAwayEntity** m_ppEnts;   // +0x08
    int32_t m_nCount;             // +0x10
    int32_t m_nMaxCount;          // +0x14

    int32_t EnumElement(IPushAwayEntity* pEntity); // src: client.dll:0x867960
};
static_assert(offsetof(CPushAwayEnumerator, m_ppEnts) == 0x08, "CPushAwayEnumerator::m_ppEnts");
static_assert(offsetof(CPushAwayEnumerator, m_nCount) == 0x10, "CPushAwayEnumerator::m_nCount");
static_assert(offsetof(CPushAwayEnumerator, m_nMaxCount) == 0x14, "CPushAwayEnumerator::m_nMaxCount");
