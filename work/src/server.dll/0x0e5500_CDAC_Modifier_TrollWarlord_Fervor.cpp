// src: RTTI CDAC_Modifier_TrollWarlord_Fervor

class CDAC_Ability;

// src: FUN_0xbe0a50 (unattributed callee: reads an int attribute by key)
int CDAC_Ability_GetIntValue(CDAC_Ability* pAbility, const char* pName, int nDefault);

class CDAC_Modifier
{
public:
    virtual ~CDAC_Modifier();

    int m_nValues[526]; // +0x008 modifier attribute table
};

class CDAC_Modifier_TrollWarlord_Fervor : public CDAC_Modifier
{
public:
    void RefreshValues(CDAC_Ability* pAbility);

    int m_nAttackSpeed; // +0x840 "attack_speed"
    int m_nMaxStacks;   // +0x844 "max_stacks"
};

void CDAC_Modifier_TrollWarlord_Fervor::RefreshValues(CDAC_Ability* pAbility)
{
    m_nAttackSpeed = CDAC_Ability_GetIntValue(pAbility, "attack_speed", 0);
    m_nMaxStacks   = CDAC_Ability_GetIntValue(pAbility, "max_stacks", 0);
}
