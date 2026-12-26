// src: client.dll 0xaf4490..0xaf4c80: panorama event-argument text parsers, one overload per
//      argument type; every one reads its token with the shared reader FUN_af55a0 (the only
//      callers of 0xaf55a0 are these overloads and 0xaf48d0). Overload names follow the
//      declarations already used by recorded callers in include/panorama_event_args.h.
//      str "min-distance" @ 0xcbd668, "topleft" @ 0xe8c138, "bottomright" @ 0xe8c288,
//      "center" @ 0xd198b0, "default" @ 0xd00b98;
//      imp:tier0.dll!V_atoi, V_atof, V_strtoui64, V_stricmp_fast, g_pMemAlloc
// Area recipe: tier1/panorama (14.29.30037, --profile valve, /fp:fast).
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "../../include/source2/tier1/utlbuffer.h"
#include "include/panorama_event_args.h"

extern "C" __declspec(dllimport) int V_atoi(const char* str);                                  // src: imp:tier0.dll!V_atoi
extern "C" __declspec(dllimport) double V_atof(const char* str);                               // src: imp:tier0.dll!V_atof
extern "C" __declspec(dllimport) uint64_t V_strtoui64(const char* pString, char** pEnd, int nBase); // src: imp:tier0.dll!V_strtoui64
extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);           // src: imp:tier0.dll!V_stricmp_fast

namespace panorama {

class IUIPanel;

// client.dll:0xaf55a0 - copies the next argument token of an event string into buf and
// advances *ppEnd past it; real name unknown.
bool FUN_af55a0(CUtlBuffer& buf, const char* pszText, const char** ppEnd);

// client.dll:0xaf4490 (byte-sized integer argument)
bool ParseEventArg(unsigned char* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    const char* pszToken = (const char*)buf.Base();
    *pOut = (unsigned char)V_atoi(pszToken);
    if (*pOut == 0 && pszToken[0] != '0')
        return false;
    return true;
}

// client.dll:0xaf4530 (int argument)
bool ParseEventArg(int* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    const char* pszToken = (const char*)buf.Base();
    *pOut = V_atoi(pszToken);
    if (*pOut == 0 && pszToken[0] != '0')
        return false;
    return true;
}

// client.dll:0xaf45d0 (float argument)
bool ParseEventArg(float* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    *pOut = (float)V_atof((const char*)buf.Base());
    return true;
}

// Heap copy of the token handed to the event; the shipped code inlines it (real helper name unknown).
static char* StrDup(const char* pszSrc)
{
    if (!pszSrc)
        return NULL;
    size_t nLen = (int)strlen(pszSrc);
    char* pszCopy = (char*)g_pMemAlloc->Alloc(nLen + 1);
    strcpy(pszCopy, pszSrc);
    return pszCopy;
}

// client.dll:0xaf47f0 (string argument, heap copy owned by the event)
bool ParseEventArg(const char** ppOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    *ppOut = StrDup((const char*)buf.Base());
    return true;
}

// guess: enum name; the keywords are the scroll-into-view behaviours of the panel scroll events
enum ScrollBehavior_t : uint8_t {
    SCROLL_BEHAVIOR_MIN_DISTANCE = 0, // str "min-distance", "default"
    SCROLL_BEHAVIOR_TOP_LEFT = 1,     // str "topleft"
    SCROLL_BEHAVIOR_BOTTOM_RIGHT = 2, // str "bottomright"
    SCROLL_BEHAVIOR_CENTER = 3,       // str "center"
};

// client.dll:0xaf4a20 (scroll behaviour keyword argument)
bool ParseEventArg(ScrollBehavior_t* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    const char* pszToken = (const char*)buf.Base();
    *pOut = SCROLL_BEHAVIOR_MIN_DISTANCE;
    if (V_stricmp_fast(pszToken, "min-distance") == 0)
        *pOut = SCROLL_BEHAVIOR_MIN_DISTANCE;
    else if (V_stricmp_fast(pszToken, "topleft") == 0)
        *pOut = SCROLL_BEHAVIOR_TOP_LEFT;
    else if (V_stricmp_fast(pszToken, "bottomright") == 0)
        *pOut = SCROLL_BEHAVIOR_BOTTOM_RIGHT;
    else if (V_stricmp_fast(pszToken, "center") == 0)
        *pOut = SCROLL_BEHAVIOR_CENTER;
    else if (V_stricmp_fast(pszToken, "default") == 0)
        *pOut = SCROLL_BEHAVIOR_MIN_DISTANCE;
    else
        return false;
    return true;
}

// client.dll:0xaf4b30 (64-bit unsigned argument, base 10)
bool ParseEventArg(uint64_t* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    const char* pszToken = (const char*)buf.Base();
    *pOut = V_strtoui64(pszToken, NULL, 10);
    if (*pOut == 0 && pszToken[0] != '0')
        return false;
    return true;
}

// client.dll:0xaf4bd0 (boolean argument: 1/0, T/F, t/f by first character)
bool ParseEventArg(bool* pOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    CUtlBuffer buf;
    if (!FUN_af55a0(buf, pszText, ppEnd))
        return false;
    switch (((const char*)buf.Base())[0]) {
    case '1': case 'T': case 't':
        *pOut = true;
        return true;
    case '0': case 'F': case 'f':
        *pOut = false;
        return true;
    }
    return false;
}

} // namespace panorama
