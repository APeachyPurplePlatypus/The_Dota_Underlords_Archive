// src: str "%s %s"; callers server.dll:0x08bf80/0x08bfd0/0x08c020 register it as the completion callback of
//      "nav_clear_attribute" and its siblings (Source SDK 2013 nav_area.cpp NavAttributeAutocomplete).
// server.dll:0xbb84f0 (503 B chain, 7 chunks).
// Recipe: library area (navlib neighbours), 14.29.30037 valve.
#include <string.h>
#include "source2/navlib_ext.h"
#include "source2/tier1_containers.h"

extern "C" {
__declspec(dllimport) void _V_strncpy(char* pDest, const char* pSrc, int maxLenInChars); // src: imp:tier0.dll!_V_strncpy
__declspec(dllimport) int _V_strnicmp_fast(const char* s1, const char* s2, int n);        // src: imp:tier0.dll!_V_strnicmp_fast
}

// tier1 CUtlString::Format (server.dll:0xbdcec0); not declared on the frozen shared CUtlString.
void FUN_bdcec0(CUtlString* pString, const char* pszFormat, ...);

// tier0 strtools.h
inline int V_strlen(const char* pStr) { return (int)strlen(pStr); }

#define COMMAND_COMPLETION_MAXITEMS 64
#define COMMAND_COMPLETION_ITEM_LENGTH 64

void NavAttributeAutocomplete(const char* input, CUtlVector<CUtlString>& commands)
{
    if (V_strlen(input) >= COMMAND_COMPLETION_ITEM_LENGTH)
        return;

    char command[COMMAND_COMPLETION_ITEM_LENGTH + 1];
    _V_strncpy(command, input, sizeof(command));

    // skip to start of argument
    char* partialArg = strrchr(command, ' ');
    if (partialArg == nullptr)
        return;

    // chop command from partial argument
    *partialArg = '\0';
    ++partialArg;

    int partialArgLength = V_strlen(partialArg);

    for (int i = 0; i < g_NavAttributes.Count(); ++i)
    {
        if (commands.Count() >= COMMAND_COMPLETION_MAXITEMS)
            break;

        if (!_V_strnicmp_fast(g_NavAttributes[i].m_pszName, partialArg, partialArgLength))
        {
            int idx = commands.AddToTail();
            FUN_bdcec0(&commands[idx], "%s %s", command, g_NavAttributes[i].m_pszName);
        }
    }
}
