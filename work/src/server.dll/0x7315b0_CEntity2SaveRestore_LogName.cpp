// src: FUN_7315b0 RTTI CEntity2SaveRestore (logging, fmt text unknown)
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int ch, int sev);
extern "C" __declspec(dllimport) void LoggingSystem_Log(int ch, int sev, const char* fmt, const char* a);
extern int g_ch;
int g_ch;
struct CStr { const char* p; void Purge(); };
class CEntity2SaveRestore { public: char unk0[0x60]; const char* m_p; const char* F(); };
static_assert(__builtin_offsetof(CEntity2SaveRestore, m_p) == 0x60, "layout");
const char* CEntity2SaveRestore::F() { if (LoggingSystem_IsChannelEnabled(g_ch, 1)) LoggingSystem_Log(g_ch, 1, "%s", m_p ? m_p : ""); return m_p ? m_p : ""; }
