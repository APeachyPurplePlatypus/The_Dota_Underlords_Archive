// src: public SDK game/shared/blackbox_helper.cpp BlackBox_Record; str "blackbox", "Invalid blackbox type: %s\n"
#include <stdarg.h>
#include "source2/interfaces/iblackbox.h"
#include "source2/tier1/convar.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);
extern "C" __declspec(dllimport) void Msg(const char* pszFormat, ...);

// client.dll:0x7bec60 (386 B)
void BlackBox_Record(const char* type, const char* pFormat, ...) {
    static ConVarRef blackbox("blackbox");
    if (!blackbox.IsValid() || !blackbox.GetBool())
        return;

    if (!blackboxrecorder)
        return;

    int type_num;
    for (type_num = 0; type_num < blackboxrecorder->GetTypeCount(); ++type_num) {
        if (!V_stricmp_fast(blackboxrecorder->GetTypeName(type_num), type))
            break;
    }

    if (type_num >= blackboxrecorder->GetTypeCount()) {
        Msg("Invalid blackbox type: %s\n", type);
        return;
    }

    char szMessage[1024];
    va_list argptr;
    va_start(argptr, pFormat);
    V_vsnprintf(szMessage, sizeof(szMessage), pFormat, argptr);
    va_end(argptr);

    blackboxrecorder->Record(type_num, szMessage);
}
