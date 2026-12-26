// src: guess - trace downward from position to sample ground point and surface normal (server.dll:0xba81c0)
#include <stddef.h>
#include <stdint.h>
#include "source2/server_gamemovement.h"

extern uint64_t g_nNavGroundTraceMask;  // server.dll:0x1135fe8 (0x3021)
extern Vector g_vNavGroundTraceMins;    // server.dll:0x1136000 (-0.45, -0.45, 0.0)
extern Vector g_vNavGroundTraceMaxs;    // server.dll:0x1136010 (0.45, 0.45, 55.0)

class CNavArea;
class INavGenerationState;
class INavPlaceProvider;

class INavPhysicsWorld {
public:
    virtual ~INavPhysicsWorld();
    virtual void QueryShape();
    virtual void TraceBox(const Vector& vStart, const Vector& vEnd, const Vector& vMins, const Vector& vMaxs,
                          uint64_t nMask, ITraceFilter* pFilter, CGameTrace* pTrace); // +0x10
};

class CNavMesh {
public:
    virtual ~CNavMesh();

    bool GetGroundHeight(Vector& vPos, Vector& vNormal) const;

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
    Vector m_vWorldMin;                      // +0x50
    Vector m_vWorldMax;                      // +0x5c
    float m_flGenerationStepSize;            // +0x68
    int m_nFileVersion;                      // +0x6c
    int m_nSubVersion;                       // +0x70
    uint32_t m_nSaveBspSize;                 // +0x74
    bool m_bIsLoaded;                        // +0x78
    bool m_bIsOutOfDate;                     // +0x79
    bool m_bIsAnalyzed;                      // +0x7a
    bool m_bIsGenerating;                    // +0x7b
    int m_nMaxPlaceId;                       // +0x7c
    void* m_pPlaceNames;                     // +0x80
    int m_nPlaceCount;                       // +0x88
    int m_nPlaceAlloc;                       // +0x8c
    ITraceFilter* m_pGroundTraceFilter;      // +0x90
};
static_assert(offsetof(CNavMesh, m_pPhysicsWorld) == 0x48, "CNavMesh::m_pPhysicsWorld");
static_assert(offsetof(CNavMesh, m_pGroundTraceFilter) == 0x90, "CNavMesh::m_pGroundTraceFilter");

// server.dll:0xba81c0
bool CNavMesh::GetGroundHeight(Vector& vPos, Vector& vNormal) const {
    CGameTrace tr;
    Vector vStart(vPos.x, vPos.y, vPos.z + 54.9f);
    Vector vEnd = vPos;
    vEnd.z -= 400.0f;

    m_pPhysicsWorld->TraceBox(vStart, vEnd, g_vNavGroundTraceMins, g_vNavGroundTraceMaxs,
                              g_nNavGroundTraceMask, m_pGroundTraceFilter, &tr);

    vPos = tr.m_vEndPos;
    vNormal = tr.m_vHitNormal;
    return !tr.m_bStartInSolid;
}
