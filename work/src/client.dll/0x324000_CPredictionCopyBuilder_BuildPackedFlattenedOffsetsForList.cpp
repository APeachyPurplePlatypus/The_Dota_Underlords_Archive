// src: str "CPredictionCopyBuilder::BuildPackedFlattenedOffsetsForList", "Not expecting FIELD_EMBEDDED in flattened list (%s)",
//      "custom %s at %d field struct %p %d bytes\n", ".../src/game/shared/predictioncopy.cpp" line 2092; public Source SDK predictioncopy.cpp
#include "source2/fieldtype.h"
#include "source2/predictioncopy.h"
#include "source2/tier1/utlmemory.h"

// public Source SDK datamap.h; values of this build (guess: the names of 12 to 19)
enum {
    FIELDTYPE_EMBEDDED = 10,
    FIELDTYPE_CUSTOM = 11,
    FIELDTYPE_CLASSPTR = 12,
    FIELDTYPE_POSITION_VECTOR = 14,
    FIELDTYPE_TIME = 16,
    FIELDTYPE_TICK = 17,
    FIELDTYPE_SOUNDNAME = 19,
    FIELDTYPE_63 = 63,
};

enum { INVALID_PACKED_OFFSET = -1 }; // guess: name

// client.dll:0x324000 (456 B). Gives every field of a flattened list its place in the packed buffer; returns the end offset.
int CPredictionCopyBuilder::BuildPackedFlattenedOffsetsForList(int nOffset, CUtlVector<typedescription_t>& list) {
    for (int i = 0; i < list.Count(); ++i) {
        typedescription_t& field = list[i];
        switch (field.m_FieldType) {
        case FIELD_VOID:
        case FIELDTYPE_CLASSPTR:
        case FIELDTYPE_POSITION_VECTOR:
        case FIELDTYPE_TIME:
        case FIELDTYPE_TICK:
        case FIELDTYPE_SOUNDNAME:
        case FIELDTYPE_63:
            break;
        case FIELDTYPE_EMBEDDED:
            UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\game\\shared\\predictioncopy.cpp", 2092,
                "CPredictionCopyBuilder::BuildPackedFlattenedOffsetsForList",
                "Not expecting FIELD_EMBEDDED in flattened list (%s)", field.m_pszFieldName);
            break;
        case FIELDTYPE_CUSTOM:
            field.m_nPackedOffset = INVALID_PACKED_OFFSET;
            if (m_bForceRebuild)
                Msg("custom %s at %d field struct %p %d bytes\n", field.m_pszFieldName, nOffset, &field, field.m_nFieldSizeInBytes);
            break;
        default:
            field.m_nPackedOffset = nOffset;
            nOffset += field.m_nFieldSizeInBytes;
            break;
        }
    }
    return nOffset;
}
