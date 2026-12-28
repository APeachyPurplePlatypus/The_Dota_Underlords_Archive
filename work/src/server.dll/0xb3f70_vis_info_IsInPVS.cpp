// src: str "vis_info_t::IsInPVS", its file and line, and the message
// server.dll:0xb3f70 (299 B); five shipped callers, one of them 0x8ded70 in server_player_setup_visibility.cpp.
// The string places the function in the header iscenesystem.h. Defined here until all callers of the header are known: an inline
// definition in server_pvs_manager.h changes the link of 0x8ded70.
#include "source2/server_pvs_manager.h"

bool vis_info_t::IsInPVS(int nCluster) const {
    if (nCluster < 0 || !m_nPVSSize || !m_pPVS)
        return false;

    unsigned int nOffset = (unsigned int)nCluster >> 3;
    if (nOffset > (unsigned int)m_nPVSSize)
        UTL_ERROR("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\scenesystem\\iscenesystem.h", 0x163, "vis_info_t::IsInPVS",
            "CheckOriginInPVS:  cluster would read past end of pvs data (cluster %d, offset %u:%u)\n", nCluster, nOffset, m_nPVSSize);
    if (((const uint32_t*)m_pPVS)[nCluster >> 5] & (1 << (nCluster & 31)))
        return true;
    return false;
}
