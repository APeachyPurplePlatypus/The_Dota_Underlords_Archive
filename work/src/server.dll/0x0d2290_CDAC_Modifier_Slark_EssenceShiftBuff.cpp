// src: RTTI CDAC_Modifier_Slark_EssenceShiftBuff
class KeyValues {
public:
    int   GetInt(const char* pFieldName, int nDefault);        // -> FUN_be0a50
    float GetFloat(const char* pFieldName, float flDefault);   // -> FUN_be0910
};

class CDAC_Modifier {
public:
    virtual ~CDAC_Modifier();
    virtual void Virt_8();
    virtual void Virt_10();
    virtual void Virt_18();
    virtual void Virt_20();
    virtual void Virt_28();
    virtual void Virt_30();
    virtual void Virt_38();
    virtual void Virt_40();
    virtual void Virt_48();
    virtual void Virt_50();
    virtual void Virt_58();
    virtual void Virt_60();
    virtual void Virt_68();
    virtual void Virt_70();
    virtual void Virt_78();
    virtual void Virt_80();
    virtual void Virt_88();
    virtual void Virt_90();
    virtual void Virt_98();
    virtual void Virt_a0();
    virtual void Virt_a8();
    virtual void Virt_b0();
    virtual void Virt_b8();
    virtual void Virt_c0();
    virtual void Virt_c8();
    virtual void Virt_d0();
    virtual void Virt_d8();
    char m_pBaseState[0x840 - 8];
};


class CDAC_Modifier_Slark_EssenceShiftBuff : public CDAC_Modifier {
public:
    float m_840; // +0x840, str "stolen_aspd"
    int m_844; // +0x844, str "stolen_dmg"

    void OnRefresh(KeyValues* pKV);
};

void CDAC_Modifier_Slark_EssenceShiftBuff::OnRefresh(KeyValues* pKV)
{
    if (pKV == nullptr)
        return;

    m_840 = pKV->GetFloat("stolen_aspd", 0.0f);
    m_844 = pKV->GetInt("stolen_dmg", 0);
    Virt_d8();
}
