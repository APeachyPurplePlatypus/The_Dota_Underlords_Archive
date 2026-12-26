// src: RTTI (.?AVCFakeSpawnGroup@@ in client.dll:0x2c7900, 0x2c7a50, 0x2c7b20)
// Reconstructed Source 2 CFakeSpawnGroup methods (CopySpawnGroupDesc, GetDescription, ~CFakeSpawnGroup).

#include "../../include/source2/client_fake_spawn_group.h"

// client.dll:0x2c7900 (316 B)
void CFakeSpawnGroup::CopySpawnGroupDesc(CSpawnGroupDesc* pOut) const {
    *pOut = m_Desc;
}

// client.dll:0x2c7a50 (206 B)
CSpawnGroupString CFakeSpawnGroup::GetDescription() const {
    const char* pszLump = GetLumpName();
    const char* pszMap = GetMapName();
    if (!pszLump || !pszLump[0]) {
        pszLump = "main lump";
    }
    if (!pszMap || !pszMap[0]) {
        pszMap = "<none>";
    }

    CSpawnGroupString strOut;
    const char* pszWorld = GetWorldName();
    if (pszWorld && pszWorld[0]) {
        strOut.Format("%s:  [%d:%s/%s/%s]", "CL", m_nHandle, pszWorld, pszLump, pszMap);
    } else {
        strOut.Format("%s:  [%d:%s]", "CL", m_nHandle, pszMap);
    }
    return strOut;
}

// client.dll:0x2c7b20 (147 B)
CFakeSpawnGroup::~CFakeSpawnGroup() {
    if (m_pResource) {
        m_pResource->Release();
        m_pResource = nullptr;
    }
}
