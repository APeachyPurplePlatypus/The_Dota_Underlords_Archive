#include "source2/tier1/utlbuffer.h"

bool CUtlBuffer::PutOverflow(int nSize) {
    if (m_Memory.IsExternallyAllocated()) {
        if (!IsGrowable())
            return false;

        m_Memory.ConvertToGrowableMemory(0);
    }

    while (Size() < m_nPut - m_nOffset + nSize) {
        m_Memory.Grow();
    }

    return true;
}
