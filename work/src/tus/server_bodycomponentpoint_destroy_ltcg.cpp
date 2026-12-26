// src: RTTI (.?AV?$CEntityComponentHelperT@VCBodyComponentPoint@@V?$CEntityComponentHelperReferenced@VCBodyComponentPoint@@@@@@,
//      slot 5: server.dll:0x0adfc0 / client.dll:0x2531d0, 159 B, 3-chunk chain 35 + 113 + 11 B);
//      schema (work/schemas/server.dll.json: CBodyComponent 0x40, CBodyComponentPoint 0x1c0).
// Canonical /GL LTCG unity group: inlines CGameSceneNode::~CGameSceneNode (server.dll:0x0afa30) and CBodyComponent
// SceneNodeEntries teardown with exact instruction scheduling.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_body_component_base_animating.h"

#include "../server.dll/0x0afa30_CGameSceneNode.cpp"

// src: schema - server.dll CBodyComponentPoint (sizeof 0x1c0)
class CBodyComponentPoint : public CBodyComponent {
public:
    CGameSceneNode m_sceneNode;
    CNetworkVarChainer __m_pChainEntity;
    uint64_t m_nPointChainTail1b8;
};
static_assert(offsetof(CBodyComponentPoint, __m_pChainEntity) == 0x1a0, "CBodyComponentPoint::__m_pChainEntity");
static_assert(sizeof(CBodyComponentPoint) == 0x1c0, "CBodyComponentPoint size");

template<class T>
class CEntityComponentHelperReferenced {
public:
    virtual ~CEntityComponentHelperReferenced() = default;
};

template<class T, class Base>
class CEntityComponentHelperT : public Base {
public:
    virtual void DestroyComponent(void* pEntity, T** ppComponent);
};

// src: guess - DestroyComponent destructs and frees the referenced CBodyComponentPoint, then clears the pointer.
template<>
void CEntityComponentHelperT<CBodyComponentPoint, CEntityComponentHelperReferenced<CBodyComponentPoint>>::DestroyComponent(
    void*, CBodyComponentPoint** ppComponent) {
    if (auto* pComponent = *ppComponent) {
        pComponent->~CBodyComponentPoint();
        g_pMemAlloc->Free(*ppComponent);
        *ppComponent = nullptr;
    }
}
