// src: FUN_b20c80 RTTI CEntitySystem
class CHandler { public: virtual void v0(); virtual void v1(); virtual void v2(); };
class CEntitySystem { public: void* unk0; CHandler* m_pCur; void F(void* a, void* b, CHandler* c); };
static_assert(__builtin_offsetof(CEntitySystem, m_pCur) == 0x8, "layout");
void CEntitySystem::F(void* a, void* b, CHandler* c) { CHandler* old = m_pCur; m_pCur = c; c->v2(); m_pCur = old; }
