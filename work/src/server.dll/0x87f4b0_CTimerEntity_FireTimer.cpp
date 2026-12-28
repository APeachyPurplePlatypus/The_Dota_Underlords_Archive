// src: public Source SDK 2013 game/server/logicentities.cpp CTimerEntity::FireTimer, ResetTimer; schema CTimerEntity
#define GAME_DLL
#include "source2/server_timer_entity.h"
#include "source2/entity_io.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_think.h"
#include "source2/vstdlib_random.h"

#define SF_TIMER_UPDOWN 1 // public Source SDK logicentities.cpp

inline void CTimerEntity::ResetTimer() {
    if (m_iDisabled)
        return;

    if (m_iUseRandomTime)
        m_flRefireTime = random->RandomFloat(m_flLowerRandomBound, m_flUpperRandomBound);

    Entity_SetNextThink(this, CurTime() + m_flRefireTime + m_flInitialDelay, ThinkContextToken());
}

// server.dll:0x87f4b0 (476 B)
void CTimerEntity::FireTimer() {
    if (!m_iDisabled) {
        m_flInitialDelay = 0;

        // Up/down timers alternate between two outputs.
        if (m_spawnflags & SF_TIMER_UPDOWN) {
            if (m_bUpDownState)
                m_OnTimerHigh.FireOutput(this, this);
            else
                m_OnTimerLow.FireOutput(this, this);

            m_bUpDownState = !m_bUpDownState;
        } else {
            m_OnTimer.FireOutput(this, this);
        }

        ResetTimer();
    }
}
