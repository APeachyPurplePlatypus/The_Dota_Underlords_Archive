// src: disasm server.dll:0xb0fbf0 / client.dll:0xa443c0 (539 B x2), called by the "bezier" sample reader server.dll:0xb12210:
//      reads "unified", "unweighted", "in <a> <b>" and "out <a> <b>" of a curve sample. guess: all names

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* pStr1, const char* pStr2); // src: imp:tier0.dll
extern "C" __declspec(dllimport) double V_atof(const char* pStr);                          // src: imp:tier0.dll
__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator,
                                         CUtlVector<char*, CUtlMemory<char*, int> >& outStrings); // src: imp:vstdlib.dll

struct BezierTangents_t {
    bool Parse(const CUtlString& text); // src: server.dll:0xb0fbf0

    float m_flInSlope;   // +0x00 default 0
    float m_flInWeight;  // +0x04 default 0.1
    float m_flOutSlope;  // +0x08 default 0
    float m_flOutWeight; // +0x0c default 0.1
    bool m_bUnified;     // +0x10
    bool m_bUnweighted;  // +0x11
};

bool BezierTangents_t::Parse(const CUtlString& text) {
    CUtlVector<char*> vecTokens;
    V_SplitString(text.Get(), " ", vecTokens);

    for (int i = 0; i < vecTokens.Count(); i++) {
        const char* pszToken = vecTokens[i];
        if (V_stricmp_fast(pszToken, "unified") == 0) {
            m_bUnified = true;
        } else if (V_stricmp_fast(pszToken, "unweighted") == 0) {
            m_bUnweighted = true;
        } else if (V_stricmp_fast(pszToken, "in") == 0) {
            if (vecTokens.Count() > i + 2) {
                m_flInSlope = static_cast<float>(V_atof(vecTokens[i + 1]));
                m_flInWeight = static_cast<float>(V_atof(vecTokens[i + 2]));
                i += 2;
            }
        } else if (V_stricmp_fast(pszToken, "out") == 0) {
            if (vecTokens.Count() > i + 2) {
                m_flOutSlope = static_cast<float>(V_atof(vecTokens[i + 1]));
                m_flOutWeight = static_cast<float>(V_atof(vecTokens[i + 2]));
                i += 2;
            }
        }
    }

    // V_SplitString hands out heap copies
    for (int i = 0; i < vecTokens.Count(); i++) {
        g_pMemAlloc->Free(vecTokens[i]);
    }
    return true;
}
