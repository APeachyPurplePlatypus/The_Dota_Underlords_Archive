// src: mac552 __PRETTY_FUNCTION__ "bool CEntityKeyValues::Unserialize(CUtlBuffer &)";
//      str "CEntityKeyValues::Unserialize", "C:\buildworker\dac_rel_win64\build\src\entity2\entitykeyvalues.cpp" (lines 0x1d5, 0x1e0)
// client.dll:0xa639d0 / server.dll:0xb392f0 (387 B). entity2 library code: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#include "source2/entity_common.h"
#include "source2/tier1/utlbuffer.h"

// guess: name. The logging channel of entitykeyvalues.cpp (client.dll:0x111b278).
extern int LOG_ENTITY_KEYVALUES;

#define ENTITY2_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\entity2\\"

// The format version read first (written by CEntityKeyValues::Serialize).
#define ENTITY_KEYVALUES_SERIALIZE_VERSION 1 // guess: name

bool CEntityKeyValues::Unserialize(CUtlBuffer& buf) {
    if (m_nLockCount > 0)
        return false;

    if (buf.IsText()) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY,
                              LeafCodeInfo_t(ENTITY2_PATH "entitykeyvalues.cpp", 0x1d5, __FUNCTION__),
                              "CEntityKeyValues::Unserialize: Unable to read from a text-based utlbuffer!\n");
        }
        return false;
    }

    RemoveAllKeys();
    m_MemoryPool.FreeAll();

    int nVersion = buf.GetInt();
    if (nVersion != ENTITY_KEYVALUES_SERIALIZE_VERSION) {
        if (LoggingSystem_IsChannelEnabled(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY)) {
            LoggingSystem_Log(LOG_ENTITY_KEYVALUES, LS_HIGHEST_SEVERITY,
                              LeafCodeInfo_t(ENTITY2_PATH "entitykeyvalues.cpp", 0x1e0, __FUNCTION__),
                              "CEntityKeyValues::Unserialize: Invalid version! Expected %d, encountered %d!\n",
                              ENTITY_KEYVALUES_SERIALIZE_VERSION, nVersion);
        }
        return false;
    }

    int nHashedKeys = buf.GetInt();
    int nNamedKeys = buf.GetInt();
    m_Keys.EnsureCapacity(m_Keys.Count() + nNamedKeys + nHashedKeys, true);
    m_Values.EnsureCapacity(m_Values.Count() + nNamedKeys + nHashedKeys, true);

    if (!UnserializeKeys(buf, nHashedKeys, false))
        return false;
    if (!UnserializeKeys(buf, nNamedKeys, true))
        return false;
    return true;
}
