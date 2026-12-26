// src: str "saves/dac_reward_item_def_levels.kv3". guess: every name.
#include "source2/tier0_memalloc.h"
#include "source2/tier1/kv3.h"
#include "source2/client_event_data_core.h"
#include "source2/dac_item_event_definition.h"
#include "source2/filesystem.h"
#include "source2/tier1/fmtstr.h"

inline CEventDataCore::CEventDataCore() {
    m_pSavedLevels = new KeyValues3(1);
}

// client.dll:0x64c1c0
CEventDataCore* GetEventDataCore() {
    static CEventDataCore s_Core;
    return &s_Core;
}

extern const CKV3FormatInfo g_KV3Encoding_Text;  // src: client.dll:0x10a88e8
extern const CKV3FormatInfo g_KV3Format_Generic; // src: client.dll:0x10a88d0
bool SaveKV3ToFile(const CKV3FormatInfo& encoding, const CKV3FormatInfo& format, const KeyValues3* pKV, CUtlString* pError,
                   const char* pszFilename, const char* pszPath); // src: client.dll:0xaaec30

extern int32_t g_nDACClientLogChannel; // src: client.dll:0x115ac8c
extern "C" __declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int nChannel, LoggingSeverity_t eSeverity, const char* pszFormat, ...);

// client.dll:0x64d260
void CEventDataCore::OnCacheInvalidated() {
    filesystem->CreateDirHierarchy("saves", "DEFAULT_WRITE_PATH");

    // both name types have the same layout; the checked one tests the text for null and empty first
    CKV3MemberNameChecked name(CFmtStr("currentlevel_event_%u", EventDefinitions().GetCurrentEventID().m_nValue));
    m_pSavedLevels->SetMemberInt(reinterpret_cast<const CKV3MemberName&>(name), m_nCurrentLevel);

    CUtlString sError;
    if (!SaveKV3ToFile(g_KV3Encoding_Text, g_KV3Format_Generic, m_pSavedLevels, &sError, "saves/dac_reward_item_def_levels.kv3",
                       "DEFAULT_WRITE_PATH")) {
        if (LoggingSystem_IsChannelEnabled(g_nDACClientLogChannel, static_cast<LoggingSeverity_t>(2)))
            LoggingSystem_Log(g_nDACClientLogChannel, static_cast<LoggingSeverity_t>(2), "Failed to save item level unlock data: %s",
                              sError.Get());
    }
}
