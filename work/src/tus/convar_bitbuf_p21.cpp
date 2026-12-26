// src: public/tier1/convar.h, public/tier1/bitbuf.h; imp:tier0.dll!ThreadInMainThread.
// Reconstructed Source 2 Tier1 CCommand/ConVarRef Init, BitBuf Reader & Main-Thread Scope TU.

#include "source2/convar_bitbuf_p21.h"

CCommand::CCommand() {
    if (!g_bCommandBreakSetInitialized) {
        g_bCommandBreakSetInitialized = true;
        CharacterSetBuild(&g_CommandDefaultBreakSet, "{}()':");
    }
    m_nArgc = 0;
    m_nArgv0Size = 0;
    m_pArgSBuffer[0] = '\0';
}

CConVarRefInit::CConVarRefInit(const char* pszName) {
    Init(pszName, false);
}

bool CBitBufReadOps::ReadBytes(void* pOut, int nBytes) {
    ReadBits(pOut, nBytes << 3);
    return !m_bOverflow;
}

float CBitBufReadOps::ReadFloat() {
    float flVal;
    ReadBits(&flVal, 32);
    return flVal;
}

CMainThreadAllocScope::CMainThreadAllocScope() {
    if (ThreadInMainThread()) {
        ++g_nMainThreadAllocScopeDepth;
        g_bMainThreadAllocEnabled = false;
    }
}
