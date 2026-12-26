// src: FUN_731620 RTTI CEntity2SaveRestore (logging, fmt text unknown)
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int ch, int sev);
__declspec(dllimport) void LoggingSystem_Log(int ch, int sev, const char* fmt, const char* a);
extern int g_ch;
int g_ch;
struct CStr { const char* p; void Purge(); };
class CEntity2SaveRestore { public: char pad[0x60]; CStr m_s; void F(); };
void CEntity2SaveRestore::F() { if (LoggingSystem_IsChannelEnabled(g_ch, 1)) LoggingSystem_Log(g_ch, 1, "%s", m_s.p ? m_s.p : ""); m_s.Purge(); }
