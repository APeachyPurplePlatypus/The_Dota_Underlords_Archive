// src: RTTI (CSocketIterator::OnIterate 2-DLL open pair = 196 B, exact-refs:
//            server.dll:0x9c0290 & client.dll:0x918840).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include).

#include "source2/econ_socket_iterator.h"

bool CSocketIterator::OnIterate(SocketDesc_t* pDesc, SocketRefHolder_t* pHolder) {
    if ((pDesc->m_nFlags & m_nMask) != 0 && static_cast<uint32_t>(m_nCount) < 0x20u) {
        m_Slots[m_nCount].m_pHolder = pHolder;
        m_Slots[m_nCount].m_pDesc = pDesc;
        ++m_nCount;
        if (!pHolder->m_pObj->IsLocked()) {
            ++m_nValidCount;
        }
    }
    return true;
}
