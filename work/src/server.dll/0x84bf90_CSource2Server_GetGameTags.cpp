// src: RTTI (.?AVCSource2Server@@ in server.dll);
//      str (`"g:l4d2,"` at server.dll:0xf27098);
//      imp:tier0.dll!V_snprintf.
// Reconstructed Source 2 server CSource2Server::GetGameTags (server.dll:0x84bf90, 83 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#include <stddef.h>
#include <string.h>

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);

class CSource2Server {
public:
    virtual void GetGameTags(char* pOutTags, size_t nMaxLen); // server.dll:0x84bf90 (guess: slot/name from "g:l4d2," tag formatting)
};

// server.dll:0x84bf90 (83 B)
void CSource2Server::GetGameTags(char* pOutTags, size_t nMaxLen) {
    char* pStart = pOutTags;
    V_snprintf(pOutTags, static_cast<int>(nMaxLen), "g:l4d2,");
    pOutTags += static_cast<int>(strlen(pOutTags));
    if (pOutTags > pStart) {
        pOutTags[-1] = '\0';
    }
}
