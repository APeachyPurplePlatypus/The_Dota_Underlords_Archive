// Reconstructed Source 2 Translation Unit: random float range string parser.
// src: client.dll:0xc236d0 (191 B, 4 chunks); callers client.dll:0x80a48c, 0x80ad3c, 0x80b511, 0x80c34c, 0x80c9c8;
//      adjacent to CRandomFloatRange::Sample at client.dll:0xc23690.
// Canonical recipe: area=tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#include "source2/tier1_math_fp_p24.h"

// guess: name. Parses a comma-separated "min,max" float range into base + delta.
CRandomFloatRange ParseRandomFloatRange(const char* pStr) {
    char szBuf[128];
    CRandomFloatRange result = { 0.0f, 0.0f };
    _V_strncpy(szBuf, pStr, sizeof(szBuf));
    char* pTok = V_strtok(szBuf, ",");
    if (pTok) {
        result.m_flBase = V_atofloat32(pTok);
        pTok = V_strtok(nullptr, ",");
        if (pTok) {
            result.m_flRange = V_atofloat32(pTok) - result.m_flBase;
        }
    }
    return result;
}
