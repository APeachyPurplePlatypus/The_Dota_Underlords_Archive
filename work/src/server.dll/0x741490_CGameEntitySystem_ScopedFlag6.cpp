// src: FUN_741490 RTTI CGameEntitySystem
extern bool g_bFlag;
void FUN_b206c0(void* t, void* a, void* b, void* c, void* d, void* e);
// server.dll 0x741a40 (twin client.dll 0x700c10): the same wrapper around another callee (server.dll 0xb29610, client.dll
// 0xa57240). rf1 2026-11-29: it was recorded as a twin of F, which calls 0xb206c0 (ra1 reference-target audit).
// guess: member name G (F and G are placeholders, as in the original draft).
void FUN_b29610(void* t, void* a, void* b, void* c, void* d, void* e);
class CGameEntitySystem { public: void F(void* a, void* b, void* c, void* d, void* e); void G(void* a, void* b, void* c, void* d, void* e); };
void CGameEntitySystem::F(void* a, void* b, void* c, void* d, void* e) { bool old = g_bFlag; g_bFlag = true; FUN_b206c0(this, a, b, c, d, e); g_bFlag = old; }
void CGameEntitySystem::G(void* a, void* b, void* c, void* d, void* e) { bool old = g_bFlag; g_bFlag = true; FUN_b29610(this, a, b, c, d, e); g_bFlag = old; }
