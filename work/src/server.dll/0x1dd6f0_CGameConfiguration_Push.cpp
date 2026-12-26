// src: FUN_1dd6f0 RTTI CGameConfiguration
void FUN_b5a560(void* a, void* b);
void FUN_bff040(void** a, int n);
class CGameConfiguration { public: char unk0[0x28]; int m_nDepth; void F(void* a, void* b); };
static_assert(__builtin_offsetof(CGameConfiguration, m_nDepth) == 0x28, "layout");
void CGameConfiguration::F(void* a, void* b) { FUN_b5a560(a, b); FUN_bff040(&a, 1); m_nDepth++; }
