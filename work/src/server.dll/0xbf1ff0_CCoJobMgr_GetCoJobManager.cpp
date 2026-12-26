// src: FUN_bf1ff0 (server.dll:0xbf1ff0 / client.dll:0xc0cbb0, 123 B): calls the CCoJobMgr constructor server.dll:0xbefea0 on
//      a 0x250-byte static (server.dll:0x125b4a0, guard word 0x125b6f0) and registers the atexit stub 0xc4ab30, which
//      runs the destructor 0xbf0190. Area tier1 (cojobmgr.cpp).
// guess: the function name (see tier1/cojobmgr.h).
#include "../../include/source2/tier1/cojobmgr.h"

CCoJobMgr* GetCoJobManager()
{
    static CCoJobMgr s_CoJobMgr;
    return &s_CoJobMgr;
}
