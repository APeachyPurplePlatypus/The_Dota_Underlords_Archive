#pragma once
// src: RTTI (.?AVCViewportClientSystem@@ in client.dll:0x8aa930)
// Canonical Source 2 CViewportClientSystem header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

class IViewportClientMode {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10();
    virtual void InitViewport(int32_t nFlags); // slot 11 (+0x58)
};

extern IViewportClientMode* g_pViewportClientMode; // src: client.dll:0x1162128

class CViewportClientSystem {
public:
    virtual bool Init(); // src: client.dll:0x8aa930
};
