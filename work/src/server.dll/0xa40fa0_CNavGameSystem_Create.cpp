// src: RTTI .?AV?$CGameSystemReallocatingFactory@VCNavGameSystem@@V1@@@ (vtable slot 0 -> server.dll:0xa40fa0);
//      str "sv_no_navmesh" (its registration 0x8de80 names the object 0x1293800).
#include "source2/server_nav_gamesystem.h"
#include "source2/server_entities.h" // ConVar

extern ConVar sv_no_navmesh; // server.dll:0x1293800

// src: public SDK tier1/utlrbtree.h
template <typename T>
class CDefOps {
public:
    static bool LessFunc(const T& lhs, const T& rhs) { return (lhs < rhs); }
};
#define DefLessFunc(type) CDefOps<type>::LessFunc

inline CNavGameSystem::CNavGameSystem() {
    m_mapSpawnGroupNavMeshes.SetLessFunc(DefLessFunc(uint32_t)); // SDK macro SetDefLessFunc
    m_pDefaultNavMesh = sv_no_navmesh.GetInt() ? nullptr : NavMeshFactory();
}

template class CGameSystemReallocatingFactory<CNavGameSystem, CNavGameSystem>; // server.dll:0xa40fa0 (149 B)
