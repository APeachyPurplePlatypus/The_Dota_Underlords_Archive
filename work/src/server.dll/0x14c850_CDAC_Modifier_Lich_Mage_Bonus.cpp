// src: RTTI CDAC_Modifier

// Entity interface the modifier queries (callee at server.dll!0xbe0a50).
class CDACModifiableEntity
{
public:
    int GetSpecialValueInt(const char* pKeyName, int nDefaultValue);
};

// src: RTTI CDAC_Modifier
class CDAC_Modifier
{
public:
    virtual ~CDAC_Modifier();

    void* m_pOwner;               // +0x008
    void* m_pCaster;              // +0x010
    void* m_pAbility;             // +0x018
    int   m_nModifierID;          // +0x020
    int   m_nStacks;              // +0x024
    float m_flDieTime;            // +0x028
    float m_flCreateTime;         // +0x02C
    int   m_nFlags;               // +0x030
    int   m_nPriority;            // +0x034
    bool  m_bMarkedForDeletion;   // +0x038
    bool  m_bExpired;             // +0x039
    bool  m_bAura;                // +0x03A
    bool  m_bHidden;              // +0x03B
    float m_flAuraRadius;         // +0x03C
    int   m_nAuraFlags;           // +0x040
    int   m_nAuraRank;            // +0x044
    void* m_pAttributes;          // +0x048

    // Modifier special-value table (keyed values cached per modifier).
    float m_flSpecialValues[128];     // +0x050 .. +0x250
    int   m_nSpecialValueIDs[128];    // +0x250 .. +0x450
    float m_flBaseValues[128];        // +0x450 .. +0x650

    int   m_nStackHistory[64];        // +0x650 .. +0x750
    float m_flThinkTimes[32];         // +0x750 .. +0x7D0
    int   m_nAttachedHandles[16];     // +0x7D0 .. +0x810

    float m_flThinkInterval;      // +0x810
    float m_flLastThinkTime;      // +0x814
    int   m_nThinkCount;          // +0x818
    int   m_nRefCount;            // +0x81C
    void* m_pNextModifier;        // +0x820
    void* m_pPrevModifier;        // +0x828
    int   m_nParentModifierID;    // +0x830
    int   m_nSlotIndex;           // +0x834
    int   m_nCreatorPlayerID;     // +0x838
    int   m_nAttachFlags;         // +0x83C  (sizeof(CDAC_Modifier) == 0x840)
};

// src: RTTI CDAC_Modifier_Lich_Mage_Bonus
class CDAC_Modifier_Lich_Mage_Bonus : public CDAC_Modifier
{
public:
    int   m_nBonusValue;         // +0x840
    bool  m_bBonusValuePercent;  // +0x844
    int   m_nBonusValueMax;      // +0x848
    void* m_pBonusOwner;         // +0x850
    int   m_nBonusManaPercent;   // +0x858

    int GetBonusManaPercent(CDACModifiableEntity* pEntity);
};

int CDAC_Modifier_Lich_Mage_Bonus::GetBonusManaPercent(CDACModifiableEntity* pEntity)
{
    int nBonusManaPercent = pEntity->GetSpecialValueInt("bonus_mana_percent", 0);
    m_nBonusManaPercent = nBonusManaPercent; // +0x858
    m_nBonusValue = 20;                      // +0x840
    m_bBonusValuePercent = true;             // +0x844
    m_nBonusValueMax = 20;                   // +0x848
    return nBonusManaPercent;
}
