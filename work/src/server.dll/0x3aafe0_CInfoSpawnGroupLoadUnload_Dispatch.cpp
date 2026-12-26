// src: FUN_3aafe0 RTTI CInfoSpawnGroupLoadUnload
void FUN_96b170(void* a, void* b);
class CInfoSpawnGroupLoadUnload { public: char unk0[0x209]; bool m_b; bool F(void* a); };
static_assert(__builtin_offsetof(CInfoSpawnGroupLoadUnload, m_b) == 0x209, "layout");
bool CInfoSpawnGroupLoadUnload::F(void* a) { if (m_b) { FUN_96b170(a, this); return true; } return false; }
