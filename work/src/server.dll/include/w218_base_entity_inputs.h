#pragma once
// src: CBaseEntity's data-description table (server.dll 0x7d22c0) names the input handlers declared here
//      (see work/src/server.dll/include/w183_datadesc_baseentity.h); str "SetParentAttachment",
//      "SetParentAttachmentMaintainOffset".
// Minimal CBaseEntity declaration for its input handlers that touch no data members (worker w218); the full
// class lives in work/include/source2/server_entities.h, which does not declare these methods.
// CVariant / inputdata_t come from the frozen server_fog.h (value at +0x10, field type at value+8).
#include "source2/server_fog.h"

extern char g_szVariantStringScratch[512]; // src: server.dll:0x125e370 (scratch buffer shared by variant-to-string conversions)

// Source variant_t::String(): string_t (field type 0x1e) and C strings (0x02) directly, anything else formatted by
// CVariant::ToString (server.dll:0xa35d0) into the shared 512-byte scratch buffer (same form as
// include/w165_variant_string.h, which cannot be included next to this CBaseEntity).
inline const char* VariantString(const CVariant& value)
{
    if (value.m_type == 0x1e) // FIELD_STRING
        return value.m_pszString;
    if (value.m_type == 0x02) { // FIELD_CSTRING
        const char* psz = value.m_pszString;
        return psz ? psz : "";
    }
    value.ToString(g_szVariantStringScratch, sizeof(g_szVariantStringScratch));
    return g_szVariantStringScratch;
}

class CBaseEntity {
public:
    void InputSetParentAttachment(inputdata_t& inputdata);               // src: server.dll:0x7da210
    void InputSetParentAttachmentMaintainOffset(inputdata_t& inputdata); // src: server.dll:0x7da280

    // src: Source SDK CBaseEntity::SetParentAttachment(szInputName, szAttachment, bMaintainOffset); body server.dll:0x7d9fb0
    void SetParentAttachment(const char* szInputName, const char* szAttachment, bool bMaintainOffset);
};
