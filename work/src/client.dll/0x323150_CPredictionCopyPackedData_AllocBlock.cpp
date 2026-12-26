// src: RTTI (.?AVCPredictionCopyPackedData@@ in client.dll:0x3232f0)
//      disasm client.dll:0x323150..0x3232c4 (372 B, 5-chunk CHAININFO)
//      reads predictioncopy.h, tier1/utlbuffer.h, tier1/utlvector.h 100% read-only.

#include <stddef.h>
#include <stdint.h>

#include "source2/predictioncopy.h"
#include "source2/tier1/utlbuffer.h"

struct PackedBlockEntry_t { // src: guess - allocated block descriptor in CPredictionCopyPackedData
    datamap_t* m_pMap;      // +0x00
    int32_t m_nOffset;      // +0x08
};
static_assert(sizeof(PackedBlockEntry_t) == 0x10, "PackedBlockEntry_t size");

class IPredictionCopyablePacked {
public:
    virtual ~IPredictionCopyablePacked() {}
};

class CPredictionCopyPackedData : public IPredictionCopyablePacked {
public:
    void* AllocBlock(int32_t nBytes, datamap_t* pMap, bool bInitStrings); // src: guess - client.dll:0x323150

    int32_t m_nIndex;                              // +0x08
    CUtlString m_strName;                          // +0x10
    CUtlBuffer m_Buf;                              // +0x18
    CUtlVector<PackedBlockEntry_t> m_Blocks;       // +0x58
};
static_assert(offsetof(CPredictionCopyPackedData, m_Buf) == 0x18, "m_Buf");
static_assert(offsetof(CPredictionCopyPackedData, m_Blocks) == 0x58, "m_Blocks");

// client.dll:0x323150 (372 B, 5ch)
void* CPredictionCopyPackedData::AllocBlock(int32_t nBytes, datamap_t* pMap, bool bInitStrings) {
    int32_t nStartOffset = m_Buf.TellPut();
    void* pResult = m_Buf.PeekPut();
    int32_t nAlignedBytes = static_cast<int32_t>((static_cast<uint32_t>(nBytes + 3) >> 2) * 4u);
    m_Buf.SeekPut(CUtlBuffer::SEEK_HEAD, nStartOffset + nAlignedBytes);

    if (pMap && bInitStrings) {
        for (int i = 0; i < PC_COPYTYPE_COUNT; ++i) {
            const CUtlVector<typedescription_t>& fields = pMap->m_pOptimizedDataMap->m_Info[i].m_Flat.m_Flattened18;
            int nCount = fields.Count();
            for (int j = 0; j < nCount; ++j) {
                const typedescription_t& field = fields[j];
                if (field.m_FieldType == 0x2a) {
                    *reinterpret_cast<void**>(static_cast<uint8_t*>(pResult) + field.m_nPackedOffset) = nullptr;
                }
            }
        }
        PackedBlockEntry_t& entry = m_Blocks[m_Blocks.AddToTail()];
        entry.m_pMap = pMap;
        entry.m_nOffset = nStartOffset;
    }

    return pResult;
}
