// src: public Source SDK predictioncopy.cpp; disasm client.dll:0x319da0 (432 B);
//      declared in work/include/source2/predictioncopy.h
#include "source2/predictioncopy.h"

static bool operator!=(const flattenedoffsets_t& a, const flattenedoffsets_t& b) {
    if (a.m_nPackedSize != b.m_nPackedSize) {
        return true;
    }
    if (a.m_nPackedStartOffset != b.m_nPackedStartOffset) {
        return true;
    }
    if (a.m_Flattened.Count() != b.m_Flattened.Count()) {
        return true;
    }
    if (a.m_Flattened18.Count() != b.m_Flattened18.Count()) {
        return true;
    }
    for (int i = 0; i < a.m_Flattened.Count(); ++i) {
        if (a.m_Flattened[i] != b.m_Flattened[i]) {
            return true;
        }
    }
    for (int i = 0; i < a.m_Flattened18.Count(); ++i) {
        if (a.m_Flattened18[i] != b.m_Flattened18[i]) {
            return true;
        }
    }
    return false;
}

static bool operator!=(const optimized_datamap_t& a, const optimized_datamap_t& b) {
    if (&a == &b) {
        return false;
    }
    for (int i = 0; i < PC_COPYTYPE_COUNT; ++i) {
        if (a.m_Info[i].m_Flat != b.m_Info[i].m_Flat) {
            return true;
        }
    }
    if (a.m_CustomFields.Count() != b.m_CustomFields.Count()) {
        return true;
    }
    for (int i = 0; i < a.m_CustomFields.Count(); ++i) {
        if (a.m_CustomFields[i] != b.m_CustomFields[i]) {
            return true;
        }
    }
    return false;
}

// client.dll:0x319da0 (432 B). Compares two datamaps (including flattened lists and custom fields) for inequality.
bool operator!=(const datamap_t& a, const datamap_t& b) {
    for (int i = 0; i < a.dataNumFields; ++i) {
        if (a.dataDesc[i] != b.dataDesc[i]) {
            return true;
        }
    }

    if (a.baseMap && *a.baseMap != *b.baseMap) {
        return true;
    }

    if (a.m_nPackedSize != b.m_nPackedSize) {
        return true;
    }

    if (*a.m_pOptimizedDataMap != *b.m_pOptimizedDataMap) {
        return true;
    }

    return false;
}
