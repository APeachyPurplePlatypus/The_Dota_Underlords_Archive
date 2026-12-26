// src: guess - panorama::ParseEventArg(IUIEvent**, IUIPanel*, const char*, const char**)
//      (client.dll:0xaf4670, 380 B); overload of the panorama event-argument parser family
//      (work/include/source2/panorama_event_parse.h, client.dll 0xaf4490..0xaf4c80).
//      Calls CUtlBuffer::CUtlBuffer (client.dll:0xc10180), ReadQuotedEventArgToken
//      (client.dll:0xaf56d0), and g_pUIEngine->CreateEventFromString (client.dll:0x1121670,
//      IUIEngine vtable +0x450).
// Area recipe: panorama (14.29.30148, --profile valve, /Ob3 /fp:fast /Iwork/include)
#include <stdint.h>
#include <stddef.h>

#include "../../include/source2/tier1/utlbuffer.h"
#include "../../include/source2/panorama/iuiengine.h"

namespace panorama {

class IUIPanel;
class IUIEvent;

// src: guess - reads a single-quoted event string token into buf (client.dll:0xaf56d0)
bool ReadQuotedEventArgToken(CUtlBuffer& buf, const char* pszText, const char** ppEnd);

static bool IsEventArgWhitespace(char c)
{
    switch (c) {
    case '\t': case '\n': case '\v': case '\f': case '\r': case ' ':
        return true;
    }
    return false;
}

static const char* SkipEventArgWhitespace(const char* psz)
{
    while (IsEventArgWhitespace(*psz))
        ++psz;
    return psz;
}

// client.dll:0xaf4670 (380 B)
bool ParseEventArg(IUIEvent** ppOut, IUIPanel* pPanel, const char* pszText, const char** ppEnd)
{
    pszText = SkipEventArgWhitespace(pszText);

    IUIEvent* pEvent;
    if (*pszText == '\'') {
        CUtlBuffer buf;
        if (!ReadQuotedEventArgToken(buf, pszText, ppEnd))
            return false;

        const char* pszDummyEnd = nullptr;
        pEvent = g_pUIEngine->CreateEventFromString(pPanel, (const char*)buf.Base(), &pszDummyEnd);
    } else {
        pEvent = g_pUIEngine->CreateEventFromString(pPanel, pszText, ppEnd);
        if (pEvent && **ppEnd == ',') {
            ++(*ppEnd);
        }
    }

    if (!pEvent) {
        *ppOut = nullptr;
        return false;
    }

    *ppOut = pEvent;
    return true;
}

} // namespace panorama
