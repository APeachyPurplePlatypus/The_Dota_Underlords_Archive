// src: FUN_7c0ba0 RTTI CBaseCombatCharacter; vtable slot unknown (hand-written)
class CBaseCombatCharacter { public: char unk0[0x83a]; bool m_b; void ConditionalCall_FUN_7c0be0_Then_FUN_3a6270(void* a); void G(void*, int); };
static_assert(__builtin_offsetof(CBaseCombatCharacter, m_b) == 0x83a, "layout");
void FUN_7c0be0(void* t, void* a, int z);
void FUN_3a6270(void* t, void* a);
void CBaseCombatCharacter::ConditionalCall_FUN_7c0be0_Then_FUN_3a6270(void* a) { if (m_b) FUN_7c0be0(this, a, 0); FUN_3a6270(this, a); }
