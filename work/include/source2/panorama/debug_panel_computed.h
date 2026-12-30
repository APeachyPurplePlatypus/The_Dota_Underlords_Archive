#pragma once
// panorama::CDebugPanelComputed, the "computed" page of the panel debugger (panorama.lib inside client.dll).
// src: RTTI .?AVCDebugPanelComputed@panorama@@ (vtable client.dll:0xcd66d0, sizeof 0x138 from 0xb90a10);
//      str "CDebugPanelComputed::Build".
#include "iuipanel.h"
#include "panel2d.h"

namespace panorama {

// A callback that the UI engine calls after a delay. src: client.dll:0xb63b30 (Schedule), 0xb63aa0 (Cancel). guess: name
class CPanelTimer {
public:
    void Schedule(double flDelay); // src: client.dll:0xb63b30
    void Cancel();                 // src: client.dll:0xb63aa0

    uint8_t m_Unk00[0x20]; // +0x00 RULE-EXCEPTION: filler-member, delegate and state not used by the bodies below
};

class CDebugPanelComputed : public CPanel2D {
public:
    void Build();          // src: client.dll:0xb8e5a0, str "CDebugPanelComputed::Build"
    void OnRefreshTimer(); // src: client.dll:0xb8e560 guess: name (the callback of m_RefreshTimer, set by 0xb90a10)

    uint8_t m_Unk20[0x08];      // +0x20 RULE-EXCEPTION: filler-member, state not used by the bodies above
    CPanelTimer m_RefreshTimer; // +0x28 guess: name
};
static_assert(offsetof(CDebugPanelComputed, m_RefreshTimer) == 0x28, "CDebugPanelComputed::m_RefreshTimer");

} // namespace panorama
