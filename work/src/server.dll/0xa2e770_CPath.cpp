// src: RTTI - CPath primary vtable at server.dll:0xfac6d0, slot 1.
// src: guess - Invalidate clears path state and resets the age timer.
#define GAME_DLL
#include "source2/server_nav_path.h"

void CPath::Invalidate() {
    m_nSegmentCount = 0;
    m_nPathState = 0;
    m_age.m_timestamp = -1.0f;
    m_bPathValid = false;
    OnPathChanged();
}
