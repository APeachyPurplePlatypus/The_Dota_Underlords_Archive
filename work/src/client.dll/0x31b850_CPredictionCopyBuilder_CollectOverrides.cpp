// src: str "Gathering overrides for %s 0x%p\n"; public Source SDK predictioncopy.cpp
//      called by CPredictionCopyBuilder::Optimize (client.dll:0x31ad30)
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/fieldtype.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

class IPredictionCopyDataOps;

enum {
    FTYPEDESC_OVERRIDE = 0x2000, // src: public Source SDK datamap.h
};

enum { PC_NON_NETWORKED_ONLY = 0, PC_NETWORKED_ONLY, PC_COPYTYPE_COUNT };

// src: public/datamap.h typedescription_t (sizeof 0x68, client.dll:0x31b9ed)
struct typedescription_t {
    uint8_t m_FieldType;                // +0x00
    const char* m_pszFieldName;         // +0x08
    int32_t m_nRawOffset;               // +0x10
    uint16_t m_nFieldSize;              // +0x14
    int32_t m_nFlags;                   // +0x18
    const char* m_pszExternalName;      // +0x20
    void* m_pSaveRestoreOps;            // +0x28
    void* m_pInputFunc;                 // +0x30
    datamap_t* m_pEmbeddedMap;          // +0x38
    int32_t m_nFieldSizeInBytes;        // +0x40
    float m_flFieldTolerance;           // +0x44
    int32_t m_nFieldOffset;             // +0x48
    int32_t m_nPackedOffset;            // +0x4c
    uint16_t m_nOverrideCount;          // +0x50
    IPredictionCopyDataOps* m_pPredOps; // +0x58
    datamap_t* m_pSubMap;               // +0x60
};
static_assert(sizeof(typedescription_t) == 0x68, "typedescription_t size");

struct optimized_field_t : typedescription_t { // src: client.dll:0x31ba3e (stride 0x70)
    void* m_pExtra;
};
static_assert(sizeof(optimized_field_t) == 0x70, "optimized_field_t size");

struct datarun_t { // src: public Source SDK datamap.h
    int m_nStartFlatField;
    int m_nEndFlatField;
    int m_nLength;
    int m_nStartOffset[2];
};

struct flattenedoffsets_t { // src: public Source SDK datamap.h
    CUtlVector<typedescription_t> m_Flattened;
    CUtlVector<typedescription_t> m_Flattened18;
    int m_nPackedSize;
    int m_nPackedStartOffset;
};

struct datamapinfo_t { // src: public Source SDK datamap.h
    flattenedoffsets_t m_Flat;
    CUtlVector<datarun_t> m_CopyRuns;
};

struct optimized_datamap_t { // src: client.dll:0x31ba14 (m_CustomFields at +0xa0)
    datamapinfo_t m_Info[PC_COPYTYPE_COUNT];
    CUtlVector<optimized_field_t> m_CustomFields;
};
static_assert(offsetof(optimized_datamap_t, m_CustomFields) == 0xa0, "m_CustomFields offset");

struct PredictionCopyOverride_t { // src: client.dll:0x31b8dd..0x31b9dc (16 B: CUtlString + flags + tolerance)
    CUtlString m_strFieldName;
    int32_t m_nFlags;
    float m_flFieldTolerance;
};
static_assert(sizeof(PredictionCopyOverride_t) == 0x10, "PredictionCopyOverride_t size");

// src: str "CPredictionCopyBuilder::BuildPackedFlattenedOffsetsForList" (client.dll:0x324000)
class CPredictionCopyBuilder {
public:
    datamap_t* m_pRootMap;
    bool m_bForceRebuild;

    void CollectOverrides(datamap_t* pMap, CUtlVector<PredictionCopyOverride_t>& overrides);
};

// client.dll:0x31b850 (521 B, 5 chunks)
void CPredictionCopyBuilder::CollectOverrides(datamap_t* pMap, CUtlVector<PredictionCopyOverride_t>& overrides) {
    if (m_bForceRebuild)
        Msg("Gathering overrides for %s 0x%p\n", pMap->dataClassName, pMap);

    if (pMap->baseMap)
        CollectOverrides(pMap->baseMap, overrides);

    int c = pMap->dataNumFields;
    for (int i = 0; i < c; ++i) {
        typedescription_t* pField = &pMap->dataDesc[i];
        if (pField->m_FieldType == FIELD_VOID && (pField->m_nFlags & FTYPEDESC_OVERRIDE)) {
            PredictionCopyOverride_t override;
            override.m_strFieldName.Set(pField->m_pszFieldName);
            override.m_nFlags = pField->m_nFlags & ~FTYPEDESC_OVERRIDE;
            override.m_flFieldTolerance = pField->m_flFieldTolerance;
            overrides.AddToTail(override);
        }
    }

    CUtlVector<optimized_field_t>& customFields = pMap->m_pOptimizedDataMap->m_CustomFields;
    for (int i = 0; i < customFields.Count(); ++i) {
        datamap_t* pSubMap = customFields[i].m_pSubMap;
        if (pSubMap)
            CollectOverrides(pSubMap, overrides);
    }
}
