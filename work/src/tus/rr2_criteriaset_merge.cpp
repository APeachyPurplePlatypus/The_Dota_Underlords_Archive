// src: str "SplitContext:  warning, ignoring context '%s', missing colon separator!\n"
//      str "SplitContext:  warning, ignoring context '%s', missing comma separator!  Entire context was '%s'.\n"
//      public counterpart: Source SDK 2013 responserules/runtime (response_system.cpp SplitContext, criteriaset.cpp
//      CriteriaSet::AppendCriteria / Merge).
// One translation unit for server.dll:0xbd6b00 SplitContext (415 B), 0xbd4600 AppendCriteria (89 B, client.dll:0xbf35b0)
// and 0xbd58b0 Merge (596 B, 3 chunks): the shipped Merge inlines the other two.
#include <string.h>

#include "source2/tier1_heap_kv_p23.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLen); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) float V_atofloat32(const char* pStr);                      // src: imp:tier0.dll!V_atofloat32
}
__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ

#define Q_strncpy _V_strncpy
#define Q_strstr strstr
#define Q_strlen strlen
#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b))
#endif

// src: str "SplitContext:" (server.dll:0xbd6b00); Format: key:value[:duration][,key:value...]
const char* SplitContext(const char* raw, char* key, int keylen, char* value, int valuelen, float* duration, const char* entireContext) {
    const char* colon1 = Q_strstr(raw, ":");
    if (!colon1) {
        DevMsg("SplitContext:  warning, ignoring context '%s', missing colon separator!\n", raw);
        *key = *value = 0;
        return nullptr;
    }

    int len = (int)(colon1 - raw);
    Q_strncpy(key, raw, MIN(len + 1, keylen));
    key[MIN(len, keylen - 1)] = 0;

    bool last = false;
    const char* end = Q_strstr(colon1 + 1, ",");
    if (!end) {
        int remaining = (int)Q_strlen(colon1 + 1);
        end = colon1 + 1 + remaining;
        last = true;
    }

    const char* colon2 = Q_strstr(colon1 + 1, ":");
    if (colon2 && (colon2 < end)) {
        if (duration)
            *duration = V_atofloat32(colon2 + 1);

        char durationStartChar = *(colon2 + 1);
        if (durationStartChar < '0' || durationStartChar > '9') {
            DevMsg("SplitContext:  warning, ignoring context '%s', missing comma separator!  Entire context was '%s'.\n", raw, entireContext);
            *key = *value = 0;
            return nullptr;
        }

        len = MIN((int)(colon2 - (colon1 + 1)), valuelen - 1);
        Q_strncpy(value, colon1 + 1, len + 1);
        value[len] = 0;
    } else {
        if (duration)
            *duration = 0.0f;

        len = MIN((int)(end - (colon1 + 1)), valuelen - 1);
        Q_strncpy(value, colon1 + 1, len + 1);
        value[len] = 0;
    }

    return last ? nullptr : end + 1;
}

// src: server.dll:0xbd4600, client.dll:0xbf35b0 (SDK 2013: AppendCriteria(ComputeCriteriaSymbol(pCriteriaName), value, weight))
void CResponseCriteriaSet::AppendCriteria(const char* pCriteriaName, const char* value, float weight) {
    CUtlSymbol criterion = rr2::g_pResponseCriteriaSymbols->AddString(pCriteriaName);
    AppendCriteria(criterion, value, weight);
}

// src: server.dll:0xbd58b0
void CResponseCriteriaSet::Merge(const char* modifiers) {
    if (modifiers == NULL)
        return;

    char copy_modifiers[255];
    const char* pCopy;
    char key[256] = {0};
    char value[256] = {0};

    Q_strncpy(copy_modifiers, modifiers, sizeof(copy_modifiers));
    pCopy = copy_modifiers;

    while (pCopy) {
        pCopy = SplitContext(pCopy, key, sizeof(key), value, sizeof(value), NULL, modifiers);

        if (*key && *value) {
            AppendCriteria(key, value, 1);
        }
    }
}
