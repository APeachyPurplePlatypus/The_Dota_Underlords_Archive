// src: RTTI .?AVCKeyBindingListenerMgr@@ (client.dll vtable 0xe82938, slot 0); public Source SDK game/client/hud_basechat /
//      ikeybindinglistener interface shape: one listener list per button code. guess: member and method names
#include "../../include/source2/tier1/utlvector.h"

class IKeyBindingListener;
enum ButtonCode_t : int;
const int BUTTON_CODE_COUNT = 0x201; // src: loop bound of RemoveListener, client.dll:0x81e32f

class CKeyBindingListenerMgr {
public:
    virtual void AddListenerForCode(IKeyBindingListener* pListener, ButtonCode_t buttonCode); // slot 0

private:
    CUtlVector<IKeyBindingListener*> m_CodeListeners[BUTTON_CODE_COUNT]; // +0x08
};

// client.dll:0x81df40 (271 B)
void CKeyBindingListenerMgr::AddListenerForCode(IKeyBindingListener* pListener, ButtonCode_t buttonCode)
{
    CUtlVector<IKeyBindingListener*>& listeners = m_CodeListeners[buttonCode];
    if (listeners.Find(pListener) != listeners.InvalidIndex())
        return;
    listeners.AddToTail(pListener);
}
