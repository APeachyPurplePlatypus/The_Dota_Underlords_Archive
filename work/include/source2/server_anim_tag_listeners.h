#pragma once
#include "server_entities.h"

static_assert(offsetof(CAudioEventTagListener, m_Listener) == 0x30, "Audio tag registration offset");
static_assert(offsetof(CBaseAnimating, m_OnIgnite) == 0x680, "Server ignition output offset");
static_assert(offsetof(CBaseAnimating, m_Easings) == 0x768, "Server easing state offset");

void CBaseAnimating_ClearAnimTagListeners(CBaseAnimating* entity);
