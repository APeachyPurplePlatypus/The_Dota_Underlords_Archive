// src: FUN_9d82d0 RTTI CParticleControlPointModifier
__declspec(dllimport) const char* V_stristr_fast(const char* a, const char* b);
class CParticleControlPointModifier { public: void* unk0; const char* m_pName; bool F(const char* s); };
static_assert(__builtin_offsetof(CParticleControlPointModifier, m_pName) == 0x8, "layout");
bool CParticleControlPointModifier::F(const char* s) { return V_stristr_fast(m_pName ? m_pName : "", s) != 0; }
