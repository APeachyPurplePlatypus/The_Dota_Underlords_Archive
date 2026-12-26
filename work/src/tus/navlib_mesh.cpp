// Source 2 navlib CNavMesh active-mesh switcher, ladder teardown, and filename resolution.
// src: RTTI CNavMesh; str ("maps\\%s.vpk", "GAME");
//      server.dll:0xba78b0 (SetCurrentNavMesh, 60 B), 0xba7d30 (CNavMesh::DestroyLadders, 82 B exact-refs),
//      server.dll:0xbbfd10 (CNavMesh::GetFilename, 217 B).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include <string.h>
#include "source2/navlib_volumes.h"

// src: server.dll:0x1254320 (g_pFullFileSystem interface used by CNavMesh::GetFilename 0xbbfd10, vfn +0xa8 RelativePathToFullPath)
class INavFileSystem {
public:
    virtual void QueryInterface();
    virtual void Connect();
    virtual void Disconnect();
    virtual void Init();
    virtual void Shutdown();
    virtual void AddSearchPath();
    virtual void RemoveSearchPath();
    virtual void RemoveAllSearchPaths();
    virtual void RemoveSearchPaths();
    virtual void MarkPathIDByRequestOnly();
    virtual void RelativePathToFullPath_Legacy();
    virtual int GetSearchPath();
    virtual void AddPackFile();
    virtual void RemoveFile();
    virtual void RenameFile();
    virtual void CreateDirHierarchy();
    virtual void IsDirectory();
    virtual void FileTimeToString();
    virtual void SetBufferSize();
    virtual void IsOk();
    virtual void EndOfFile();
    virtual const char* RelativePathToFullPath(const char* pFileName, const char* pPathID, char* pLocalPath, int localPathBufferSize, int pathFilter, int* pPathType) = 0; // +0xa8
};
extern INavFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320

static char s_szNavVpkBuf[256];
static char s_szNavFullPath[260];

void SetCurrentNavMesh(CNavMesh* pMesh) {
    if (g_pTheNavMesh) {
        g_pTheNavMesh->OnDeactivate();
    }
    g_pTheNavMesh = pMesh;
    if (pMesh) {
        pMesh->OnActivate();
    }
}

void CNavMesh::DestroyLadders() {
    if (m_pNavEditor) {
        m_pNavEditor->ClearEditState();
    }
    while (m_nLadderCount != 0) {
        DestroyLadder(m_ppLadders[0]);
    }
}

const char* CNavMesh::GetFilename(const char* pszMapName) const {
    V_snprintf(s_szNavVpkBuf, sizeof(s_szNavVpkBuf), "maps\\%s.vpk", pszMapName);
    int nLen = static_cast<int>(strlen(s_szNavVpkBuf));
    const char* pszVpk;
    if (nLen < 3) {
        pszVpk = nullptr;
    } else {
        s_szNavVpkBuf[nLen - 3] = 'v';
        s_szNavVpkBuf[nLen - 2] = 'p';
        s_szNavVpkBuf[nLen - 1] = 'k';
        pszVpk = s_szNavVpkBuf;
    }
    g_pFullFileSystem->RelativePathToFullPath(pszVpk, "GAME", s_szNavFullPath, sizeof(s_szNavFullPath), 0, nullptr);
    int nOutLen = static_cast<int>(strlen(s_szNavFullPath));
    if (nOutLen < 3) {
        return nullptr;
    }
    s_szNavFullPath[nOutLen - 3] = 'n';
    s_szNavFullPath[nOutLen - 2] = 'a';
    s_szNavFullPath[nOutLen - 1] = 'v';
    return s_szNavFullPath;
}
