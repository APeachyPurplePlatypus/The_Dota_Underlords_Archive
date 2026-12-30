#pragma once

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: guess - only the string compared with "script" is accessed in this record.
// The other fields are private to the Perforce provider.
struct P4FileRevision {
    unsigned char m_BeforeUser[0x20];
    CUtlString m_User;
    unsigned char m_AfterUser[0x10];
};
static_assert(offsetof(P4FileRevision, m_User) == 0x20, "P4 user offset");
static_assert(sizeof(P4FileRevision) == 0x38, "P4 revision stride");

// src: guess - CP4File queries this interface with a filename and two path options.
class IP4 {
public:
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Slot6() = 0;
    virtual void Slot7() = 0;
    virtual void Slot8() = 0;
    virtual void Slot9() = 0;
    virtual void Slot10() = 0;
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void Slot14() = 0;
    virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void Slot17() = 0;
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual const CUtlVector<P4FileRevision>& GetFileHistory(const char* filename, bool isDirectory, int limit) = 0;
};

extern IP4* g_pP4; // src: guess - also used by CP4File at client.dll 0xc23300
