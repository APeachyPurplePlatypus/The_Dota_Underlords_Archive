// src: RTTI (.?AVCSoundStackSave@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_stack_save.h);
//      str "sos_kv3Data", "kv3Data", "Error writing kv3 data: %s\n".
// Reconstructed Source 2 server CSoundStackSave::Save (server.dll:0x959d70, 564 B, 3 chunks).
// Compiler: MSVC 14.29.30148 (`--profile valve --toolset 14.29.30148`, canonical flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_sound_stack_save.h"

// server.dll:0x959d70 (564 B, 3 chunks)
int CSoundStackSave::Save(ISaveFull& save) {
    datamap_t* map = GetDataDescMap();
    bool networked;
    if (m_pEntity->m_flags & 0x800u) {
        networked = (m_pEntity->m_flags & 0x40u) != 0;
    } else {
        uint32_t index = CBaseHandle::ENT_ENTRY_MASK;
        if (m_pEntity) {
            CBaseHandle handle(m_pEntity->m_EHandle);
            index = !handle.IsValid() ? CBaseHandle::ENT_ENTRY_MASK : handle.GetEntryIndex();
        }
        networked = index < 0x4000u;
    }
    save.SetNetworkedEntity(networked);
    int result = m_pEntity->Save(save);
    if (result)
        result = save.WriteAll(this, map);
    save.SetNetworkedEntity(false);

    if (m_iszStackName.m_pString == nullptr)
        return result;

    CKeyValues3Context kv3Context;
    uint32_t nHash = g_pSoundOpSystem->HashSoundEventName(m_iszStackName.String());
    g_pSoundOpSystem->SaveSoundStack(nHash, kv3Context.Root());

    {
        KeyValues3* pRoot = kv3Context.Root();
        CUtlBuffer buf(0, 0, 0);
        CUtlString strError;
        if (SaveKV3(g_KV3Encoding_Binary, g_KV3Format_Generic, pRoot, &strError, &buf)) {
            save.StartBlock("sos_kv3Data");
            save.WriteRawData("kv3Data", buf.TellMaxPut(), buf.Base());
            save.EndBlock();
        } else {
            if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_ASSERT)) {
                LoggingSystem_Log(LOG_SERVER, LS_ASSERT, "Error writing kv3 data: %s\n", strError.Get());
            }
        }
    }

    return result;
}
