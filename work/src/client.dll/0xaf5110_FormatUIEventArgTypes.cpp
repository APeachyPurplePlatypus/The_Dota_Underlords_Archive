// src: client.dll:0xaf5110 (409 B) FormatUIEventArgTypes: builds the "type name, type name" argument list text of a
//      panorama UI event from the typeid names and the comma-separated argument-name list of the event macro.
//      Callers: the panorama UI event arg-list builders (work/include/source2/panorama_event_arglist.h).
// Canonical recipe: area=panorama (14.29, --profile valve, /Ob3 /fp:fast).

#include "../../include/source2/tier1/utlstring.h"
#include "../../include/source2/tier1/utlvector.h"
#include "../../include/source2/panorama_event_arglist.h"

__declspec(dllimport) void V_SplitString(const char* pString, const char* pSeparator, CUtlVector<CUtlString>& outStrings, bool bIncludeEmptyStrings = false); // src: imp:tier0.dll
extern "C" __declspec(dllimport) void V_StrTrim(char* pStr); // src: imp:tier0.dll!V_StrTrim

CUtlString FormatUIEventArgTypes(const char** ppTypeNames, int nArgCount, const char* pszArgNames) {
    CUtlString strResult;
    CUtlVector<CUtlString> vecArgNames;
    V_SplitString(pszArgNames, ",", vecArgNames);
    for (int i = 0; i < nArgCount; i++) {
        if (i != 0)
            strResult.Append(", ");
        strResult.Append(ppTypeNames[i]);
        if (i < vecArgNames.Count()) {
            CUtlString strName;
            strName.Set(vecArgNames[i].Get());
            V_StrTrim(strName.Access());
            strResult.Append(" ");
            strResult.Append(strName.Get());
        }
    }
    return strResult;
}
