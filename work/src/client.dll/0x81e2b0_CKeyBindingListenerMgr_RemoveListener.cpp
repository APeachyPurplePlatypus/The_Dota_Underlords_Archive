#include "source2/client_key_binding_listener_mgr.h"

// client.dll:0x81e2b0 (509 B)
void CKeyBindingListenerMgr::RemoveListener(IKeyBindingListener* pListener)
{
    for (int i = 0; i < sizeof(m_CodeListeners) / sizeof(m_CodeListeners[0]); ++i)
        m_CodeListeners[i].FindAndRemove(pListener);

    for (int i = m_BindingListeners.First(); i != m_BindingListeners.InvalidIndex(); i = m_BindingListeners.Next(i))
        m_BindingListeners[i].FindAndRemove(pListener);
}
