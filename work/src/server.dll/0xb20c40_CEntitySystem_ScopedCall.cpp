// src: FUN_b20c40 RTTI CEntitySystem
struct Ctx;
class CEntitySystem { public: void* unk0; Ctx* m_pCur; void F(void (*fn)(Ctx*, void*), void* a, void* b, Ctx* c); };
static_assert(__builtin_offsetof(CEntitySystem, m_pCur) == 0x8, "layout");
static_assert(__builtin_offsetof(CEntitySystem, fn) == 0x10, "layout");
void CEntitySystem::F(void (*fn)(Ctx*, void*), void* a, void* b, Ctx* c) { Ctx* old = m_pCur; m_pCur = c; fn(c, a); m_pCur = old; }
