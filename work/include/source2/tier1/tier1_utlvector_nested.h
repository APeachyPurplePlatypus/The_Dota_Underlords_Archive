#pragma once
// src: host.dll:0x1bb0c0 (str "add_owned_items" setup action), 0x1ecaa0 (str "CUtlRBTree<class CDiffInfo,...>");
//      server.dll:0x1f0ff0 (str "streetfight_slot_id"), 0x1f17e0, 0x1f3770, 0x1f39b0;
//      client.dll:0x8e930, 0x2d74b0, 0x3171c0, 0x835600 (CSVCMsg_GameSessionConfiguration)
// Shared Source 2 Tier1 nested CUtlVector<T> element layouts (reuses frozen kv3.h read-only).

#include "kv3.h"

// CityCrawl slot index element for nested CUtlVector<CUtlVector<DACSlotId>> (server:0x1f0ff0, client:0x8e930)
struct DACSlotId {
    uint32_t m_nSlotId;
};
static_assert(sizeof(DACSlotId) == 0x04, "DACSlotId size mismatch");

// Keyed uint32 ID list entry (sizeof 0x20; server:0x1f17e0, 0x1f3770, client:0x2d74b0)
struct DACKeyedIdElem {
    uint32_t m_nId;
};
static_assert(sizeof(DACKeyedIdElem) == 0x04, "DACKeyedIdElem size mismatch");

struct DACKeyedIdListEntry {
    uint64_t m_nGroupKey;                      // +0x00
    CUtlVectorKV3<DACKeyedIdElem> m_vecItemIds; // +0x08
};
static_assert(sizeof(DACKeyedIdListEntry) == 0x20, "DACKeyedIdListEntry size mismatch");

// Puzzle / encounter setup action entry (sizeof 0x28; host:0x1bb0c0, server:0x1f39b0, client:0x3171c0)
struct DACSetupItemElem {
    uint32_t m_nItemId;
};
static_assert(sizeof(DACSetupItemElem) == 0x04, "DACSetupItemElem size mismatch");

struct DACSetupActionEntry {
    uint64_t m_nActionType;                      // +0x00
    uint64_t m_nTargetMask;                      // +0x08
    CUtlVectorKV3<DACSetupItemElem> m_vecItemIds; // +0x10
};
static_assert(sizeof(DACSetupActionEntry) == 0x28, "DACSetupActionEntry size mismatch");

// Copy-assignable CUtlString view used by CPredictionDiffEntry (host.dll:0x1ecaa0)
struct CUtlStringCopyable {
    char* m_pString;

    CUtlStringCopyable() : m_pString(nullptr) {}
    CUtlStringCopyable(const CUtlStringCopyable& other) : m_pString(nullptr) {
        CopyFrom(other);
    }
    CUtlStringCopyable& CopyFrom(const CUtlStringCopyable& other);
};
static_assert(sizeof(CUtlStringCopyable) == 0x08, "CUtlStringCopyable size mismatch");

// Prediction diff record stored inside CDiffInfo's CUtlVector (sizeof 0x50; host.dll:0x1ecaa0)
struct CPredictionDiffEntry {
    CUtlStringCopyable m_sFieldName; // +0x00
    uint64_t m_nSampleValues[8];     // +0x08..+0x47 (predicted/networked value words copied as 64B SIMD block)
    uint32_t m_nDiffSeverity;        // +0x48
};
static_assert(sizeof(CPredictionDiffEntry) == 0x50, "CPredictionDiffEntry size mismatch");
