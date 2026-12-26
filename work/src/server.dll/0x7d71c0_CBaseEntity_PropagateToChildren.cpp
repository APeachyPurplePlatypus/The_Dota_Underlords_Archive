// src: disasm (server.dll:0x7d71c0, 133 B)
#include <cstdint>

class CBaseEntity_7d71c0;

struct CSceneNode_7d71c0 {
    void* m_vptr;
    void* m_pTransformWorld;
    void* m_pNodeToWorld;
    void* m_pNodeParentData;
    void* m_pHierarchyFlags;
    void* m_pAttachMeta;
    void* m_pSpatialEntry;
    void* m_pRenderLink;
    CBaseEntity_7d71c0* m_pOwner;
    uint64_t m_pParent;
    CSceneNode_7d71c0* m_pChild;
    CSceneNode_7d71c0* m_pNextPeer;
};
static_assert(__builtin_offsetof(CSceneNode_7d71c0, m_pOwner) == 0x40, "owner");
static_assert(__builtin_offsetof(CSceneNode_7d71c0, m_pChild) == 0x50, "child");
static_assert(__builtin_offsetof(CSceneNode_7d71c0, m_pNextPeer) == 0x58, "peer");

class CBaseEntity_7d71c0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual void v55(); virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61();
    virtual void OnChildFloatChanged(float flVal); // +0x1f0 (slot 62)

    uint64_t m_aFields08[0x33];
    CSceneNode_7d71c0* m_pSceneNode;
    uint8_t m_aFields1a8[0x65];
    uint8_t m_MoveType;

    CBaseEntity_7d71c0* FirstMoveChild() const {
        CSceneNode_7d71c0* pChild = m_pSceneNode->m_pChild;
        return pChild ? pChild->m_pOwner : nullptr;
    }
    CBaseEntity_7d71c0* NextMovePeer() const {
        CSceneNode_7d71c0* pPeer = m_pSceneNode->m_pNextPeer;
        return pPeer ? pPeer->m_pOwner : nullptr;
    }
    void PropagateToChildren(float flVal);
};
static_assert(__builtin_offsetof(CBaseEntity_7d71c0, m_pSceneNode) == 0x1a0, "node");
static_assert(__builtin_offsetof(CBaseEntity_7d71c0, m_MoveType) == 0x20d, "movetype");

void CBaseEntity_7d71c0::PropagateToChildren(float flVal) {
    for (CBaseEntity_7d71c0* pChild = FirstMoveChild(); pChild != nullptr; pChild = pChild->NextMovePeer()) {
        if (pChild->m_MoveType != 6) {
            pChild->OnChildFloatChanged(flVal);
        }
        if (pChild->FirstMoveChild()) {
            pChild->PropagateToChildren(flVal);
        }
    }
}
