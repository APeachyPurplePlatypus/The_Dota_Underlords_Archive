// src: str "CUtlSortVector<struct target_t,class CPotentialTargetLess,class CUtlVector<struct target_t,class CUtlMemory<struct target_t,int> > >::Insert"
//      (assert record server.dll:0xdde290 -> 0xe00370, FindLessOrEqual 0xdbe9b0 -> 0xe00400);
//      server.dll:0x375510 (413 B, 5 chunks).
#include <stdint.h>
#include "source2/tier1/utlsortvector.h"

struct target_t {
    uint32_t m_hTarget; // src: guess - target handle/index (4 bytes before float score at +4)
    float m_flScore;    // src: disasm server.dll:0x37556c (+4 float compared by CPotentialTargetLess)
};

class CPotentialTargetLess {
public:
    bool Less(const target_t& lhs, const target_t& rhs, void*) { return lhs.m_flScore < rhs.m_flScore; }
};

template int CUtlSortVector<target_t, CPotentialTargetLess>::Insert(const target_t&);
