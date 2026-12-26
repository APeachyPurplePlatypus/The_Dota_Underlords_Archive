// src: guess - Grow CUtlVector<Entry16> to at least nCount via AddToTail loop (server.dll:0xbf8e90, client.dll:0xc1ce00)
#include <cstdint>
#include "source2/tier1/utlvector.h"

struct SAnimEntry16 {
    void* m_pPtr;
    int32_t m_nId;
    uint16_t m_nFlags;
    uint8_t m_nState;
    uint8_t m_nExtra;

    SAnimEntry16() : m_pPtr(nullptr), m_nId(-1), m_nFlags(0), m_nState(0) {}
};

class CAnimEntryOwner {
public:
    uint64_t m_header[3];
    CUtlVector<SAnimEntry16> m_vecEntries;

    void EnsureCount(int nCount) {
        while (m_vecEntries.Count() < nCount) {
            m_vecEntries.AddToTail();
        }
    }
};

void ForceEnsureCount(CAnimEntryOwner* p, int nCount) { p->EnsureCount(nCount); }
