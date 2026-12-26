// src: disasm (server.dll:0x1f3c90..0x1f3e17, 391 B);
//      explicit instantiation of CUtlSortVector<uint32_t, CDefLessSort<uint32_t>>::Insert(const uint32_t&).

#include <stdint.h>

#include "source2/tier1/utlsortvector.h"

struct Uint32Less {
    bool Less(const uint32_t& lhs, const uint32_t& rhs, void* pCtx) const {
        (void)pCtx;
        return lhs < rhs;
    }
};

template int CUtlSortVector<uint32_t, Uint32Less>::Insert(const uint32_t&);
