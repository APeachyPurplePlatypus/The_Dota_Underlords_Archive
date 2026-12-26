// src: RTTI (CGameSystemReallocatingFactory<CSceneManager, CSceneManager>, CSceneManager : CAutoGameSystem), server.dll:0x962ff0 (124 B)
#include "source2/entity_common.h"

class CSceneManager : public CAutoGameSystem {
public:
    CSceneManager() {}

    void* m_pReserved10;
    CUtlVector<void*> m_vecScenes;
    CUtlVector<void*> m_vecActive;
};
static_assert(sizeof(CSceneManager) == 0x48, "CSceneManager size");

template class CGameSystemReallocatingFactory<CSceneManager, CSceneManager>;
