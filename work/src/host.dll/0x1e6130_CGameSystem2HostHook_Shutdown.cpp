// src: RTTI CGameSystem2HostHook (host.dll:0x1e6130, unregister every queued game system and drop the host hook)
struct IGameSystemHost { virtual void f0(); virtual void RemoveGameSystem(void* pSystem); };
struct SystemEntry_t { void* m_pSystem; void* m_pUser; };
struct CSystemVec { int m_Size; SystemEntry_t* m_pMemory; };
extern IGameSystemHost* g_pHostHook;
extern int g_nSystems;
extern SystemEntry_t* g_pSystems;
void ShutdownGameSystemHook();
void ShutdownGameSystemHook() {
    if (g_pHostHook) {
        for (int i = g_nSystems - 1; i >= 0; i--)
            g_pHostHook->RemoveGameSystem(g_pSystems[i].m_pSystem);
        g_pHostHook = 0;
    }
}
