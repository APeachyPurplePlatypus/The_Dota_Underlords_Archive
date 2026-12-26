// src: server.dll:0x40ad20: the implicit copy constructor of a record of six strings between flags, copied into a heap object
//      by its only caller (server.dll:0x72ca74). guess: type and member names.
#include "source2/tier1/utlstring.h"

struct StringRecord_t {
    StringRecord_t(const StringRecord_t& other);

    bool m_bFlag00;     // +0x00
    CUtlString m_sUnk08;
    CUtlString m_sUnk10;
    CUtlString m_sUnk18;
    CUtlString m_sUnk20;
    CUtlString m_sUnk28;
    CUtlString m_sUnk30;
    bool m_bFlag38;     // +0x38
    bool m_bFlag39;     // +0x39
};
static_assert(sizeof(StringRecord_t) == 0x40, "StringRecord_t size");

// server.dll:0x40ad20
StringRecord_t::StringRecord_t(const StringRecord_t& other) = default;
