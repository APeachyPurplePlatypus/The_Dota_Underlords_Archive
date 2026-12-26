// src: RTTI (.?AVCDAC_UI_Settings_Panel@@, .?AVCPanel2D@panorama@@, .?AVIUIPanelClient@panorama@@,
//            .?AVIVoiceTarget@@) in client.dll (build 552)
// client.dll:0x206680 (350 B) CDAC_UI_Settings_Panel::~CDAC_UI_Settings_Panel (compiled with /GL)

#include <stddef.h>
#include <stdint.h>

#include "source2/panorama_event.h"
#include "source2/tier1/utlvector.h"

struct VoiceTargetMgrVtbl_t {
    void* m_Slots[0xd0 / 8];
    void (__fastcall *RemoveTarget)(void* pThis, void* pTarget);
};

struct VoiceTargetMgr_t {
    VoiceTargetMgrVtbl_t* m_pVtbl;
};

extern VoiceTargetMgr_t* g_pVoiceTargetMgr; // src: client.dll:0x111bf50

namespace panorama {
class IUIPanelClient {
public:
    virtual ~IUIPanelClient();
};

class CPanel2D : public IUIPanelClient {
public:
    virtual ~CPanel2D();
    uint8_t m_BaseState[0x18]; // +0x08..+0x1f // RULE-EXCEPTION: filler-member, opaque CPanel2D fields
};
} // namespace panorama

class __declspec(novtable) IVoiceTarget {
public:
    virtual ~IVoiceTarget() {}
};

struct SettingsOwnedStr_t {
    const char* m_pString;    // +0x00
    uint64_t m_nReserved08;   // +0x08
    uint64_t m_nReserved10;   // +0x10

    ~SettingsOwnedStr_t() {
        if (m_pString) {
            panorama::UIEventFree(m_pString);
        }
    }
};
static_assert(sizeof(SettingsOwnedStr_t) == 0x18, "SettingsOwnedStr_t size");

class CDAC_UI_Settings_Panel
    : public panorama::CPanel2D
    , public IVoiceTarget
{
public:
    uint8_t m_State28[0x178];        // +0x28..+0x19f // RULE-EXCEPTION: filler-member, opaque settings panel fields
    CUtlVector<void*> m_vecItems1A0; // +0x1a0..+0x1b7
    CUtlVector<void*> m_vecItems1B8; // +0x1b8..+0x1cf
    SettingsOwnedStr_t m_Str1D0;     // +0x1d0..+0x1e7
    SettingsOwnedStr_t m_Str1E8;     // +0x1e8..+0x1ff

    void ReleaseResources(); // src: client.dll:0x207c10
    virtual ~CDAC_UI_Settings_Panel();
};
static_assert(offsetof(CDAC_UI_Settings_Panel, m_vecItems1A0) == 0x1a0, "m_vecItems1A0");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_vecItems1B8) == 0x1b8, "m_vecItems1B8");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_Str1D0) == 0x1d0, "m_Str1D0");
static_assert(offsetof(CDAC_UI_Settings_Panel, m_Str1E8) == 0x1e8, "m_Str1E8");

CDAC_UI_Settings_Panel::~CDAC_UI_Settings_Panel() {
    if (g_pVoiceTargetMgr) {
        g_pVoiceTargetMgr->m_pVtbl->RemoveTarget(
            g_pVoiceTargetMgr, static_cast<IVoiceTarget*>(this));
    }
    ReleaseResources();
}
