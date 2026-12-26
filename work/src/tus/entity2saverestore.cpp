// src: RTTI (??_7CEntity2SaveRestore@@6B@); str `"SAVE/%s/%s.sav"`, `"SAVE/%s.sav"`, `"CSaveMemory"`
// Reconstructed Source 2 Translation Unit: engine/entity2saverestore.cpp
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, zero `/d2`).
// Build variants:
//   - server.dll: plain canonical `14.29.30037 --profile valve`
//   - client.dll: plain canonical `14.29.30037 --profile valve` with `/DCLIENT_DLL`

#include "source2/entity2saverestore.h"

CUtlStringSave CEntity2SaveRestore::BuildSaveFileName(const char* pszSaveName) { // src: RTTI CEntity2SaveRestore vslot 14 (server.dll:0x72c130, client.dll:0x6efbd0, 318B)
    CUtlStringSave sResult;
    if (!pszSaveName || !pszSaveName[0]) {
        return sResult;
    }
    sResult.Set(pszSaveName);
    CUtlStringSave sDir = sResult.DirName();
    if (!m_sSaveSubDir.IsEmpty() && !sDir.IsEqual_FastCaseInsensitive(m_sSaveSubDir.m_pString)) {
        sResult.Format("SAVE/%s/%s.sav", m_sSaveSubDir.Get(), pszSaveName);
        sResult.FixSlashes('\\');
        if (g_pFullFileSystem->FileExists(sResult.Get(), "MOD")) {
            return sResult;
        }
    }
    sResult.Format("SAVE/%s.sav", pszSaveName);
    sResult.FixSlashes('\\');
    return sResult;
}

#ifndef CLIENT_DLL
void CEntity2SaveRestore::Shutdown() { // src: RTTI CEntity2SaveRestore vslot 1 (server.dll:0x72f1e0, 185B, 3-chunk CHAININFO)
    FinishAsyncSave();
    m_pActiveThreadPool = nullptr;
    if (m_pSaveThreadPool) {
        m_pSaveThreadPool->Stop(-1);
        m_pSaveThreadPool->Destroy();
        m_pSaveThreadPool = nullptr;
    }
    if (m_bOwnsSaveContext) {
        g_pSaveRestoreHost->SetSaveContext(nullptr);
        if (m_pSaveContext) {
            delete m_pSaveContext;
        }
    }
    m_pSaveContext = nullptr;
    m_bOwnsSaveContext = false;
}

CSaveRestoreData* CEntity2SaveRestore::AllocSaveData(int nDataSize, int nSymbolCount, float flCurTime, int nTick) { // src: RTTI CEntity2SaveRestore (server.dll:0x728680, 383B)
    if (nDataSize <= 0) {
        nDataSize = 0x500000;
    }
    if (nSymbolCount < 0) {
        nSymbolCount = 0x8000;
    }
    void* pMem = m_SaveMem.Alloc(1, sizeof(CSaveRestoreData) + static_cast<int64_t>(nDataSize) + static_cast<int64_t>(nSymbolCount) * 0xb8);
    if (!pMem) {
        return nullptr;
    }
    CSaveRestoreData* pData = ::new (pMem) CSaveRestoreData(m_pSaveContext);
    char* pBuf = reinterpret_cast<char*>(pData + 1);
    pData->m_pBaseData = pBuf;
    pData->m_pCurrentData = pBuf;
    pData->m_nSize = 0;
    pData->m_nBufferSize = nDataSize;
    char** pTokens = static_cast<char**>(m_SaveMem.Alloc(0xfff, sizeof(char*)));
    if (!pTokens) {
        m_SaveMem.Release();
        return nullptr;
    }
    pData->m_nTokenCount = 0xfff;
    pData->m_pTokens = pTokens;
    memset(pTokens, 0, 0xfff * sizeof(char*));
    pData->m_LevelInfo.m_flTime = flCurTime;
    pData->m_LevelInfo.m_nTick = nTick;
    pData->m_LevelInfo.m_bUseLandmark = false;
    return pData;
}
#endif
