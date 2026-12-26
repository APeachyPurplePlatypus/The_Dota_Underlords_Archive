// game/server/logicrelay.cpp (client copy of the class)
// src: Source SDK 2013 CLogicRelay::InputTrigger; str "EnableRefire". The link (/GL, this source alone) keeps
//      the last stores to the empty value of FireOutput; as a plain object only these four instructions are missing.
#include "source2/client_logic_relay.h"

// src: client.dll:0xa4c160 (the event queue of the entity system; server twin declared in logic_branch.h). guess: name
void AddEntityIOEvent(CEntitySystem* pEntitySystem, CEntityInstance* pTarget, const char* pszInput, CEntityInstance* pActivator,
                      CEntityInstance* pCaller, float flDelay, int nOutputID);

// Source SDK 2013 CBaseEntityOutput::GetMaxDelay
inline float GetMaxDelay(const CEntityIOOutput& output) {
    float flMaxDelay = 0.0f;
    for (EntityIOConnection_t* ev = output.m_pConnections; ev != nullptr; ev = ev->m_pNext) {
        if (ev->m_flDelay > flMaxDelay)
            flMaxDelay = ev->m_flDelay;
    }
    return flMaxDelay;
}

// client.dll:0x737030 (298 B)
void CLogicRelay::InputTrigger(inputdata_t& inputdata) {
    CEntityInstance* pCaller = m_bPassthoughCaller ? inputdata.pCaller : this;

    if (!m_bDisabled && !m_bWaitForRefire) {
        m_OnTrigger.FireOutput(inputdata.pActivator, pCaller);

        if (m_bTriggerOnce) {
            UTIL_Remove(this);
        } else if (!m_bFastRetrigger) {
            // Disable the relay so that it cannot be refired until after the last output has been fired.
            m_bWaitForRefire = true;
            AddEntityIOEvent(g_pEntitySystem, this, "EnableRefire", this, pCaller, GetMaxDelay(m_OnTrigger) + 0.001f, 0);
        }
    }
}
