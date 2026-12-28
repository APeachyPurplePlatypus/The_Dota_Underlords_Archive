// src: RTTI CInterpolatedVarProceduralUsingOwnerLerp<CClothSnapshotState, CModelState>;
//      str "cloth_iv_dump", "%d nodes", " %s{%.2f,%.2f,%.2f}" in client.dll
// CClothSnapshotState::GetDebugString
// client.dll:0x766b00 (468 B, 3-chunk CHAININFO)
// recipe: tier1/game (/Ob3 /fp:fast /Iwork/include)

#include "source2/client_interpolated_var_ops.h"
#include "source2/tier1/convar.h"

extern ConVar cloth_iv_dump; // src: client.dll:0x1162d80 (str "cloth_iv_dump" @ 0x03ddbe)

CUtlString CClothSnapshotState::GetDebugString() const {
    CUtlString out;
    out.Format("%d nodes", m_vecNodes.Count());
    for (int i = 0; i < m_vecNodes.Count() && i < cloth_iv_dump.GetInt(); ++i) {
        CUtlString sNode;
        const VectorAligned& v = m_vecNodes[i];
        sNode.Format(" %s{%.2f,%.2f,%.2f}", m_pSnapshot->GetNodeName(i), v.GetX(), v.GetY(), v.GetZ());
        out += sNode;
    }
    int nNode = m_vecNodes.Count();
    while (nNode > m_vecNodes.Count() - cloth_iv_dump.GetInt()) {
        --nNode;
        CUtlString sNode;
        const VectorAligned& v = m_vecNodes[nNode];
        sNode.Format(" %s{%.2f,%.2f,%.2f}", m_pSnapshot->GetNodeName(nNode), v.GetX(), v.GetY(), v.GetZ());
        out += sNode;
    }
    return out;
}
