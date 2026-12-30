// src: RTTI .?AVCKeyBindingListenerMgr@@ (client.dll vtable 0xe82938, slot 1)
#include "source2/client_key_binding_listener_mgr.h"

// client.dll:0x81e050 (599 B)
void CKeyBindingListenerMgr::AddListenerForBinding(IKeyBindingListener* pListener, const char* pchBindingString)
{
    int index = m_BindingListeners.Find(pchBindingString);
    if (index == m_BindingListeners.InvalidIndex())
    {
        index = m_BindingListeners.InsertWithDupes(pchBindingString);
    }

    CUtlVector<IKeyBindingListener*>& listeners = m_BindingListeners[index];
    if (listeners.Find(pListener) != listeners.InvalidIndex())
        return;

    listeners.AddToTail(pListener);
}
