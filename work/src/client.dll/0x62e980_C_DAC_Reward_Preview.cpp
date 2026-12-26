#include "source2/client_dac_reward_preview.h"

// src: guess - client.dll 0x62e980, reset a defeated clicker or play the configured idle sequence.
void C_DAC_Reward_Preview::RefreshAnimation(bool /*bForce*/)
{
    if (m_nClickerStartHealth > 0 && m_nClickerHealth <= 0) {
        m_nClickerHealth = m_nClickerStartHealth;
        auto sequence = SelectSequence(1534);
        ResetSequence(sequence);
        GetController()->m_bDirty = true;
    } else {
        auto sequence = SelectSequence(m_IdleActivity);
        ResetSequence(sequence);
        bool dirty = m_IdleActivity != 1500;
        GetController()->m_bDirty = dirty;
    }
}
