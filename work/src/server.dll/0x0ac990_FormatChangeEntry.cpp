// src: str "%u[%d]", "%u", " path(%u = '%s/')"; guess: FormatChangeEntry (network state change entry formatter)
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/fmtstr.h"

struct CFieldPath;

class CFieldPathPacker {
public:
    CFieldPath* Unpack(CFieldPath* pOut, int32_t nPacked) const; // src: server.dll:0xbfed40
};

extern CFieldPathPacker* g_pFieldPathPacker; // src: server.dll:0x12b6378

static const int32_t s_aInlinePathMasks[6] = { 0x7fc00000, 0x003ff800, 0x000007ff, 0, 0, 0 };
static const int32_t s_aInlinePathShifts[6] = { 22, 11, 0, 0, 0, 0 };

struct CFieldPath {
    union {
        int16_t* m_pHeap;
        int16_t m_aInline[8];
    };
    int16_t m_nCount;
    bool m_bUsingHeap;

    void Unpack(int32_t nPacked) {
        if (nPacked == -1) {
            m_nCount = 1;
            m_aInline[0] = 0x7fff;
            m_bUsingHeap = false;
        } else if (nPacked != 0) {
            if (nPacked >= 0) {
                m_nCount = 0;
                m_bUsingHeap = false;
                int16_t* pDst = m_aInline;
                const int32_t* pMask = s_aInlinePathMasks;
                const int32_t* pShift = s_aInlinePathShifts;
                for (;;) {
                    int32_t nPart = nPacked & *pMask;
                    if (nPart == 0) {
                        break;
                    }
                    *pDst++ = static_cast<int16_t>((nPart >> *pShift) - 1);
                    ++m_nCount;
                    ++pMask;
                    ++pShift;
                }
            } else {
                g_pFieldPathPacker->Unpack(this, nPacked);
            }
        } else {
            m_nCount = 0;
            m_bUsingHeap = false;
        }
    }

    CUtlString FormatPath() const; // src: server.dll:0xbfeed0
};
static_assert(offsetof(CFieldPath, m_nCount) == 0x10, "CFieldPath::m_nCount");
static_assert(offsetof(CFieldPath, m_bUsingHeap) == 0x12, "CFieldPath::m_bUsingHeap");
static_assert(sizeof(CFieldPath) == 0x18, "CFieldPath size");

struct PackedFieldPathList_t {
    union {
        struct {
            uint16_t m_nCount;
            uint16_t m_nAllocated;
            int32_t m_aInline[3];
        };
        struct {
            uint16_t m_nCountHeap;
            uint16_t m_nAllocatedHeap;
            int32_t* m_pHeap;
        };
    };

    const int32_t* Base() const {
        if (m_nAllocated == 0) {
            return nullptr;
        }
        return (m_nAllocated <= 3) ? m_aInline : m_pHeap;
    }
};
static_assert(sizeof(PackedFieldPathList_t) == 0x10, "PackedFieldPathList_t size");
static_assert(offsetof(PackedFieldPathList_t, m_aInline) == 0x04, "PackedFieldPathList_t::m_aInline");
static_assert(offsetof(PackedFieldPathList_t, m_pHeap) == 0x08, "PackedFieldPathList_t::m_pHeap");

struct NetworkVarChangeEntry_t {
    int16_t m_nPathIndex;
    int16_t m_nArrayIndex;
    int32_t m_nOffset : 31;
    uint32_t m_bFlag : 1;
};
static_assert(sizeof(NetworkVarChangeEntry_t) == 0x08, "NetworkVarChangeEntry_t size");

// src: guess - format a network state change entry and optional unpacked field path
CUtlString FormatChangeEntry(const NetworkVarChangeEntry_t* pEntry, const PackedFieldPathList_t* pPaths) {
    CUtlString sResult;
    if (pEntry->m_nArrayIndex >= 0) {
        sResult.Format("%u[%d]", pEntry->m_nOffset, pEntry->m_nArrayIndex);
    } else {
        sResult.Format("%u", pEntry->m_nOffset);
    }

    if (pEntry->m_nPathIndex != -1) {
        CFieldPath path;
        path.Unpack(pPaths->Base()[pEntry->m_nPathIndex]);
        sResult += CFmtStr(" path(%u = '%s/')", pEntry->m_nPathIndex, path.FormatPath().Get()).Access();
    }

    return sResult;
}
