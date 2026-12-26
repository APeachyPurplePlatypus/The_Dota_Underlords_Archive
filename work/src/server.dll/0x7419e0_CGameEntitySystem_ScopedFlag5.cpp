// src: FUN_7419e0 RTTI CGameEntitySystem
extern bool g_bFlag;
void FUN_b20c40(void* t, void* a, void* b, void* c, void* d);
class CGameEntitySystem { public: void F(void* a, void* b, void* c, void* d); };
void CGameEntitySystem::F(void* a, void* b, void* c, void* d) { bool old = g_bFlag; g_bFlag = true; FUN_b20c40(this, a, b, c, d); g_bFlag = old; }
