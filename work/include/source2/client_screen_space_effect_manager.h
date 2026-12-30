#pragma once
// src: RTTI (.?AVCScreenSpaceEffectManager@@ in client.dll:0x890590, 0x8905c0, 0x890630, 0x890730)
//      str "Could not find screen space effect %s\n" @ 0xe944b8; imp:tier0.dll!V_stricmp_fast, Warning
// Canonical Source 2 CScreenSpaceEffectManager header (standalone, 0 overlap with frozen headers).

#include <stddef.h>
#include <stdint.h>

extern "C" {
__declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

class IScreenSpaceEffect {
public:
    virtual void v00();
    virtual void Init();                   // slot 1 (+0x08)
    virtual void v02();
    virtual void v03();
    virtual void SetEnabled(bool bEnable); // slot 4 (+0x20)
};

struct CScreenSpaceEffectRegistration {
    const char* m_pszEffectName;             // +0x00
    IScreenSpaceEffect* m_pEffect;           // +0x08
    CScreenSpaceEffectRegistration* m_pNext; // +0x10
};
static_assert(offsetof(CScreenSpaceEffectRegistration, m_pEffect) == 0x08, "m_pEffect");
static_assert(offsetof(CScreenSpaceEffectRegistration, m_pNext) == 0x10, "m_pNext");

extern CScreenSpaceEffectRegistration* g_pScreenSpaceEffectHead; // src: client.dll:0x118ef30

class CScreenSpaceEffectManager {
public:
    virtual void InitScreenSpaceEffects();                                                 // slot 0 (+0x00) src: client.dll:0x890590
    virtual void ShutdownScreenSpaceEffects();                                             // slot 1 (+0x08)
    virtual IScreenSpaceEffect* GetScreenSpaceEffect(const char* pszEffectName);           // slot 2 (+0x10) src: client.dll:0x8905c0
    virtual void EnableScreenSpaceEffect(IScreenSpaceEffect* pEffect, void* pContext);     // slot 3 (+0x18)
    virtual void EnableScreenSpaceEffectByName(const char* pszEffectName, void* pContext); // slot 4 (+0x20) src: client.dll:0x890630
    virtual void DisableAllScreenSpaceEffects();                                           // slot 5 (+0x28) src: client.dll:0x890730
    virtual void StartScreenSpaceEffect(const char* pszEffectName); // slot 6
    // MSVC lays out virtual overloads in reverse declaration order.
    virtual void DisableScreenSpaceEffect(const char* pszEffectName); // slot 8, client.dll:0x8906e0
    virtual void DisableScreenSpaceEffect(IScreenSpaceEffect* pEffect); // slot 7, client.dll:0x890710
};

// src: guess - client.dll:0x7f6450 dispatches through the object at 0x109b190.
extern CScreenSpaceEffectManager g_ScreenSpaceEffectManager;
