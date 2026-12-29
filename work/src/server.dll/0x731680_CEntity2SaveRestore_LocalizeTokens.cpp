// src: RTTI CEntity2SaveRestore (vtable slot 33, server.dll:0xef3e18 -> 0x731680, client.dll:0x6f38b0, 599 B);
//      imp:vstdlib.dll!V_SplitString, imp:tier0.dll!CBufferString::Insert/Purge, ILocalize::Find (+0x88).
// Canonical recipe: area=engine (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include "source2/entity2saverestore.h"
#include "source2/interfaces/ilocalize.h"
#include "source2/tier0/bufferstring_growable.h"
#include "source2/tier1/utlstringlist.h"

__declspec(dllimport) void V_SplitString(
    const char* pString,
    const char* pSeparator,
    CUtlVector<char*, CUtlMemory<char*, int>>& outStrings); // src: imp:vstdlib.dll!V_SplitString

// src: guess - splits strInput on spaces, resolves '#' tokens via g_pLocalize->Find, and joins into a CUtlString.
CUtlString CEntity2SaveRestore::LocalizeTokens(const CUtlString& strInput) {
    CBufferStringGrowable<1024> buf;
    CUtlStringList vecTokens;
    V_SplitString(strInput.Get(), " ", vecTokens);

    for (int i = 0; i < vecTokens.Count(); ++i) {
        if (i > 0) {
            buf.Append(" ");
        }
        if (vecTokens[i][0] == '#') {
            buf.Append(g_pLocalize->Find(vecTokens[i]));
        } else {
            buf.Append(vecTokens[i]);
        }
    }

    if (buf.Length() > 0) {
        return buf.Get();
    }
    return strInput;
}
