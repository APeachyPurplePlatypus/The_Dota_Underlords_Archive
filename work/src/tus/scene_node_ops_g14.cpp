// src: disasm server.dll:0x757d00 / client.dll:0x715430 (71 B x2),
//             server.dll:0x75b2c0 / client.dll:0x71b3d0 (79 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/scene_node_ops_g14.h"

void CGameSceneNodeOps::RefreshParentLink() { // src: server.dll:0x757d00, client.dll:0x715430 (71 B x2)
    void* pResolved = ResolveSceneNodeParentHandle(&m_hParent);
    if (pResolved != m_pParent) {
        if (m_pParent) {
            DetachFromCurrentParent();
        }
        if (pResolved) {
            AttachToResolvedParent();
        }
    }
}

CSceneNodeUtlString CGameSceneNodeOps::GetAttachmentName(CSceneNodeStringToken tok) { // src: server.dll:0x75b2c0, client.dll:0x71b3d0 (79 B x2)
    CSceneNodeUtlString out("none");
    if (tok.m_nHashCode == 0u || tok.m_nHashCode == 0xe4e97b22u) {
        out.Set("absorigin");
    }
    return out;
}
