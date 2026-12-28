// src: RTTI .?AVCLogicRelay@@ (server.dll) slot 123; public Source SDK game/server/logicrelay.cpp CLogicRelay::Think
#include "source2/server_logic_relay.h"
#include "source2/entity_io.h"

// src: public Source SDK util.cpp UTIL_Remove
static inline void UTIL_Remove(CBaseEntity* pEntity)
{
    FUN_00b2b7e0(g_pGameEntitySystem, pEntity);
}

// server.dll:0x75c740 (139 B)
void CLogicRelay::Think()
{
    // Fire an output when we spawn. This is used for self-starting an entity template
    m_OnSpawn.FireOutput(this, this);

    // We only get here if we had OnSpawn connections, so this is safe
    if (m_bTriggerOnce) {
        UTIL_Remove(this);
    }
}

// Source SDK 2013 CBaseEntityOutput::GetMaxDelay
static inline float GetMaxDelay(const CEntityIOOutput& output)
{
    float flMaxDelay = 0.0f;
    for (EntityIOConnection_t* ev = output.m_pConnections; ev != nullptr; ev = ev->m_pNext) {
        if (ev->m_flDelay > flMaxDelay)
            flMaxDelay = ev->m_flDelay;
    }
    return flMaxDelay;
}

// server.dll:0x75ca90 (314 B)
void CLogicRelay::InputTrigger(inputdata_t& inputdata)
{
    CEntityInstance* pCaller = m_bPassthoughCaller ? inputdata.pCaller : this;

    if (!m_bDisabled && !m_bWaitForRefire) {
        m_OnTrigger.FireOutput(inputdata.pActivator, pCaller);

        if (m_bTriggerOnce) {
            UTIL_Remove(this);
        } else if (!m_bFastRetrigger) {
            // Disable the relay so that it cannot be refired until after the last output has been fired.
            m_bWaitForRefire = true;
            g_pGameEntitySystem->AddEvent(this, "EnableRefire", this, pCaller, GetMaxDelay(m_OnTrigger) + 0.001f, 0);
        }
    }
}
