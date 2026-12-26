// src: disasm (server.dll:0x1f1ab0..0x1f1bee, 318 B, 6 CHAININFO chunks);
//      explicit instantiation of CUtlVector<EventCriteriaSet_t>::operator=().

#include <stdint.h>

#include "source2/tier1/utlvector.h"

template <class T, class A = CUtlMemory<T>>
class CCopyableUtlVector : public CUtlVector<T, A> {
public:
    CCopyableUtlVector() = default;
    CCopyableUtlVector(const CCopyableUtlVector& vec) {
        CUtlVector<T, A>::operator=(vec);
    }
    CCopyableUtlVector& operator=(const CCopyableUtlVector& vec);
};

struct EventCriteria_t {
    uint32_t m_eType;                 // +0x00
    uint32_t m_nParam;                // +0x04
    CUtlVector<uint32_t> m_vecValues; // +0x08
};
static_assert(sizeof(EventCriteria_t) == 0x20, "EventCriteria_t size");

struct EventCriteriaSet_t {
    ~EventCriteriaSet_t(); // src: server.dll:0x198e20

    CUtlVector<uint32_t> m_vecMustComplete;              // +0x00
    CUtlVector<EventCriteria_t> m_vecCriteria;           // +0x18
    CCopyableUtlVector<EventCriteriaSet_t> m_vecChildSets; // +0x30
};
static_assert(sizeof(EventCriteriaSet_t) == 0x48, "EventCriteriaSet_t size");

extern template int CUtlVector<uint32_t>::InsertMultipleBefore(int, int);
extern template int CUtlVector<EventCriteriaSet_t>::InsertMultipleBefore(int, int);
extern template CUtlVector<EventCriteria_t>& CUtlVector<EventCriteria_t>::operator=(const CUtlVector<EventCriteria_t>&);

template CUtlVector<EventCriteriaSet_t>& CUtlVector<EventCriteriaSet_t>::operator=(const CUtlVector<EventCriteriaSet_t>&);
