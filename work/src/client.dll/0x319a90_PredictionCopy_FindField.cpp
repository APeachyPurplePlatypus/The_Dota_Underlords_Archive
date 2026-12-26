// src: public Source SDK predictioncopy.cpp; imp:tier0.dll!V_stricmp_fast;
//      disasm client.dll:0x319a90 (368 B); guess: function name PredictionCopy_FindField
#include "source2/predictioncopy.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

// client.dll:0x319a90 (368 B). Searches flattened and custom fields of a datamap by name.
FindFieldResult_t PredictionCopy_FindField(const void* pQuery, datamap_t* pMap, void* pObj) {
    const char* pszFieldName = static_cast<const char*>(pQuery);
    PrepareDataMap(pMap);

    FindFieldResult_t result;
    for (int i = 0; i < PC_COPYTYPE_COUNT; ++i) {
        CUtlVector<typedescription_t>& fields = pMap->m_pOptimizedDataMap->m_Info[i].m_Flat.m_Flattened;
        int nCount = fields.Count();
        for (int j = 0; j < nCount; ++j) {
            typedescription_t* pField = &fields[j];
            if (V_stricmp_fast(pField->m_pszFieldName, pszFieldName) == 0) {
                result.m_pField = pField;
                result.m_pObject = pObj;
                return result;
            }
        }
    }

    if (pObj) {
        optimized_datamap_t* pOpt = pMap->m_pOptimizedDataMap;
        for (int i = 0; i < pOpt->m_CustomFields.Count(); ++i) {
            optimized_field_t* pField = &pOpt->m_CustomFields[i];
            if ((pField->m_nFlags & 0x200) == 0 && pField->m_FieldType == 11 && pField->m_pPredOps) {
                void* pFieldPtr = static_cast<uint8_t*>(pObj) + pField->m_nFieldOffset;
                FindFieldResult_t res = pField->m_pPredOps->FindField(pszFieldName, pField->m_pSubMap, pObj, pFieldPtr);
                if (res.m_pField) {
                    return res;
                }
            }
        }
    }

    result.m_pField = nullptr;
    result.m_pObject = nullptr;
    return result;
}
