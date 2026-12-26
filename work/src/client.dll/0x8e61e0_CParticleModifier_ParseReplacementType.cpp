// src: str "replacement_type" (client.dll 0x8e61e0): reads the particle replacement type from the
// modifier's key values and maps its PARTICLE_REPLACE_* name to an index (0 when absent/unknown).
#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* a, const char* b);
}

// src: client.dll:0xbfdb60
const char* KV_GetString(void* pKV, const char* pszKey, const char* pszDefault, int nA, void* pOut);

class CParticleReplacementModifier {
public:
    void ParseReplacementType();

    void* unk00; void* unk08; void* unk10; void* unk18;
    void* m_pKeyValues;
    void* unk28;
    int m_nReplacementType;
};
static_assert(offsetof(CParticleReplacementModifier, m_pKeyValues) == 0x20, "m_pKeyValues");
static_assert(offsetof(CParticleReplacementModifier, m_nReplacementType) == 0x30, "m_nReplacementType");

static const char* const s_ReplacementTypeNames[4] = {
    "PARTICLE_REPLACE_AUTODET",
    "PARTICLE_REPLACE_AMBIENT",
    "PARTICLE_REPLACE_SPELL_E",
    "PARTICLE_REPLACE_NONE",
};

void CParticleReplacementModifier::ParseReplacementType() {
    m_nReplacementType = 0;
    const char* pszType = KV_GetString(m_pKeyValues, "replacement_type", "", 0, nullptr);
    if (pszType && *pszType) {
        for (unsigned int i = 0; i < 4; i++) {
            if (V_stricmp_fast(s_ReplacementTypeNames[i], pszType) == 0) {
                m_nReplacementType = i;
                break;
            }
        }
    }
}
