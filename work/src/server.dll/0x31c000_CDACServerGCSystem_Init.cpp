// src: RTTI CDACServerGCSystem (vtable server.dll:0xde7308 slot 0); the convar names are the ones registered at
//      server.dll:0x03c730 and 0x03c830
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"
#include "../../include/source2/gcsdk_rr2_helpers_p22.h" // CRTimeClockOps

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // vstdlib.dll

extern ConVar sv_timeout_nogcconnection; // server.dll:0x1275d00, in minutes
extern ConVar sv_timeout_random_range;   // server.dll:0x1275f40, in seconds
extern uint32_t g_rtDACServerTime;       // server.dll:0x1253e7c

// guess: names; loads "scripts/chat_wheel_lines.json"
class CDACChatWheel {
public:
    void LoadLines(); // server.dll:0x18f270
};
CDACChatWheel* DACChatWheel(); // server.dll:0x18f110

enum {
    k_nSecondsPerMinute = 60,
    k_nSecondsPerDay = 24 * 60 * 60,
};

// Also expanded at server.dll:0x31df1c, with 5 seconds, no random part and another reason
inline void CDACServerGCSystem::ScheduleQuit(int nSeconds, int nRandomRange, const char* pszReason) {
    int nRandomSeconds = RandomInt(0, nRandomRange);
    uint32_t rtQuit = g_rtDACServerTime;
    rtQuit += nRandomSeconds;
    rtQuit += nSeconds;
    m_rtQuit = rtQuit;
    m_strQuitReason = pszReason;
}

// server.dll:0x31c000 (231 B)
bool CDACServerGCSystem::Init() {
    RegisterMobileEventListener(this);
    m_nItemSchemaListener = ListenForGameEvent("item_schema_initialized");
    DACChatWheel()->LoadLines();
    GCSDK::CRTimeClockOps::UpdateRealTime();

    int nTimeout = sv_timeout_nogcconnection.GetInt() * k_nSecondsPerMinute;
    if (Server_IsGCOfflineMode()) {
        if (nTimeout < 0) {
            m_rtQuit = 0;
        } else {
            int nRandomRange = sv_timeout_random_range.GetInt();
            ScheduleQuit(nTimeout, nRandomRange < 0 ? 0 : nRandomRange,
                         "Unable to establish a connection to the GC to enter matchmaking");
        }
    }
    m_rtRestart = RandomInt(2 * k_nSecondsPerDay, 3 * k_nSecondsPerDay) + g_rtDACServerTime;
    return true;
}
