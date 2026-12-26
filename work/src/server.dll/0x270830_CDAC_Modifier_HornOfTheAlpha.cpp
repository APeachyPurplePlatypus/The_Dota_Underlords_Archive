// src: RTTI CDAC_Modifier_HornOfTheAlpha
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};


class CDAC_Modifier {
public:
    char unk0[0x840];
};

class CDAC_Modifier_HornOfTheAlpha : public CDAC_Modifier {
public:
    char unk840[0x10];
    int m_850; // +0x850, str "bonus_attack_count"
    int m_854; // +0x854, str "bonus_max_hp"

    void OnCreated(KeyValues* pKV);
};
static_assert(__builtin_offsetof(CDAC_Modifier_HornOfTheAlpha, m_850) == 0x850, "layout");
static_assert(__builtin_offsetof(CDAC_Modifier_HornOfTheAlpha, m_854) == 0x854, "layout");

void CDAC_Modifier_HornOfTheAlpha::OnCreated(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_850 = pKV->GetInt("bonus_attack_count", 0);
    m_854 = pKV->GetInt("bonus_max_hp", 0);
}
