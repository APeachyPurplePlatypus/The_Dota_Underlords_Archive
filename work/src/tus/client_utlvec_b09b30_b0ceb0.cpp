// src: guess - CUtlVector<EntryB09_t>::AddToTail / InsertBefore (client.dll:0xb09b30, 0xb0ceb0)
#include <cstdint>
#include "source2/tier1/utlvector.h"

extern uint32_t g_nEntryB09Default;

struct StatePair_t {
    uint32_t m_uState;
    uint32_t m_uDefault;
    uint64_t m_uAux;
    StatePair_t() : m_uState(0), m_uDefault(0), m_uAux(0) {}
};

struct EntryB09_t {
    int64_t m_nIdA;
    uint32_t m_uFlags;
    CUtlVector<void*> m_vecA;
    int64_t m_nIdB;
    int64_t m_nIdC;
    uint64_t m_uKey;
    StatePair_t m_state;
    uint8_t m_bActive;
    CUtlVector<void*> m_vecB;

    EntryB09_t() : m_vecA(), m_state(), m_vecB() {
        m_uFlags = 0;
        m_uKey = 0;
        m_nIdA = -1;
        m_nIdB = -1;
        m_nIdC = -1;
        m_state.m_uDefault = g_nEntryB09Default;
        m_bActive = 0;
    }
};
static_assert(sizeof(EntryB09_t) == 0x70, "EntryB09_t size");

template int CUtlVector<EntryB09_t>::AddToTail();
template int CUtlVector<EntryB09_t>::InsertBefore(int);
