#pragma once
// src: server.dll:0x3a5850 (SetThink / SetContextThink core), server.dll:0xbdf690 (MurmurHash2),
//      imp:vstdlib.dll!RegisterStringToken, server.dll:0x125b31c (string-token registration flag);
//      str ("__DefaultScriptThinkContext" @ 0xe12a38).
// Own declarations: the shared CBaseEntity::SetThink declaration (server_entities.h) types the think-context
// argument as `const char*`, but server.dll passes a 32-bit MurmurHash2 string token (seed 0x31415926) in r9d.
#include <stddef.h>
#include <stdint.h>

#include "../../../include/source2/server_entities.h"

uint32_t MurmurHash2(const char* pszKey, uint32_t nSeed);                                        // src: server.dll:0xbdf690
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszStr, bool bCaseSensitive, bool bStore); // src: imp:vstdlib.dll!RegisterStringToken
extern bool g_bRegisterStringTokens;                                                             // src: server.dll:0x125b31c

// Same name and 4-byte layout as the think-context hash of server_item_generic.h (not included here).
class CThinkContextHash {
public:
    explicit CThinkContextHash(const char* pszString) {
        m_nHash = 0;
        if (pszString && *pszString) {
            m_nHash = MurmurHash2(pszString, 0x31415926u);
            if (g_bRegisterStringTokens) {
                RegisterStringToken(m_nHash, pszString, false, true);
            }
        }
    }
    uint32_t m_nHash;
};

void FUN_003a5850(CBaseEntity* pEnt, void (*pfnThink)(), float flNextThink, CThinkContextHash hContext, void* pCtx); // src: server.dll:0x3a5850
