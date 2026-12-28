#pragma once
// src: str "RenderDeviceMgr001" (the client's interface table names the global client.dll:0x111bc18 with it).
//      Slots seen in client.dll: 25 (+0xc8) returns the KeyValues with "setting.mat_vsync", "setting.shaderquality" ...,
//      27 (+0xd8) saves them (client.dll:0x207c10). guess: member names
#include "iapp_system.h"

class KeyValues;

class IRenderDeviceMgr : public IAppSystem {
public:
    virtual void Unk_11() = 0; // slot 11
    virtual void Unk_12() = 0; // slot 12
    virtual void Unk_13() = 0; // slot 13
    virtual void Unk_14() = 0; // slot 14
    virtual void Unk_15() = 0; // slot 15
    virtual void Unk_16() = 0; // slot 16
    virtual void Unk_17() = 0; // slot 17
    virtual void Unk_18() = 0; // slot 18
    virtual void Unk_19() = 0; // slot 19
    virtual void Unk_20() = 0; // slot 20
    virtual void Unk_21() = 0; // slot 21
    virtual void Unk_22() = 0; // slot 22
    virtual void Unk_23() = 0; // slot 23
    virtual void Unk_24() = 0; // slot 24
    virtual KeyValues* GetVideoSettings() = 0; // slot 25 (+0xc8)
    virtual void Unk_26() = 0;                 // slot 26
    virtual void SaveVideoSettings() = 0;      // slot 27 (+0xd8)
};

extern IRenderDeviceMgr* g_pRenderDeviceMgr; // src: client.dll:0x111bc18
