#pragma once
// src: RTTI (.?AVCDAC_UI_UserName@@, .?AVCGameEventListener@@ in client.dll:0x239e70, 0x239ec0)
//      str "SteamID" @ 0xd55d28
// Canonical Source 2 CDAC_UI_UserName header (reads gameeventlistener.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventlistener.h"

struct CUserNamePanoramaSymbol {
    uint16_t m_nValue;
    CUserNamePanoramaSymbol(const CUserNamePanoramaSymbol& other) : m_nValue(other.m_nValue) {}
};
static_assert(sizeof(CUserNamePanoramaSymbol) == 2, "CUserNamePanoramaSymbol size");

extern "C" __declspec(dllimport) void SteamAPI_UnregisterCallback(void* pCallback);

template <int32_t N>
class CCallbackImpl {
public:
    virtual void Run(void* pvParam);
    virtual void RunEx(void* pvParam, bool bIOFailure, uint64_t hSteamAPICall);
    virtual int32_t GetCallbackSizeBytes();

    uint8_t m_nCallbackFlags; // +0x08
    int32_t m_iCallback;      // +0x0c

    ~CCallbackImpl() {
        if ((m_nCallbackFlags & 1u) != 0) {
            SteamAPI_UnregisterCallback(this);
        }
    }
};
static_assert(sizeof(CCallbackImpl<16>) == 0x10, "CCallbackImpl<16> size");

struct CUserNameCallback : public CCallbackImpl<16> {
    void* m_pObj;   // +0x10
    void* m_pFunc;  // +0x18
};
static_assert(sizeof(CUserNameCallback) == 0x20, "CUserNameCallback size");

class CDAC_UI_UserNameRoot {
public:
    virtual ~CDAC_UI_UserNameRoot(); // src: client.dll:0xaf5df0

    uint8_t m_Opaque08[0x18]; // +0x08..+0x20 // RULE-EXCEPTION: filler-member, opaque Panorama user control base prefix before SteamID (+0x20)
    uint64_t m_ulSteamID;     // +0x20
};
static_assert(offsetof(CDAC_UI_UserNameRoot, m_ulSteamID) == 0x20, "CDAC_UI_UserNameRoot::m_ulSteamID");
static_assert(sizeof(CDAC_UI_UserNameRoot) == 0x28, "CDAC_UI_UserNameRoot size");

// src: RTTI (.?AVCDAC_UI_UserControl@@, vtable client.dll:0xd52bd8)
class CDAC_UI_UserControl : public CDAC_UI_UserNameRoot {
public:
    virtual ~CDAC_UI_UserControl() override {}
};
static_assert(sizeof(CDAC_UI_UserControl) == 0x28, "CDAC_UI_UserControl size");

using CDAC_UI_UserNamePanelBase = CDAC_UI_UserControl;

extern void UserName_BaseSetProperty(CDAC_UI_UserNamePanelBase* pPanel, CUserNamePanoramaSymbol sym, const char* pszVal); // src: client.dll:0x2398d0

class CDAC_UI_UserName : public CDAC_UI_UserControl, public CGameEventListener {
public:
    virtual ~CDAC_UI_UserName() override;                    // src: client.dll:0x239c40 (177 B)
    virtual void FireGameEvent(IGameEvent* pEvent) override; // src: client.dll:0x239e70

    void RefreshNameDisplay();                                                // src: client.dll:0x239d00
    void SetPropertyForward(CUserNamePanoramaSymbol sym, const char* pszVal); // src: client.dll:0x239ec0

    CUserNameCallback m_Callback; // +0x38..+0x58
    uint64_t m_nReserved58;       // +0x58..+0x60
    int32_t m_nWatchedEventID;    // +0x60
    uint8_t m_Opaque64[0x14];     // +0x64..+0x78 // RULE-EXCEPTION: filler-member, opaque CDAC_UI_UserName tail
};
static_assert(offsetof(CDAC_UI_UserName, m_bRegisteredForEvents) == 0x30, "CDAC_UI_UserName::m_bRegisteredForEvents");
static_assert(offsetof(CDAC_UI_UserName, m_Callback) == 0x38, "CDAC_UI_UserName::m_Callback");
static_assert(offsetof(CDAC_UI_UserName, m_nWatchedEventID) == 0x60, "CDAC_UI_UserName::m_nWatchedEventID");
static_assert(sizeof(CDAC_UI_UserName) == 0x78, "CDAC_UI_UserName size");
