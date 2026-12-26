// src: server.dll:0xa35d0 / client.dll:0x8ec10 (entity I/O value to text; str "%d" "%u" "%g" "%s" "%c" "(null)" "%g %g"
//      "%g %g %g" "%g %g %g %g" "%d %d %d %d" "%lld" "%llu" "No conversion from %s to string at the moment!\n");
//      RTTI .?AV?$CVariantBase@VCVariantDefaultAllocator@@@@ (class of the value every input handler passes as `this`);
//      the switch values are fieldtype_t ids (public Source 2 SDK public/datamap.h). guess: method name ToString.
#define SOURCE2_NO_GLOBAL_NEW
#include <stdint.h>
#include <string.h>
#include "../../include/source2/variant.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...);   // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);            // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                                   // src: imp:tier0.dll!Warning
const char* FUN_0a3420(uint16_t nFieldType);                                                 // src: server.dll:0xa3420 (fieldtype name)

// server.dll:0xa35d0 / client.dll:0x8ec10 (756 B x2)
template <>
bool CVariantBase<CVariantDefaultAllocator>::ToString(char* pszBuf, int nBufSize) const {
    switch (m_type) {
    case 5: V_snprintf(pszBuf, nBufSize, "%d", m_nValue); return true;
    case 0x25: V_snprintf(pszBuf, nBufSize, "%u", m_uValue); return true;
    case 1: V_snprintf(pszBuf, nBufSize, "%g", m_flValue); return true;
    case 0x22: V_snprintf(pszBuf, nBufSize, "%g", m_dValue); return true;
    case 6: V_snprintf(pszBuf, nBufSize, "%s", m_bValue ? "true" : "false"); return true;
    case 8: V_snprintf(pszBuf, nBufSize, "%c", m_cValue); return true;
    case 2:
    case 0x1e: _V_strncpy(pszBuf, m_pszString ? m_pszString : "(null)", nBufSize); return true;
    case 0x1a: V_snprintf(pszBuf, nBufSize, "%lld", m_nValue64); return true;
    case 0x21: V_snprintf(pszBuf, nBufSize, "%llu", m_u64); return true;
    case 0x19: V_snprintf(pszBuf, nBufSize, "%g %g", m_pflValues[0], m_pflValues[1]); return true;
    case 3:
    case 0x27: V_snprintf(pszBuf, nBufSize, "%g %g %g", m_pflValues[0], m_pflValues[1], m_pflValues[2]); return true;
    case 4:
    case 0x1b: V_snprintf(pszBuf, nBufSize, "%g %g %g %g", m_pflValues[0], m_pflValues[1], m_pflValues[2], m_pflValues[3]); return true;
    case 9: {
        uint32_t c = m_clrValue;
        V_snprintf(pszBuf, nBufSize, "%d %d %d %d", (uint8_t)c, (uint8_t)(c >> 8), (uint8_t)(c >> 16), (uint8_t)(c >> 24));
        return true;
    }
    case 0:
        pszBuf[0] = '\0';
        return false;
    default:
        Warning("No conversion from %s to string at the moment!\n", FUN_0a3420(m_type));
        pszBuf[0] = '\0';
        return false;
    }
}
