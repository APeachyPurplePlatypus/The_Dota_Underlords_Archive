// src: guess - CUtlVector<TalentEntry_t*>::PurgeAndDeleteElements (5 chunks, 350 B; purges underlord talent entries)
//   server.dll @ 0x1f3850 (12B) + 0x1f385c (18B) + 0x1f386e (261B) + 0x1f3973 (16B) + 0x1f3983 (43B)
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

struct TalentEntry_t {
    uint64_t m_uField00;            // +0x00
    uint64_t m_uField08;            // +0x08
    CUtlString m_strName;           // +0x10
    CUtlVector<uint64_t> m_vec1;    // +0x18
    CUtlVector<uint64_t> m_vec2;    // +0x30
    uint64_t m_uField48;            // +0x48
    uint64_t m_uField50;            // +0x50
    uint64_t m_uField58;            // +0x58
    uint64_t m_uField60;            // +0x60
};

static_assert(sizeof(TalentEntry_t) == 0x68, "TalentEntry_t size");

struct TalentEntryVec_t {
    CUtlVector<TalentEntry_t*> m_vec;
    void PurgeAndDelete();
};

void TalentEntryVec_t::PurgeAndDelete() {
    for (int i = 0; i < m_vec.Count(); ++i) {
        delete m_vec[i];
    }
    m_vec.Purge();
}