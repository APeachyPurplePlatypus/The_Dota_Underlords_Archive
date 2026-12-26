// src: server.dll:0xa35d0 (entity variant value to text; strings "%d" "%u" "%g" "%s" "%c" "(null)" "%g %g" "%g %g %g" "%g %g %g %g" "%d %d %d %d" "%lld" "%llu"
//      "No conversion from %s to string at the moment!\n"); type switch values are the schema fieldtype ids.
#define SOURCE2_NO_GLOBAL_NEW
#include <stdint.h>
#include <string.h>

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int nDestLen, const char* pFormat, ...);   // src: imp:tier0.dll!V_snprintf
extern "C" __declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen);            // src: imp:tier0.dll!_V_strncpy
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);                                   // src: imp:tier0.dll!Warning
const char* FUN_0a3420(uint16_t nFieldType);                                                 // src: server.dll:0xa3420 (fieldtype name)

struct CEntityInputVariant {
    union {
        int32_t m_nInt;           // +0x00
        uint32_t m_nUInt;
        float m_flValue;
        double m_flDouble;
        bool m_bValue;
        char m_cValue;
        int64_t m_nInt64;
        uint64_t m_nUInt64;
        const char* m_pszValue;
        const float* m_pFloats;
        uint32_t m_nColor;
    };
    int16_t m_eType;              // +0x08
};

// src: FUN_0a35d0 (server.dll:0xa35d0)
bool FUN_0a35d0(const CEntityInputVariant* pVar, char* pBuf, int nBufSize) {
    switch (pVar->m_eType) {
    case 5: V_snprintf(pBuf, nBufSize, "%d", pVar->m_nInt); return true;
    case 0x25: V_snprintf(pBuf, nBufSize, "%u", pVar->m_nUInt); return true;
    case 1: V_snprintf(pBuf, nBufSize, "%g", pVar->m_flValue); return true;
    case 0x22: V_snprintf(pBuf, nBufSize, "%g", pVar->m_flDouble); return true;
    case 6: V_snprintf(pBuf, nBufSize, "%s", pVar->m_bValue ? "true" : "false"); return true;
    case 8: V_snprintf(pBuf, nBufSize, "%c", pVar->m_cValue); return true;
    case 2:
    case 0x1e: _V_strncpy(pBuf, pVar->m_pszValue ? pVar->m_pszValue : "(null)", nBufSize); return true;
    case 0x1a: V_snprintf(pBuf, nBufSize, "%lld", pVar->m_nInt64); return true;
    case 0x21: V_snprintf(pBuf, nBufSize, "%llu", pVar->m_nUInt64); return true;
    case 0x19: V_snprintf(pBuf, nBufSize, "%g %g", pVar->m_pFloats[0], pVar->m_pFloats[1]); return true;
    case 3:
    case 0x27: V_snprintf(pBuf, nBufSize, "%g %g %g", pVar->m_pFloats[0], pVar->m_pFloats[1], pVar->m_pFloats[2]); return true;
    case 4:
    case 0x1b: V_snprintf(pBuf, nBufSize, "%g %g %g %g", pVar->m_pFloats[0], pVar->m_pFloats[1], pVar->m_pFloats[2], pVar->m_pFloats[3]); return true;
    case 9: {
        uint32_t c = pVar->m_nColor;
        V_snprintf(pBuf, nBufSize, "%d %d %d %d", (uint8_t)c, (uint8_t)(c >> 8), (uint8_t)(c >> 16), (uint8_t)(c >> 24));
        return true;
    }
    case 0:
        pBuf[0] = '\0';
        return false;
    default:
        Warning("No conversion from %s to string at the moment!\n", FUN_0a3420(pVar->m_eType));
        pBuf[0] = '\0';
        return false;
    }
}
