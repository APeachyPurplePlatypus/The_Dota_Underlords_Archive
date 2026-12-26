// src: datadesc input name "InputSetMessage" (client.dll:0x87b210); imp tier0 _V_strncpy
#include "../../include/source2/client_point_world_text.h"
#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/variant.h"

extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy

extern char g_szInputVariantScratch[512]; // src: client.dll:0x1130a70 (shared by the variant-to-string conversions)

// Text of an input value, as in C_PathParticleRope::InputDisablePin (client.dll:0x7425e0).
inline const char* InputValueText(const CVariant& value) {
    if (value.m_type == FIELD_CSTRING)
        return value.m_pszString;
    if (value.m_type == FIELD_STRING)
        return value.m_pszString ? value.m_pszString : "";
    value.ToString(g_szInputVariantScratch, sizeof(g_szInputVariantScratch));
    return g_szInputVariantScratch;
}

// client.dll:0x87b7c0 (111 B)
void C_PointWorldText::InputSetMessage(inputdata_t& inputdata) {
    _V_strncpy(m_messageText, InputValueText(inputdata.value), sizeof(m_messageText));
}

// Number of an input value: floating-point payloads are converted, anything else is read as an int.
inline int InputValueInt(const CVariant& value) {
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

// client.dll:0x87b830 (133 B)
void C_PointWorldText::InputSetIntMessage(inputdata_t& inputdata) {
    CUtlString strMessage;
    strMessage.Format("%d", InputValueInt(inputdata.value));
    _V_strncpy(m_messageText, strMessage.Get(), sizeof(m_messageText));
}
