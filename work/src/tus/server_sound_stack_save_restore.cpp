// src: RTTI (.?AVCSoundStackSave@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json via work/include/source2/server_sound_stack_save.h);
//      str "sos_kv3Data", "kv3Data", "Error reading kv3 data: %s\n".
// Reconstructed Source 2 server CSoundStackSave::Restore (server.dll:0x959fb0, 571 B, 3 chunks).
// Compiled with /GL (one-member LTCG): ReadKV3FromBlock's local CUtlBuffer keeps its
// ~CUtlMemory::Purge() clearing stores on the success path when linked with /GL (see
// work/notes/link-keeps-stores-of-expanded-locals.md).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_sound_stack_save.h"

static bool ReadKV3FromBlock(IRestoreDataReader& restore, const char* pszBlockName, KeyValues3* pRoot) {
    char szBlockName[32];
    restore.StartBlock(szBlockName);
    if (strcmp(szBlockName, pszBlockName) == 0) {
        CUtlBuffer buf(0, 0, 0);
        CRestoreBlockHeader hdr;
        restore.ReadHeader(&hdr);
        buf.EnsureCapacity(hdr.m_nSize);
        buf.SeekPut(CUtlBuffer::SEEK_HEAD, hdr.m_nSize);
        restore.ReadByteNamed("kv3Data", buf.Base(), hdr.m_nSize, 0);
        restore.EndBlock();
        CUtlString strError;
        if (LoadKV3(pRoot, &strError, &buf, g_KV3Format_Generic, "")) {
            return true;
        }
        if (LoggingSystem_IsChannelEnabled(LOG_SERVER, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SERVER, LS_ASSERT, "Error reading kv3 data: %s\n", strError.Get());
        }
    }
    return false;
}

// server.dll:0x959fb0 (571 B, 3 chunks)
int CSoundStackSave::Restore(IRestoreDataReader& restore) {
    int result = CBaseEntity::Restore(reinterpret_cast<IRestore&>(restore));
    CKeyValues3Context kv3Context;
    if (ReadKV3FromBlock(restore, "sos_kv3Data", kv3Context.Root())) {
        uint32_t nHash = g_pSoundOpSystem->HashSoundEventName(m_iszStackName.String());
        g_pSoundOpSystem->RestoreSoundStack(nHash, kv3Context.Root());
    }
    return result;
}
