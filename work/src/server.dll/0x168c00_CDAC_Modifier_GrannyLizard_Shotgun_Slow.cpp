// src: RTTI CDAC_Modifier_GrannyLizard_Shotgun_Slow
// server.dll RVA 0x168c00 (75 bytes)

class CDAC_ModifierManager
{
public:
    int GetSpecialValue(const char* pszKey, bool bBaseValue);
};

class CDAC_Modifier_GrannyLizard_Shotgun_Slow
{
public:
    void OnCreated(CDAC_ModifierManager* pManager);

    void* m_pVTable;                // +0x000 CDAC_Modifier polymorphic header
    int   m_anSpecialValues[527];   // +0x008 modifier special-value table
    int   m_nBlastBonusAttackSpeed; // +0x844
    int   m_nBlastArmorLoss;        // +0x848
};

void CDAC_Modifier_GrannyLizard_Shotgun_Slow::OnCreated(CDAC_ModifierManager* pManager)
{
    m_nBlastBonusAttackSpeed = pManager->GetSpecialValue("blast_bonus_attack_speed", false);
    m_nBlastArmorLoss        = pManager->GetSpecialValue("blast_armor_loss", false);
}
