// src: disasm server.dll:0x7a9de0 / client.dll:0x79bcb0 (116 B x2, str "MeshGroupMasp : %llx").
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/interp_mesh_group_g14.h"

CInterpUtlString FormatMeshGroupMaskInterpVar(CMeshGroupMaskInterpVar* pVar) {
    return pVar->FormatLatestValue();
}
