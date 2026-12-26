// src: str "SplitContext:  warning, ignoring context '%s', missing colon separator!\n"
//      str "SplitContext:  warning, ignoring context '%s', missing comma separator!  Entire context was '%s'.\n"
//      server.dll:0xbd6b00 (415 B); public counterpart: Source SDK 2013 responserules/runtime/response_system.cpp SplitContext().
// Response-rules library (tier1 area recipe: 14.29.30037, --profile valve, /fp:fast).
// This build also writes 0 to *duration when the context carries no duration field.
#include <string.h>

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
