#pragma once
// src: RTTI (.?AVCDAC_UI_UserName@@, .?AVCGameEventListener@@ in client.dll:0x239e70, 0x239ec0)
//      str "SteamID" @ 0xd55d28
// Canonical Source 2 CDAC_UI_UserName header (reads gameeventlistener.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "client_dac_avatarimage.h"
#include "gameeventlistener.h"

struct CUserNamePanoramaSymbol {
    uint16_t m_nValue;
    CUserNamePanoramaSymbol(const CUserNamePanoramaSymbol& other) : m_nValue(other.m_nValue) {}
};
static_assert(sizeof(CUserNamePanoramaSymbol) == 2, "CUserNamePanoramaSymbol size");

struct CUserNameCallback : public CCallbackImpl<16> {
    void* m_pObj;   // +0x10
    void* m_pFunc;  // +0x18
};
static_assert(sizeof(CUserNameCallback) == 0x20, "CUserNameCallback size");

using CDAC_UI_UserNamePanelBase = CDAC_UI_UserControl;

extern void UserName_BaseSetProperty(CDAC_UI_UserNamePanelBase* pPanel, CUserNamePanoramaSymbol sym, const char* pszVal); // src: client.dll:0x2398d0

// guess: names. Which options client.dll:0x239d00 writes into "{g:dac_persona:...}"; the meaning of "nl", "nt" and "nc" is not known.
enum UserNameOption_t : uint32_t {
    k_eUserNameOption_OmitNl = 0x01,  // "nl:" is not written
    k_eUserNameOption_OmitNt = 0x02,  // "nt:" is not written
    k_eUserNameOption_OmitNc = 0x04,  // "nc:" is not written
    k_eUserNameOption_Nick = 0x20,    // "nick:" is written
};

class CDAC_UI_UserName : public CDAC_UI_UserControl, public CGameEventListener {
public:
    virtual ~CDAC_UI_UserName() override;                    // src: client.dll:0x239c40 (177 B)
    virtual void FireGameEvent(IGameEvent* pEvent) override; // src: client.dll:0x239e70

    void RefreshNameDisplay();                                                // src: client.dll:0x239d00, str "{g:dac_persona:"
    void SetPropertyForward(CUserNamePanoramaSymbol sym, const char* pszVal); // src: client.dll:0x239ec0

    CUserNameCallback m_Callback; // +0x38..+0x58
    uint64_t m_nReserved58;       // +0x58..+0x60
    int32_t m_nWatchedEventID;    // +0x60
    panorama::CLabel* m_pLabel;   // +0x68 guess: name (made by the factory client.dll:0x239af0, null id)
    uint32_t m_nNameOptions;        // +0x70 guess: name; UserNameOption_t bits, 5 in the factory
    bool m_bLabelTextOutdated;    // +0x74 guess: name (set with each change of m_nNameOptions, client.dll:0x1421ed)
};
static_assert(offsetof(CDAC_UI_UserName, m_bRegisteredForEvents) == 0x30, "CDAC_UI_UserName::m_bRegisteredForEvents");
static_assert(offsetof(CDAC_UI_UserName, m_Callback) == 0x38, "CDAC_UI_UserName::m_Callback");
static_assert(offsetof(CDAC_UI_UserName, m_nWatchedEventID) == 0x60, "CDAC_UI_UserName::m_nWatchedEventID");
static_assert(sizeof(CDAC_UI_UserName) == 0x78, "CDAC_UI_UserName size");
