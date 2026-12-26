// src: FUN_9d8730 RTTI CEntityHealthBarModifier
__declspec(dllimport) const char* V_stristr_fast(const char* a, const char* b);
class CEntityHealthBarModifier { public: void* unk0; const char* m_pName; bool F(const char* s); };
static_assert(__builtin_offsetof(CEntityHealthBarModifier, m_pName) == 0x8, "layout");
bool CEntityHealthBarModifier::F(const char* s) { return V_stristr_fast(s, m_pName ? m_pName : "") != 0; }
