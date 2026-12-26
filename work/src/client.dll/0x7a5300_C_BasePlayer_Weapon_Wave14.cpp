// src: RTTI (.?AVC_BasePlayer@@ in client.dll; imp:vstdlib.dll!RegisterStringToken)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BasePlayer Wave 14 method (1 RVA in client.dll, +119 B):
//   C_BasePlayer::GetLadderSurface (0x7b2030, 119 B; slot 389, public SDK name).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/interfaces/ivphysics2.h"

extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t nHash, const char* pszString, const char* pszFile, bool bFlag);

struct CPlayerTokenHelpers {
    static uint32_t MurmurHash2String(const char* pszString, uint32_t nSeed); // src: client.dll:0xbf8b40
};

extern bool g_bRegisterStringTokens; // src: client.dll:0x112d9a8

struct CPlayerStringToken {
    uint32_t m_nHashCode;
    explicit CPlayerStringToken(const char* pszString) : m_nHashCode(0) {
        if (pszString && pszString[0] != '\0') {
            m_nHashCode = CPlayerTokenHelpers::MurmurHash2String(pszString, 0x31415926u);
            if (g_bRegisterStringTokens) {
                RegisterStringToken(m_nHashCode, pszString, nullptr, true);
            }
        }
    }
};

// client.dll:0x7b2030 (119 B)
surfacedata_t* C_BasePlayer::GetLadderSurface(const Vector& /*origin*/, const char* pszSurfaceName) {
    IPhysicsSurfaceProperties* pSurfaceProperties = g_pPhysics2->GetSurfaceProperties();
    CPlayerStringToken tok(pszSurfaceName);
    return pSurfaceProperties->GetSurfaceData(tok.m_nHashCode, 0);
}
