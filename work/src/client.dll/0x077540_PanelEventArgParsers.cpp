// src: FUN_0x077540, FUN_0x147ea0, FUN_0xb22db0 (client.dll): Panorama event parsers that read their
// arguments with the shared ParseEventArg helpers (0xaf4530 int, 0xaf4bd0 bool) and
// return no event object. Recipe: game area, toolset 14.29.30037, /d2OptimizeMagicStatics-.
#include "include/panorama_event_args.h"

namespace panorama {

void* ParseUIEvent_0x077540(IUIContext* pCtx, const char* pszText, const char** ppEnd)
{
    const char* p = pszText;
    int nArg0;
    ParseEventArg(&nArg0, pCtx, pszText, &p);
    return nullptr;
}

// client.dll 0xb22db0 (37 B): same shape as 0x077540 with one bool argument (calls the bool parser 0xaf4bd0);
// rf1 2026-11-29: it was recorded as a twin of the int parser above (ra1 reference-target audit).
void* ParseUIEvent_0xb22db0(IUIContext* pCtx, const char* pszText, const char** ppEnd)
{
    const char* p = pszText;
    bool bArg0;
    ParseEventArg(&bArg0, pCtx, pszText, &p);
    return nullptr;
}

void* ParseUIEvent_0x147ea0(IUIContext* pCtx, const char* pszText, const char** ppEnd)
{
    const char* p = pszText;
    int nArg0 = 0;
    bool bArg1;
    if (ParseEventArg(&nArg0, pCtx, pszText, &p))
        ParseEventArg(&bArg1, pCtx, p, &p);
    return nullptr;
}

}
