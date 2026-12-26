// src: RTTI (.?AVCPredictionCopyPackedData@@ in client.dll:0x3232f0)
//      disasm client.dll:0x322db0..0x322f61 (433 B, 5-chunk CHAININFO)
#include <stddef.h>
#include <stdint.h>

#include "source2/predictioncopy.h"
#include "source2/resource_strong_handle.h"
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
    void Cleanup(int nInitialSize); // src: guess - client.dll:0x322db0

    int32_t m_nIndex;                        // +0x08
    CUtlString m_strName;                    // +0x10
    CUtlBuffer m_Buf;                        // +0x18
    CUtlVector<PackedBlockEntry_t> m_Blocks; // +0x58
};
static_assert(offsetof(CPredictionCopyPackedData, m_Buf) == 0x18, "m_Buf");
static_assert(offsetof(CPredictionCopyPackedData, m_Blocks) == 0x58, "m_Blocks");

// client.dll:0x322db0 (433 B, 5 chunks)
void CPredictionCopyPackedData::Cleanup(int nInitialSize) {
    for (int i = 0; i < m_Blocks.Count(); ++i) {
        PackedBlockEntry_t& entry = m_Blocks[i];
        uint8_t* pBase = static_cast<uint8_t*>(m_Buf.Base()) + entry.m_nOffset;
        datamap_t* pMap = entry.m_pMap;
        for (int t = 0; t < PC_COPYTYPE_COUNT; ++t) {
            const CUtlVector<typedescription_t>& fields = pMap->m_pOptimizedDataMap->m_Info[t].m_Flat.m_Flattened18;
            int nCount = fields.Count();
            for (int j = 0; j < nCount; ++j) {
                const typedescription_t& field = fields[j];
                uint8_t* pFieldPtr = pBase + field.m_nPackedOffset;
                if (field.m_FieldType == 0x2a) {
                    reinterpret_cast<CStrongHandle<void>*>(pFieldPtr)->Release();
                }
            }
        }
    }
    m_Blocks.Purge();
    m_Buf.SeekPut(CUtlBuffer::SEEK_HEAD, 0);
    if (nInitialSize > 0) {
        m_Buf.EnsureCapacity(nInitialSize);
    }
}
