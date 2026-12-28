// src: guess - loads maps\%s.nav via g_pFullFileSystem into a CNavMesh and invokes a callback (server.dll:0xbbf530)
#include <stddef.h>
#include <stdint.h>
#include "source2/filesystem.h"
#include "source2/tier1/utlbuffer.h"
#include "source2/tier1/utlstring.h"

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // src: imp:tier0.dll!V_snprintf
__declspec(dllimport) void V_FixSlashes(char* pname, char separator);                      // src: imp:tier0.dll!V_FixSlashes
}

extern IFileSystem* g_pFullFileSystem; // src: server.dll:0x1254320

class CNavArea;
class CNavLadder;
class INavGenerationState;
class INavPlaceProvider;
class INavPhysicsWorld;
class CNavSpace;

class INavMeshLoadCallback {
public:
    virtual ~INavMeshLoadCallback();
    virtual void OnNavSpaceLoaded(CNavSpace* pSpace) = 0; // +0x08
};

class CNavMesh {
public:
    virtual ~CNavMesh();                              // +0x00
    virtual void Reset();                             // +0x08
    virtual void Update();                            // +0x10
    virtual void Load();                              // +0x18
    virtual void DestroyArea(CNavArea* pArea);        // +0x20
    virtual void DestroyLadder(CNavLadder* pLadder);  // +0x28
    virtual void OnAreaCreated();                     // +0x30
    virtual void OnAreaDestroyed();                   // +0x38
    virtual void OnActivate();                        // +0x40
    virtual void OnDeactivate();                      // +0x48
    virtual void Save();                              // +0x50
    virtual int LoadFromBuffer(const char* pszMapName, void* pData, int nSize, bool bLoadedFromFile); // +0x58

    int m_nAreaCount;                        // +0x08
    int m_nAreaReserve;                      // +0x0c
    CNavArea** m_ppAreas;                    // +0x10
    void* m_pGridMemory;                     // +0x18
    int m_nGridAlloc;                        // +0x20
    int m_nGridGrow;                         // +0x24
    INavGenerationState* m_pGenerationState; // +0x28
    void* m_pMeshListener;                   // +0x30
    void* m_pMeshAux;                        // +0x38
    INavPlaceProvider* m_pPlaceProvider;     // +0x40
    INavPhysicsWorld* m_pPhysicsWorld;       // +0x48
    CNavSpace* m_pNavSpace;                  // +0x50
    CUtlString m_strFilename;                // +0x58
};
static_assert(offsetof(CNavMesh, m_pNavSpace) == 0x50, "CNavMesh::m_pNavSpace");
static_assert(offsetof(CNavMesh, m_strFilename) == 0x58, "CNavMesh::m_strFilename");

typedef CNavMesh* (*NavMeshCreateFn_t)();
extern void SetCurrentNavMesh(CNavMesh* pMesh); // src: server.dll:0xba78b0

static inline void* UtlMemory_DetachMemory(CUtlMemory<uint8_t>& mem) {
    if (mem.IsExternallyAllocated())
        return nullptr;

    void* pMem = mem.m_pMemory;
    mem.m_pMemory = nullptr;
    mem.m_nAllocationCount = 0;
    return pMem;
}

static inline void* UtlBuffer_DetachMemory(CUtlBuffer& buf) {
    void* pMem = UtlMemory_DetachMemory(buf.m_Memory);
    buf.Clear();
    return pMem;
}

// server.dll:0xbbf350 (466 B, 3 chunks); guess: name
CNavMesh* NavLoadNavMesh(const char* pszMapName, NavMeshCreateFn_t pfnCreate) {
    char szNavFile[256];
    szNavFile[0] = '\0';
    V_snprintf(szNavFile, sizeof(szNavFile), "maps\\%s.nav", pszMapName);
    V_FixSlashes(szNavFile, '\\');

    void* pData = nullptr;
    int nSize = 0;
    {
        CUtlBuffer buf(0x1000, 0x100000, CUtlBuffer::READ_ONLY);
        if (!g_pFullFileSystem->ReadFile(szNavFile, "GAME", buf))
            return nullptr;

        nSize = buf.TellPut();
        pData = UtlBuffer_DetachMemory(buf);
    }

    CNavMesh* pNavMesh = pfnCreate();
    if (pNavMesh && pData) {
        pNavMesh->m_strFilename = szNavFile;
        SetCurrentNavMesh(pNavMesh);
        int nError = pNavMesh->LoadFromBuffer(pszMapName, pData, nSize, false);
        g_pMemAlloc->Free(pData);
        if (nError != 0) {
            delete pNavMesh;
            return nullptr;
        }
    }

    return pNavMesh;
}

// server.dll:0xbbf530
bool NavLoadNavMeshFromFile(const char* pszMapName, NavMeshCreateFn_t pfnCreate, INavMeshLoadCallback* pCallback) {
    if (!pCallback)
        return false;

    char szNavFile[256];
    szNavFile[0] = '\0';
    V_snprintf(szNavFile, sizeof(szNavFile), "maps\\%s.nav", pszMapName);
    V_FixSlashes(szNavFile, '\\');

    void* pData = nullptr;
    int nSize = 0;
    {
        CUtlBuffer buf(0x1000, 0x100000, CUtlBuffer::READ_ONLY);
        if (!g_pFullFileSystem->ReadFile(szNavFile, "GAME", buf))
            return false;

        nSize = buf.TellPut();
        pData = UtlBuffer_DetachMemory(buf);
    }

    CNavMesh* pNavMesh = pfnCreate();
    if (!pNavMesh || !pData)
        return false;

    pNavMesh->m_strFilename = szNavFile;
    int nError = pNavMesh->LoadFromBuffer(pszMapName, pData, nSize, true);
    if (pNavMesh->m_pNavSpace) {
        pCallback->OnNavSpaceLoaded(pNavMesh->m_pNavSpace);
    }

    g_pMemAlloc->Free(pData);
    delete pNavMesh;
    return nError == 0;
}
