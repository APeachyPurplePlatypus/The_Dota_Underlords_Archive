// src: mac552 __PRETTY_FUNCTION__ "bool CEntityKeyValues::Serialize(CUtlBuffer &) const";
//      str "CEntityKeyValues::Serialize", "C:\buildworker\dac_rel_win64\build\src\entity2\entitykeyvalues.cpp" (line 0x1a7)
// client.dll:0xa62be0 (294 B, 3 chunks). entity2 library code: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#include "source2/entity_common.h"
#include "source2/tier1/utlbuffer.h"

// guess: name. The logging channel of entitykeyvalues.cpp (client.dll:0x111b278).
extern int LOG_ENTITY_KEYVALUES;

#define ENTITY2_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\"

// The format version written first (the reader checks it: "CEntityKeyValues::Unserialize: Invalid version! Expected %d").
#define ENTITY_KEYVALUES_SERIALIZE_VERSION 1 // guess: name

bool CEntityKeyValues::Serialize(CUtlBuffer& buf) const {
    if (buf.IsText()) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY,
                              LeafCodeInfo_t(ENTITY2_PATH "entitykeyvalues.cpp", 0x1a7, __FUNCTION__),
                              "CEntityKeyValues::Serialize: Unable to write into a text-based utlbuffer!\n");
        }
        return false;
    }

    int nNamedKeys = 0;
    int nHashedKeys = 0;
    for (int i = 0; i < m_Keys.Count(); ++i) {
        if (m_Values[i].m_pszKeyName != nullptr)
            ++nNamedKeys;
        else
            ++nHashedKeys;
    }

    buf.PutInt(ENTITY_KEYVALUES_SERIALIZE_VERSION);
    buf.PutInt(nHashedKeys);
    buf.PutInt(nNamedKeys);

    if (!SerializeKeys(buf, false))
        return false;
    return SerializeKeys(buf, true);
}
