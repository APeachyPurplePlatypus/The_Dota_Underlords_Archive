// src: RTTI (.?AVCGameSceneNode@@ in server.dll, scalar deleting destructor);
//      schema (work/schemas/server.dll.json: CGameSceneNode 0x160);
//      reuses work/include/source2/tier0_memalloc_iface.h read-only.
// Reconstructed Source 2 server CGameSceneNode scalar deleting destructor (server.dll:0x0afa30, 101 B).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier0_memalloc_iface.h"

class CGameSceneNode {
public:
    virtual ~CGameSceneNode() {
        if (m_pNextSiblingList) {
            uintptr_t pAligned = reinterpret_cast<uintptr_t>(m_pNextSiblingList) & ~uintptr_t(7);
            g_pMemAlloc->RegionFree(0x37, *reinterpret_cast<void**>(pAligned - 8));
            m_pNextSiblingList = nullptr;
        }
    }

    uint64_t m_bDirtyHierarchyFlags;                  // +0x0008
    float m_mNodeToWorld[12];                         // +0x0010
    void* m_pOwner;                                   // +0x0040
    CGameSceneNode* m_pParent;                        // +0x0048
    CGameSceneNode* m_pChild;                         // +0x0050
    void* m_pNextSiblingHead;                         // +0x0058
    void* m_pNextSiblingList;                         // +0x0060
    void* m_pNextSiblingPrev;                         // +0x0068
    uint64_t m_nNextSiblingMeta;                      // +0x0070
    uint64_t m_hParent[2];                            // +0x0078
    uint8_t m_vecOrigin[0x70];                        // +0x0088 (schema span 112 B)
    float m_angRotation[3];                           // +0x00f8
    float m_flScale;                                  // +0x0104
    float m_vecAbsOrigin[3];                          // +0x0108
    float m_angAbsRotation[3];                        // +0x0114
    float m_flAbsScale;                               // +0x0120
    int16_t m_nParentAttachmentOrBone;                // +0x0124
    bool m_bDebugAbsOriginChanges;                    // +0x0126
    bool m_bDormant;                                  // +0x0127
    uint8_t m_bForceParentToBeNetworked[3];           // +0x0128
    int8_t m_nHierarchicalDepth;                      // +0x012b
    int8_t m_nHierarchyType;                          // +0x012c
    uint8_t m_nDoNotSetAnimTimeInInvalidatePhysics[3];// +0x012d
    uint8_t m_name[24];                               // +0x0130
    uint32_t m_hierarchyAttachName;                   // +0x0148
    float m_flZOffset;                                // +0x014c
    float m_vRenderOrigin[4];                         // +0x0150
};
static_assert(offsetof(CGameSceneNode, m_pNextSiblingList) == 0x60, "CGameSceneNode::m_pNextSiblingList");
static_assert(sizeof(CGameSceneNode) == 0x160, "CGameSceneNode size");

void CGameSceneNode_EmitDtor() {
    CGameSceneNode node;
    (void)node;
}
