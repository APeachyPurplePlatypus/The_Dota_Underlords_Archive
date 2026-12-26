// FUN_9919d0; str "%.6f", "()  ", "%%s  %%c %%10s : %c%%-%d.%ds%c %%s", "%%s  %%c %%10s : %c%%%ds%c %%s".
// guess: builds one line of a console variable listing (callers 0xb062a..0xb123c): name, flag character, value, a
// width-limited column (optionally in parentheses) and a printf-formatted trailer.
// The bracket pair lives in writable data (server.dll .data 0x11ea3c8 "()  "), hence the non-const static array.
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include <stdarg.h>
#include "../../include/source2/tier1/kv3.h"

// tier1 CUtlString::FormatV (server.dll:0xbdcef0); declared free because the shared CUtlStringKV3 declares only Format.
void FUN_bdcef0(CUtlStringKV3* pString, const char* pszFormat, va_list args);

CUtlStringKV3 FUN_9919d0(const CUtlStringKV3& sName, int nColumnWidth, bool bParenthesize, char cFlag, float flValue,
                         const char* pszColumn, const char* pszFormat, ...)
{
    CUtlStringKV3 sTrailer;
    va_list args;
    va_start(args, pszFormat);
    FUN_bdcef0(&sTrailer, pszFormat, args);
    va_end(args);

    CUtlStringKV3 sValue;
    if (flValue != 0.0f)
        sValue.Format("%.6f", flValue);

    CUtlStringKV3 sLineFormat;
    static char s_szBrackets[2][2] = { { '(', ')' }, { ' ', ' ' } };
    const char* pszBrackets = bParenthesize ? s_szBrackets[0] : s_szBrackets[1];
    if (nColumnWidth != -1)
        sLineFormat.Format("%%s  %%c %%10s : %c%%-%d.%ds%c %%s", pszBrackets[0], nColumnWidth, nColumnWidth, pszBrackets[1]);
    else
        sLineFormat.Format("%%s  %%c %%10s : %c%%%ds%c %%s", pszBrackets[0], 25, pszBrackets[1]);

    CUtlStringKV3 sLine;
    sLine.Format(sLineFormat.Get(), sName.Get(), cFlag, sValue.Get(), pszColumn, sTrailer.Get());
    return sLine;
}
