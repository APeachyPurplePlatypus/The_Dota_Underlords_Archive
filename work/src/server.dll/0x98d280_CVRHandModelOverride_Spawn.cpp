// src: RTTI (.?AVCVRHandModelOverride@@ in server.dll, base CEconEntity),
//      disasm server.dll:0x98d280..0x98d327 (167 B), calls CEconEntity::Spawn (0x6f2410) and SetModel (0x7043b0).

#include <stdint.h>

#include "source2/entity_common.h"

extern CEntityKeyValues::KeyValueInfo_t g_EmptyEntityKeyValue; // src: server.dll:0x12be988

inline const CEntityKeyValues::KeyValueInfo_t* EntityKV_FindValue(CEntityKeyValues* pKV, uint32_t nKeyHash) {
    int nFound = -1;
    for (int i = 0; i < pKV->m_Keys.Count(); ++i) {
        if (pKV->m_Keys[i] == nKeyHash) {
            nFound = i;
            break;
        }
    }
    if (nFound >= 0) {
        return &pKV->m_Values[nFound];
    }
    return &g_EmptyEntityKeyValue;
}

class CEconEntitySpawnBase {
public:
    void Spawn(CEntityKeyValues* pKV);     // src: server.dll:0x6f2410
    void SetModel(const char* pszModel);   // src: server.dll:0x7043b0
};

class CVRHandModelOverride : public CEconEntitySpawnBase {
public:
    // src: RTTI CVRHandModelOverride; spawns base econ entity and applies optional "model" keyvalue (server.dll:0x98d280, 167 B)
    void Spawn(CEntityKeyValues* pKV);
};

void CVRHandModelOverride::Spawn(CEntityKeyValues* pKV) {
    CEconEntitySpawnBase::Spawn(pKV);
    const CEntityKeyValues::KeyValueInfo_t* pVal = EntityKV_FindValue(pKV, 0xc8bfbc06u);
    const char* pszModel = (pVal->m_nType == 0x1e) ? static_cast<const char*>(pVal->m_pValue) : nullptr;
    if (pszModel && pszModel[0] != '\0') {
        SetModel(pszModel);
    }
}
