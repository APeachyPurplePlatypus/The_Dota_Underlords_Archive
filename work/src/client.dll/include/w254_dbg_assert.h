#pragma once
// src: imp:tier0.dll!AssertMsg_ConditionFailed; per-site descriptors read off client.dll .rdata
//      (e.g. 0xcde6c0: hit-counter ptr, null, file, function, expression, line string, 0x16).
// Assert() as the shipped tier1 template code expands it: a constant per-site descriptor and a
// null message; a true result from tier0 breaks into the debugger.

#include <intrin.h>

// guess: field names / meaning of the per-site descriptor (layout as stored in .rdata)
struct AssertSiteInfo_t {
    int* m_pnHitCount;          // guess: per-site counter in .data
    const char* m_pszReserved;  // null at every site seen
    const char* m_pszFile;      // __FILE__
    const char* m_pszFunction;  // __FUNCTION__
    const char* m_pszExpression;
    const char* m_pszLine;      // line number as a string
    int m_nFlags;               // guess: 0x16 at every site seen
};

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(const AssertSiteInfo_t* pInfo, const char* pszFormat, ...); // src: imp:tier0.dll!AssertMsg_ConditionFailed

#define W254_STR2(x) #x
#define W254_STR(x) W254_STR2(x)

#define Assert(_exp) \
    do { \
        if (!(_exp)) { \
            static int s_nHitCount = 0; \
            static const AssertSiteInfo_t s_Info = { &s_nHitCount, nullptr, __FILE__, __FUNCTION__, #_exp, W254_STR(__LINE__), 0x16 }; \
            if (AssertMsg_ConditionFailed(&s_Info, nullptr)) \
                __debugbreak(); \
        } \
    } while (0)
