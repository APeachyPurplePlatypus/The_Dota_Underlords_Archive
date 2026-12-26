// src: str "saves/autosave.kv3" (0xd2cc0 passes it), "roundnumber", "egamemode"
// guess: the names of the function and of the struct.
#define SOURCE2_NO_GLOBAL_NEW
#include "dac_gcmessages_common.pb.h"
#include "source2/tier1/kv3.h"
#include "source2/client_cdac_gamerules.h"

extern const CKV3FormatInfo g_KV3Format_Generic; // src: client.dll:0x10a88d0
bool LoadKV3FromFile(KeyValues3* pKV, CUtlString* pError, const char* pszFilename, const char* pszPath,
                     const CKV3FormatInfo& format); // src: client.dll:0xaadae0 (public SDK name)

// client.dll:0x69b680
SaveGameInfo_t C_CDACGameRules::ReadSaveGameInfo(const char* pszFilename) {
    static constexpr SaveGameInfo_t s_InvalidInfo;
    const int k_nSaveVersion = 10; // guess: name

    SaveGameInfo_t info;
    info.m_bInvalid = false;
    KeyValues3 kv(1);
    if (!LoadKV3FromFile(&kv, nullptr, pszFilename, "DEFAULT_WRITE_PATH", g_KV3Format_Generic))
        return s_InvalidInfo;
    if (kv.GetMemberInt(CKV3MemberName(0xca0850d5, "version"), 0) != k_nSaveVersion)
        return s_InvalidInfo;
    info.m_nTimestamp = kv.GetMemberInt(CKV3MemberName(0x1cd2aac2, "timestamp"), 0);
    if (!info.m_nTimestamp)
        return s_InvalidInfo;
    info.m_nRoundNumber = kv.GetMemberInt(CKV3MemberName(0x5e70d9cf, "roundnumber"), 0);
    if (info.m_nRoundNumber <= 0)
        return s_InvalidInfo;
    const char* pszGameMode = kv.GetMemberStringRaw(CKV3MemberName(0x0c7c6896, "egamemode"), nullptr);
    if (!pszGameMode)
        return s_InvalidInfo;
    if (EDACGameMode_Parse(pszGameMode, &info.m_eGameMode))
        return info;
    return s_InvalidInfo;
}
