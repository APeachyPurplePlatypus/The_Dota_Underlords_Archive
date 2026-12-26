#pragma once
// src: public Source 2 SDK public/inputsystem/iinputsystem.h + build 552 libinputsystem.dylib
//      CInputSystem (90 slots, RTTI verified) ("InputSystemVersion001").
//      Exact build-552 anchors verified against libinputsystem.dylib + client.dll:0x111bc88:
//        slot 38 (+0x130): ButtonCodeToString(int) (tail-calls string table)
//        slot 39 (+0x138): StringToButtonCode(const char*) (client.dll:0x6bcb8a returns uint16)
//        slot 41 (+0x148): SleepUntilInput(int) (str "CInputSystem::SleepUntilInput")
//        slot 54 (+0x1b0): LoadCursorFromFile(const char*, const char*) (str "/cursor.res")
//        slot 62 (+0x1f0): IsInputEnabled() (reads bool [this+0x4c], client.dll:0x811bb6)
//        slot 65 (+0x208): IsMouseCaptured() (reads bool [this+0x24e4])
//        slot 81 (+0x288): IsIMEEnabled() (reads bool [this+0x52])
//        slot 82 (+0x290): SetIMEEnabled(bool) (str "-noime")

#include <stdint.h>
#include "iapp_system.h"

class IInputSystem : public IAppSystem {
public:
    virtual void InpSlot11() = 0;
    virtual void InpSlot12() = 0;
    virtual void InpSlot13() = 0;
    virtual void InpSlot14() = 0;
    virtual void InpSlot15() = 0;
    virtual void InpSlot16() = 0;
    virtual void InpSlot17() = 0;
    virtual void InpSlot18() = 0;
    virtual void InpSlot19() = 0;
    virtual void InpSlot20() = 0;
    virtual void InpSlot21() = 0;
    virtual void InpSlot22() = 0;
    virtual void InpSlot23() = 0;
    virtual void InpSlot24() = 0;
    virtual void InpSlot25() = 0;
    virtual void InpSlot26() = 0;
    virtual void InpSlot27() = 0;
    virtual void InpSlot28() = 0;
    virtual void InpSlot29() = 0;
    virtual void InpSlot30() = 0;
    virtual void InpSlot31() = 0;
    virtual void InpSlot32() = 0;
    virtual void InpSlot33() = 0;
    virtual void InpSlot34() = 0;
    virtual void InpSlot35() = 0;
    virtual void InpSlot36() = 0;
    virtual void InpSlot37() = 0;
    virtual const char* ButtonCodeToString(int code) const = 0;                      // slot 38 (+0x130)
    virtual int StringToButtonCode(const char* pString) const = 0;                   // slot 39 (+0x138)
    virtual const char* AnalogCodeToString(int code) const = 0;                      // slot 40 (+0x140)
    virtual void SleepUntilInput(int nMaxSleepTimeMS = -1) = 0;                      // slot 41 (+0x148)
    virtual int VirtualKeyToButtonCode(int nVirtualKey) const = 0;                   // slot 42 (+0x150)
    virtual int ButtonCodeToVirtualKey(int code) const = 0;                          // slot 43 (+0x158)
    virtual int ScanCodeToButtonCode(int lParam) const = 0;                          // slot 44 (+0x160)
    virtual void SetCursorPosition(int x, int y, void* hWnd = nullptr) = 0;          // slot 45 (+0x168)
    virtual void InpSlot46() = 0;
    virtual void InpSlot47() = 0;
    virtual void InpSlot48() = 0;
    virtual void SetStandardCursorIcon(int nId, void* hCursor) = 0;                  // slot 49 (+0x188) // src: guess - stores [this+id*8+0x2878]
    virtual void InpSlot50() = 0;
    virtual void InpSlot51() = 0;
    virtual void InpSlot52() = 0;
    virtual void InpSlot53() = 0;
    virtual void* LoadCursorFromFile(const char* pFileName, const char* pPathID = nullptr) = 0; // slot 54 (+0x1b0)
    virtual void InpSlot55() = 0;
    virtual void SetCursorIcon(void* hCursor, void* hWnd = nullptr) = 0;             // slot 56 (+0x1c0)
    virtual void InpSlot57() = 0;
    virtual void InpSlot58() = 0;
    virtual void InpSlot59() = 0;
    virtual void InpSlot60() = 0;
    virtual void InpSlot61() = 0;
    virtual bool IsInputEnabled() const = 0;                                         // slot 62 (+0x1f0) // src: guess - reads [this+0x4c]
    virtual void InpSlot63() = 0;
    virtual void InpSlot64() = 0;
    virtual bool IsMouseCaptured() const = 0;                                        // slot 65 (+0x208) // src: guess - reads [this+0x24e4]
    virtual void InpSlot66() = 0;
    virtual void InpSlot67() = 0;
    virtual void InpSlot68() = 0;
    virtual void InpSlot69() = 0;
    virtual bool IsRelativeMouseMode() const = 0;                                    // slot 70 (+0x230) // src: guess - returns false on macOS
    virtual bool IsTouchInputActive() const = 0;                                     // slot 71 (+0x238) // src: guess - returns false on macOS
    virtual void InpSlot72() = 0;
    virtual void InpSlot73() = 0;
    virtual void InpSlot74() = 0;
    virtual void InpSlot75() = 0;
    virtual void InpSlot76() = 0;
    // slot 77 (+0x268) guess: name; the text of a key for the player (client.dll:0x202b40, 0x6bceb0 show the result)
    virtual const char* ButtonCodeToDisplayString(int code) const = 0;
    virtual void InpSlot78() = 0;
    virtual void InpSlot79() = 0;
    virtual void InpSlot80() = 0;
    virtual bool IsIMEEnabled() const = 0;                                           // slot 81 (+0x288) // src: guess - reads [this+0x52]
    virtual void SetIMEEnabled(bool bEnable) = 0;                                    // slot 82 (+0x290) // src: guess - checks "-noime"
    virtual void InpSlot83() = 0;
    virtual void InpSlot84() = 0;
    virtual void InpSlot85() = 0;
    virtual void ResetCursorState() = 0;                                             // slot 86 (+0x2b0) // src: guess - no-op on macOS
};

extern IInputSystem* g_pInputSystem; // src: client.dll:0x111bc88
