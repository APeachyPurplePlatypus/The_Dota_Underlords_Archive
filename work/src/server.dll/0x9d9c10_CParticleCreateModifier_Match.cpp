// src: FUN_9d9c10 RTTI CParticleCreateModifier
__declspec(dllimport) const char* V_stristr_fast(const char* a, const char* b);
class CParticleCreateModifier { public: void* unk0; const char* m_pName; bool F(const char* s); };
static_assert(__builtin_offsetof(CParticleCreateModifier, m_pName) == 0x8, "layout");
bool CParticleCreateModifier::F(const char* s) {
    const char* n = m_pName ? m_pName : "";
    if (!s || !*s || !n || !*n) return true;
    return V_stristr_fast(s, m_pName ? m_pName : "") != 0;
}
