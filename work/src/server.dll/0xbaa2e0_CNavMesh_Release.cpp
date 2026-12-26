// src: FUN_baa2e0 RTTI CNavMesh
class CI { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Do(void* p); };
class CJ { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void Do(); };
class CNavMesh { public: char unk0[0x30]; CJ* m_a; char p2[8]; CI* m_b; void F(); };
static_assert(__builtin_offsetof(CNavMesh, m_a) == 0x30, "layout");
static_assert(__builtin_offsetof(CNavMesh, p2) == 0x38, "layout");
static_assert(__builtin_offsetof(CNavMesh, m_b) == 0x40, "layout");
void CNavMesh::F() { if (m_b) m_b->Do(this); if (m_a) m_a->Do(); }
