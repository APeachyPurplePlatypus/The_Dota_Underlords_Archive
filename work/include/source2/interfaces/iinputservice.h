#pragma once
// src: build 552 libengine2.dylib CInputService (70 slots, RTTI verified) ("InputService_001")
//      + Windows call-site verification on client.dll:0x111bf38 (1-slot MSVC dtor shift vs macOS Itanium):
//        slot 43 (+0x158): RegisterInputValue(void*) (client.dll:0x043bce; macOS slot 44 __PRETTY_FUNCTION__)
//        slot 53 (+0x1a8): SaveConvarState() (macOS slot 54 __PRETTY_FUNCTION__)
//        slot 59 (+0x1d8): IsMouseActive() (macOS slot 60 delegates to input system +0x88)
//        slot 60 (+0x1e0): IsKeyCodePressed(int) (client.dll:0x653373; macOS slot 61 tests button range [0x50..0x57])
//        slot 61 (+0x1e8): GetMousePosition(int*, int*) (client.dll:0x63c431 reads two ints from out buffer)
//        slot 62 (+0x1f0): SetMousePosition(int, int) (client.dll:0x1170f3 passes (int, int))

#include <stdint.h>
#include "iengineservice.h"

class IInputService : public IEngineService {
public:
    virtual ~IInputService() = 0;                                                          // slot 22 (+0xb0)
    virtual void InpSvcSlot23() = 0;
    virtual void InpSvcSlot24() = 0;
    // slot 25 (+0xc8) guess: names; server.dll:0x73125c, 0x731ad4 put a command back into the command buffer
    virtual void AddCommandText(int nBuffer, const char* pszCommand, int nSource, int nTicks) = 0;
    virtual void InpSvcSlot26() = 0;
    virtual void InpSvcSlot27() = 0;
    virtual void InpSvcSlot28() = 0;
    virtual void InpSvcSlot29() = 0;
    virtual void InpSvcSlot30() = 0;
    virtual void InpSvcSlot31() = 0;
    virtual void PushInputContext(void* pContext) = 0;                                     // slot 32 (+0x100) // src: guess - client.dll:0x111bf38 slot 32
    virtual void InpSvcSlot33() = 0;
    virtual void InpSvcSlot34() = 0;
    virtual void InpSvcSlot35() = 0;
    virtual void InpSvcSlot36() = 0;
    virtual void InpSvcSlot37() = 0;
    virtual void InpSvcSlot38() = 0;
    virtual void InpSvcSlot39() = 0;
    virtual void InpSvcSlot40() = 0;
    virtual void InpSvcSlot41() = 0;
    virtual void InpSvcSlot42() = 0;
    virtual void RegisterInputValue(void* pInputValue) = 0;                                // slot 43 (+0x158) // src: __PRETTY_FUNCTION__ macOS slot 44 -> Win slot 43
    virtual void UnregisterInputValue(void* pInputValue) = 0;                              // slot 44 (+0x160) // src: guess - macOS slot 45 clears map entry
    virtual void BindInputAction(void* pA, void* pB) = 0;                                  // slot 45 (+0x168) // src: guess - macOS slot 46
    virtual void SetRelativeMouseMode(bool bRelative) = 0;                                 // slot 46 (+0x170) // src: guess - client.dll:0x73b274 passes true
    virtual void InpSvcSlot47() = 0;
    virtual void InpSvcSlot48() = 0;
    virtual void InpSvcSlot49() = 0;
    virtual void InpSvcSlot50() = 0;
    virtual void InpSvcSlot51() = 0;
    virtual void InpSvcSlot52() = 0;
    virtual void SaveConvarState() = 0;                                                    // slot 53 (+0x1a8) // src: __PRETTY_FUNCTION__ macOS slot 54 -> Win slot 53
    virtual void InpSvcSlot54() = 0;
    virtual void InpSvcSlot55() = 0;
    virtual void InpSvcSlot56() = 0;
    virtual void InpSvcSlot57() = 0;
    virtual void InpSvcSlot58() = 0;
    virtual bool IsMouseCursorVisible() = 0;                                               // slot 59 (+0x1d8) // src: guess - macOS slot 60 delegates +0x88
    virtual bool IsInputButtonHeld(int nCode) = 0;                                         // slot 60 (+0x1e0) // src: guess - client.dll:0x653373 tests bool return
    virtual void GetCursorPos(int* pnX, int* pnY) = 0;                                     // slot 61 (+0x1e8) // src: guess - two results at client.dll:0x657d10; 0x63c431 reads 2x int out
    virtual void SetCursorPos(int nX, int nY) = 0;                                         // slot 62 (+0x1f0) // src: guess - client.dll:0x1170f3 passes (int, int)
    virtual void InpSvcSlot63() = 0;
    virtual void InpSvcSlot64() = 0;
    virtual void InpSvcSlot65() = 0;
    virtual void InpSvcSlot66() = 0;
    virtual bool FindInputListener(void* pListener) = 0;                                   // slot 67 (+0x218) // src: guess - scans listener array at +0x359c8/+0x359d0
};

extern IInputService* g_pInputService; // src: client.dll:0x111bf38
