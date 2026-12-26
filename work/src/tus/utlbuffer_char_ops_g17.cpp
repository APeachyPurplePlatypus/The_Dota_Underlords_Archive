// src: disasm server.dll / client.dll tier1 CUtlBuffer char write; out-of-line CUtlVector<T> destructors of two
//      16-byte element types (server.dll 0x9cdd80 / client.dll 0x922d40, server.dll 0x3da4d0 / client.dll 0x296aa0)
#include "source2/utlbuffer_char_ops_g17.h"

void CUtlBufferCharWriter::PutCharRaw(char ch) {
    if (CheckPut(1)) {
        m_Memory.m_pMemory[m_nPut - m_nOffset] = static_cast<uint8_t>(ch);
        ++m_nPut;
        AddNullTermination();
    }
}

template CUtlVector<OwnedMemPair16_t>::~CUtlVector();
template CUtlVector<UtlStringPair16_t>::~CUtlVector();
