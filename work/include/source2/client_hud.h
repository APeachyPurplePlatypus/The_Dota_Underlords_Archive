#pragma once

#include "client_video_modes.h"
#include "tier1/utldict.h"
#include "tier1/utlstack.h"

class CHudElement;
struct HudRenderGroup;

// src: guess - per-slot GetHud result. Element traversal and reset at client.dll:0x8b15c0,
// render group lookup at 0x8b16e0 and slot visibility test at 0x8b12b0.
class CClientHud {
public:
    void TakeVideoModeScreenshots();

    int m_nFlags;
    float m_flScale;
    float m_flTime;
    float m_flFOVSensitivityAdjust;
    CUtlDict<CHudElement*> m_Elements;
    CUtlVector<CHudElement*> m_HudList;
    CUtlMap<int, HudRenderGroup*> m_RenderGroups;
    int m_nHideHud;
    int m_nSplitScreenSlot;
    bool m_bActive;
    bool m_bTakingVideoModeScreenshots;
    CUtlStack<SettingsVideoMode_t> m_ScreenshotModes;
};
static_assert(offsetof(CClientHud, m_Elements) == 0x10, "HUD elements");
static_assert(offsetof(CClientHud, m_RenderGroups) == 0x58, "HUD render groups");
static_assert(offsetof(CClientHud, m_bTakingVideoModeScreenshots) == 0x89, "HUD screenshot flag");
static_assert(offsetof(CClientHud, m_ScreenshotModes) == 0x90, "HUD screenshot stack");
