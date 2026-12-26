// src: FUN_741a10 RTTI CGameEntitySystem
extern bool g_bFlag;
void FUN_b20cb0(void* t);
class CGameEntitySystem { public: void F(); };
void CGameEntitySystem::F() { bool old = g_bFlag; g_bFlag = true; FUN_b20cb0(this); g_bFlag = old; }
