// src: FUN_b1ed00 RTTI CGameEntitySystem (logging, fmt text unknown)
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int ch, int sev);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int ch, int sev, const char* fmt, void* a, int b);
extern "C" __declspec(dllimport) int LOG_GENERAL;
struct CEnt { char unk0[0x50]; short m_n; char unk52[2]; bool m_b; };
static_assert(__builtin_offsetof(CEnt, m_n) == 0x50, "layout");
static_assert(__builtin_offsetof(CEnt, m_b) == 0x54, "layout");
class CGameEntitySystem { public: void F(CEnt* e); };
void CGameEntitySystem::F(CEnt* e) { e->m_n++; if (e->m_b && LoggingSystem_IsChannelEnabled(LOG_GENERAL, 1)) LoggingSystem_Log(LOG_GENERAL, 1, "%p %d", e, e->m_n); }
