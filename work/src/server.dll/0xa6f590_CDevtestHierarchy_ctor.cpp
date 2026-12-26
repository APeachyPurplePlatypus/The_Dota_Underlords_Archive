// src: RTTI and schema of the class; called by its entity factory (server.dll:0xa717d0)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_devtest.h"
#include "source2/mathlib_types.h"

// server.dll:0xa6f590 (382 B)
CDevtestHierarchy::CDevtestHierarchy() : m_vDynamicAttachOffset(0.0f, 0.0f, 0.0f), m_nDynamicResetCount(1) {
    m_nTestMode = 1;
    m_bChildIsDynamic = false;
    m_nTestIndex = 0;
    m_nCurrType = 0;
    m_nCurrentModel = 0;
}
