// src: RTTI CDAC_Modifier_Drow_Trueshot_Aura

// src: FUN_be0a50 (property getter on the modifier-creation context; called with (this, name, default))
class CDAC_ModifierCreatedContext {
public:
    int GetPropertyInt(const char* pPropertyName, int nDefaultValue);
};

class CDAC_Modifier_Drow_Trueshot_Aura {
public:
    void* m_pVTable;                      // 0x000
    void* m_pOwner;                       // 0x008
    void* m_pCaster;                      // 0x010
    void* m_pAbility;                     // 0x018
    int   m_nModifierIndex;               // 0x020
    int   m_nStacks;                      // 0x024
    float m_flDieTime;                    // 0x028
    float m_flDuration;                   // 0x02C
    void* m_apThinkers[16];               // 0x030
    float m_flCachedProperties[16];       // 0x0B0
    int   m_anAuraTargets[64];            // 0x0F0
    void* m_apAttachedModifiers[128];     // 0x1F0
    float m_flPropertyCache[128];         // 0x5F0
    int   m_anPropertyIds[20];            // 0x7F0
    int   m_nBonus;                       // 0x840 ("bonus")
    int   m_nRange;                       // 0x844 ("range")

    void OnCreated(CDAC_ModifierCreatedContext* pCtx);
};

void CDAC_Modifier_Drow_Trueshot_Aura::OnCreated(CDAC_ModifierCreatedContext* pCtx)
{
    m_nBonus = pCtx->GetPropertyInt("bonus", 0);
    m_nRange = pCtx->GetPropertyInt("range", 0);
}
