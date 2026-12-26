// src: client.dll:0xbac820 (668 B), panorama SVG presentation-attribute value parser;
// str "butt" / "round" / "square" / "miter" / "bevel" / "nonzero" / "evenodd",
// "unknown strokeLineCap value: %s\n", "unknown strokeLineJoin value: %s\n", "unknown fill-rule value: %s\n",
// "Invalid clip-path %s, expecting url(#...)\n", "Unknown SVG attribute type\n".
// Area recipe: panorama (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <stdlib.h>

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);                  // src: imp:tier0.dll!Msg
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2); // src: imp:tier0.dll!V_stricmp_fast

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
inline float fpmin(float a, float b) { return (a < b) ? a : b; }

// guess: url(#id) reference parser (str "url"), returns false when the value is not a reference
bool FUN_bac510(void* pValue, void* pElementStrings, const char* pszValue, bool bRequired); // src: client.dll:0xbac510
// guess: colour value parser (fill / stroke paint without a reference)
void FUN_babe60(void* pValue, const char* pszValue, bool bRequired);                       // src: client.dll:0xbabe60

// src: client.dll:0xbac820 (called from 0xbac7f0 with &values[nAttribute] and &setMask). The attribute is an index into
// an 11-entry 4-byte value array whose bit in the set mask is raised once the value parsed; names of the indices are
// read off the messages and the per-case handling (real enum names unknown, so plain indices are used).
void FUN_bac820(void* pValue, uint32_t* pSetMask, int nAttribute, const char* pszValue, void* pElementStrings) {
    char* pEnd;
    bool bParsed = false;
    switch (nAttribute) {
    case 1: // opacity value, clamped to [0,1]
    case 6: // opacity value, clamped to [0,1]
    case 7: // opacity value, clamped to [0,1]
        *(float*)pValue = fpmin(fpmax((float)strtod(pszValue, &pEnd), 0.0f), 1.0f);
        bParsed = true;
        break;

    case 0: // fill paint
    case 2: // stroke paint
        if (pElementStrings && FUN_bac510(pValue, pElementStrings, pszValue, false)) {
            *pSetMask |= (nAttribute == 0) ? 0x800 : 0x1000;
        } else {
            FUN_babe60(pValue, pszValue, false);
        }
        bParsed = true;
        break;

    case 3: // width value
        *(float*)pValue = (float)strtod(pszValue, &pEnd);
        bParsed = true;
        break;

    case 4: // str "unknown strokeLineCap value"
        if (!V_stricmp_fast(pszValue, "butt")) {
            *(int*)pValue = 0;
            bParsed = true;
        } else if (!V_stricmp_fast(pszValue, "round")) {
            *(int*)pValue = 1;
            bParsed = true;
        } else if (!V_stricmp_fast(pszValue, "square")) {
            *(int*)pValue = 2;
            bParsed = true;
        } else {
            Msg("unknown strokeLineCap value: %s\n", pszValue);
        }
        break;

    case 5: // str "unknown strokeLineJoin value"
        if (!V_stricmp_fast(pszValue, "miter")) {
            *(int*)pValue = 0;
            bParsed = true;
        } else if (!V_stricmp_fast(pszValue, "round")) {
            *(int*)pValue = 1;
            bParsed = true;
        } else if (!V_stricmp_fast(pszValue, "bevel")) {
            *(int*)pValue = 2;
            bParsed = true;
        } else {
            Msg("unknown strokeLineJoin value: %s\n", pszValue);
        }
        break;

    case 8: // str "unknown fill-rule value"
    case 10: // nonzero / evenodd, shares the fill-rule handling
        if (!V_stricmp_fast(pszValue, "nonzero")) {
            *(int*)pValue = 0;
            bParsed = true;
        } else if (!V_stricmp_fast(pszValue, "evenodd")) {
            *(int*)pValue = 1;
            bParsed = true;
        } else {
            Msg("unknown fill-rule value: %s\n", pszValue);
        }
        break;

    case 9: // str "Invalid clip-path"
        if (pElementStrings) {
            if (FUN_bac510(pValue, pElementStrings, pszValue, false)) {
                bParsed = true;
            } else {
                Msg("Invalid clip-path %s, expecting url(#...)\n", pszValue);
            }
        } else {
            Msg("Clip-path not supported unless element string table supplied\n");
        }
        break;

    default:
        Msg("Unknown SVG attribute type\n");
        break;
    }

    if (bParsed)
        *pSetMask |= (1 << nAttribute);
}
