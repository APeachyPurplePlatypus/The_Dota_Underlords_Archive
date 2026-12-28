#pragma once
// src: RTTI .?AVCKeyBindingListenerMgr@@ (client.dll vtable 0xe82938); interface shape of the public SDK
//      ikeybindinglistener.h: one list of listeners per button code and one per bound command
#include "source2/tier1/splitscreenslot.h"
#include "source2/tier1/utldict.h"
#include "source2/tier1/utlvector.h"

enum ButtonCode_t : int;

// guess: method name. Order and types of the last three arguments: the calls at client.dll:0x81e518 and 0x81e5f3.
// The first argument: the shipped code passes a constant 0 before the button code. Its type is a guess by analogy: IN_KeyEvent of the
// calling class CSource2Client takes its slot as CSplitScreenSlot, and client_particle_parse.h shows that this build passes a slot as a
// class and not as int. With int the function has the same size, but two loop registers are swapped. No shipped listener or caller
// was found that names the type; if one turns up, check the type against it.
class IKeyBindingListener {
public:
    virtual void OnKeyBindingChanged(CSplitScreenSlot nSplitScreenSlot, ButtonCode_t buttonCode, const char* pchKeyName, const char* pchNewBinding) = 0;
};
const int BUTTON_CODE_COUNT = 0x201; // src: loop bound of RemoveListener, client.dll:0x81e32f

class CKeyBindingListenerMgr {
public:
    // Method names: public SDK
    virtual void AddListenerForCode(IKeyBindingListener* pListener, ButtonCode_t buttonCode);         // slot 0, client.dll:0x81df40
    virtual void AddListenerForBinding(IKeyBindingListener* pListener, const char* pchBindingString); // slot 1, client.dll:0x81e050
    virtual void RemoveListener(IKeyBindingListener* pListener);                                      // slot 2, client.dll:0x81e2b0

    void OnKeyBindingChanged(ButtonCode_t buttonCode, const char* pchKeyName, const char* pchNewBinding); // guess: name; expanded in client.dll:0x81e4b0

private:
    CUtlVector<IKeyBindingListener*> m_CodeListeners[BUTTON_CODE_COUNT]; // +0x08, guess: name
    CUtlDict<CUtlVector<IKeyBindingListener*>, int> m_BindingListeners;  // +0x3020, guess: name
};

inline void CKeyBindingListenerMgr::OnKeyBindingChanged(ButtonCode_t buttonCode, const char* pchKeyName, const char* pchNewBinding) {
    const CSplitScreenSlot nSplitScreenSlot(0);
    CUtlVector<IKeyBindingListener*>& codeListeners = m_CodeListeners[buttonCode];
    for (int i = 0; i < codeListeners.Count(); ++i) {
        codeListeners[i]->OnKeyBindingChanged(nSplitScreenSlot, buttonCode, pchKeyName, pchNewBinding);
    }

    int index = m_BindingListeners.Find(pchNewBinding);
    if (index != m_BindingListeners.InvalidIndex()) {
        for (IKeyBindingListener* pListener : m_BindingListeners[index]) {
            pListener->OnKeyBindingChanged(nSplitScreenSlot, buttonCode, pchKeyName, pchNewBinding);
        }
    }
}

extern CKeyBindingListenerMgr g_KeyBindingListenerMgr; // src: client.dll:0x10b9e80; guess: name
