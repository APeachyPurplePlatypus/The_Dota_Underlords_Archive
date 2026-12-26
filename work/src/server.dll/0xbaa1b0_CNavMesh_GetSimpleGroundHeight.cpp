// src: public Source SDK 2013 game/server/nav_mesh.cpp CNavMesh::GetSimpleGroundHeight (server.dll:0xbaa1b0)
#include <stddef.h>
#include <stdint.h>
#include "source2/server_gamemovement.h"

extern uint64_t g_nNavGroundTraceMask;  // server.dll:0x1135fe8

class CNavArea;
class INavGenerationState;
class INavPlaceProvider;

class INavPhysicsWorld {
public:
    virtual ~INavPhysicsWorld();
    virtual void TraceLine(const Vector& vStart, const Vector& vEnd, uint64_t nMask,
                           ITraceFilter* pFilter, int nCollisionGroup, int nFlags, CGameTrace* pTrace); // +0x08
    virtual void TraceBox(const Vector& vStart, const Vector& vEnd, const Vector& vMins, const Vector& vMaxs,
                          uint64_t nMask, ITraceFilter* pFilter, CGameTrace* pTrace); // +0x10
};

class CNavMesh {
public:
    virtual ~CNavMesh();

    bool GetSimpleGroundHeight(const Vector& vPos, float* pHeight, Vector* pNormal) const;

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
};
static_assert(offsetof(CNavMesh, m_pPhysicsWorld) == 0x48, "CNavMesh::m_pPhysicsWorld");

// server.dll:0xbaa1b0
bool CNavMesh::GetSimpleGroundHeight(const Vector& vPos, float* pHeight, Vector* pNormal) const {
    Vector vTo(vPos.x, vPos.y, vPos.z - 9999.9f);
    CGameTrace tr;
    m_pPhysicsWorld->TraceLine(vPos, vTo, g_nNavGroundTraceMask, nullptr, 4, 1, &tr);
    if (tr.m_bStartInSolid)
        return false;

    *pHeight = tr.m_vEndPos.z;
    if (pNormal)
        *pNormal = tr.m_vHitNormal;
    return true;
}
