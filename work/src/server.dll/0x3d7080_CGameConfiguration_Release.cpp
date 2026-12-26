// src: FUN_3d7080 RTTI CGameConfiguration
void FUN_bdfac0(void*); void FUN_bdfb80(void*);
class CGameConfiguration { public: char unk0[0x38]; void* m_p; void F(); };
static_assert(__builtin_offsetof(CGameConfiguration, m_p) == 0x38, "layout");
void CGameConfiguration::F() { void* p = m_p; if (p) { FUN_bdfac0(p); FUN_bdfb80(p); } m_p = 0; }
