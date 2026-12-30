#pragma once

#include "tier1/utlvector.h"
#include "interfaces/iapp_system.h"

// One display mode offered by the resolution drop-down (0x1c bytes; client.dll:0x208b0c compares +4 / +8 with the
// chosen width / height and +0x10 / +0x14 with two further values). guess: type and member names
struct SettingsVideoMode_t {
    int m_nIndex;        // +0x00 guess
    int m_nWidth;        // +0x04
    int m_nHeight;       // +0x08
    int m_nFormat;       // +0x0c guess
    int m_nRefreshNum;   // +0x10 guess
    int m_nRefreshDenom; // +0x14 guess
    int m_nFlags;        // +0x18 guess
};
static_assert(sizeof(SettingsVideoMode_t) == 0x1c, "SettingsVideoMode_t size");

// src: guess - client.dll:0x8b71cb and 0x20a250 enumerate display modes through slot 14.
class IClientVideoModes : public IAppSystem {
public:
    virtual void Slot11() = 0;
    virtual void Slot12() = 0;
    virtual void Slot13() = 0;
    virtual void GetVideoModes(CUtlVector<SettingsVideoMode_t>& modes, int adapter) = 0;
};
extern IClientVideoModes* g_pClientVideoModes; // src: client.dll:0x118e7d8
