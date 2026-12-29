#include "source2/client_db_page_loadout.h"

// src: guess - client.dll:0x0e7bd0 releases owned lists before the loadout state destructor.
// Related walk in client.dll:0x0bab70 uses the large hash map and reverses the purge order.
void CDacLoadoutSubState::Shutdown()
{
    for (int i = 0; i < m_slotLists.MaxElement(); ++i) {
        if (m_slotLists.IsValidIndex(i))
            delete m_slotLists.Element(i);
    }
    m_slotLists.Purge();
}
