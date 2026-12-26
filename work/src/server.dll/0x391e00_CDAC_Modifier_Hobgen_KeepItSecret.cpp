// src: RTTI CDAC_Modifier_Hobgen_KeepItSecret
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
    unsigned long long GetUint64(const char* pFieldName, unsigned long long nDefault);   // -> FUN_be0bd0
};

class CDAC_Modifier {
public:
    char unk0[0x90 - 0];
    float m_flThinkInterval;          // +0x90
    float m_flThinkTimeAccumulator;   // +0x94
    char unk98[0x840 - 0x98];
};
static_assert(__builtin_offsetof(CDAC_Modifier, m_flThinkInterval) == 0x90, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier, m_flThinkTimeAccumulator) == 0x94, "layout");


class CDAC_Modifier_Hobgen_KeepItSecret : public CDAC_Modifier {
public:
    char m_840; // +0x840, str "const"
    char unk841[0x3];
    float m_844; // +0x844, str "silence_duration"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_Hobgen_KeepItSecret, m_844) == 0x844, "layout");

void CDAC_Modifier_Hobgen_KeepItSecret::OnCreated(KeyValues* pKV)
{
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    m_840 = 0x0;
    m_844 = pKV->GetFloat("silence_duration", 0.0f);
}
