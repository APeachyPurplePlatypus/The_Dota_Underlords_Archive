// src: public/tier1/utlbuffer.h, tier1/utlbuffer.cpp
//      host.dll:0x2a0290, 0x2a0410, 0x2a0490, 0x2a0560, 0x2a0620, 0x2a0b20, 0x2a1470
// Reconstructed Source 2 Translation Unit: tier1/utlbuffer.cpp (core buffer & I/O methods)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, zero extra flags).

#include "../../include/source2/tier1/legacy/utlbuffer.h" // legacy header (i5 2026-11-28): rows move to tier1_utlbuffer.cpp

static void ResetByteswap(CByteswap& bs) {
    bs.m_bSwapBytes = 0;
    bs.m_bBigEndian = 0;
}

static void AssumeMemory(CUtlMemory<uint8_t>& mem, uint8_t* pMemory, int numElements) {
    if (!mem.IsExternallyAllocated()) {
        if (mem.m_pMemory) {
            g_pMemAlloc->Free(mem.m_pMemory);
        }
    }
    mem.m_pMemory = pMemory;
    mem.m_nGrowSize &= CUtlMemory<uint8_t>::GROW_MASK;
    mem.m_nAllocationCount = numElements;
}

CUtlBuffer::CUtlBuffer(int growSize, int initSize, int nFlags) { // src: host.dll:0x2a0290 (224B x3)
    m_Memory.m_pMemory = nullptr;
    m_Memory.m_nAllocationCount = initSize;
    m_Memory.m_nGrowSize = growSize & CUtlMemory<uint8_t>::GROW_MASK;
    if (initSize) {
        CMemAllocSystemInitialize();
        m_Memory.m_pMemory = (uint8_t*)g_pMemAlloc->Alloc(m_Memory.m_nAllocationCount);
    }
    m_nError = 0;
    ResetByteswap(m_Byteswap);
    m_nGet = 0;
    m_nPut = 0;
    m_nTab = 0;
    m_nOffset = 0;
    m_nFlags = (uint8_t)nFlags;
    if (initSize != 0 && !IsReadOnly()) {
        m_nMaxPut = -1;
        AddNullTerminationInline();
    } else {
        m_nMaxPut = 0;
    }
    SetOverflowFuncs(&CUtlBuffer::OnGetOverflow, &CUtlBuffer::OnPutOverflow);
}

void CUtlBuffer::AddNullTermination() { // src: host.dll:0x2a0410 (115B x3)
    if (m_nPut > m_nMaxPut) {
        if (!IsReadOnly() && ((m_nError & PUT_OVERFLOW) == 0)) {
            if (CheckPut(1)) {
                int idx = m_nPut - m_nOffset;
                if (idx >= 0) {
                    m_Memory[idx] = 0;
                }
            } else {
                m_nError &= ~PUT_OVERFLOW;
            }
        }
        m_nMaxPut = m_nPut;
    }
}

void CUtlBuffer::SetBuffer(void* pMemory, int nSize, int nInitialPut, int nFlags) { // src: host.dll:0x2a0490 (204B x3)
    AssumeMemory(m_Memory, (uint8_t*)pMemory, nSize);
    m_nGet = 0;
    m_nTab = 0;
    m_nError = 0;
    m_nOffset = 0;
    m_nFlags = (uint8_t)nFlags;
    m_nPut = nInitialPut;
    m_nMaxPut = -1;
    AddNullTerminationInline();
}

bool CUtlBuffer::CheckArbitraryPeekGet(int nOffset, int& nIncrement) { // src: host.dll:0x2a0560 (180B x3)
    if (TellGet() + nOffset >= TellMaxPut()) {
        nIncrement = 0;
        return false;
    }
    if (TellGet() + nOffset + nIncrement > TellMaxPut()) {
        nIncrement = TellMaxPut() - TellGet() - nOffset;
    }
    CheckPeekGet(nOffset, nIncrement);
    int nMaxGet = TellMaxPut() - TellGet();
    if (nMaxGet < nIncrement) {
        nIncrement = nMaxGet;
    }
    return nIncrement != 0;
}

bool CUtlBuffer::CheckGet(int nSize) { // src: host.dll:0x2a0620 (91B x3)
    return CheckGetInline(nSize);
}

bool CUtlBuffer::Get(void* pMem, int size) { // src: host.dll:0x2a0b20 (171B x3)
    if (size > 0 && CheckGetInline(size)) {
        memcpy(pMem, PeekGet(), size);
        m_nGet += size;
        return true;
    }
    return false;
}

void CUtlBuffer::Put(const void* pMem, int size) { // src: host.dll:0x2a1470 (240B x3)
    if (size && CheckPut(size)) {
        int idx = m_nPut - m_nOffset;
        if (idx >= 0) {
            memcpy(&m_Memory[idx], pMem, size);
            m_nPut += size;
            AddNullTerminationInline();
        }
    }
}
