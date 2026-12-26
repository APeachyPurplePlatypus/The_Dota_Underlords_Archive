// src: str "CNetworkFieldScratchData::Init" / "CNetworkFieldScratchData.m_MemoryStacks[ 0 ]";
//      mac552 __PRETTY_FUNCTION__ "virtual void CNetworkFieldScratchData::Init(uint32, LoggingChannelID_t)"
// client.dll:0xa56100 / server.dll:0xb28620 (vtable slot 1).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/networksystem/networkfieldscratchdata.h"

#define NETWORKSYSTEM_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\networksystem\\"

void CNetworkFieldScratchData::Init(uint32_t nBufferSize, LoggingChannelID_t nChannel) {
    m_nLoggingChannel = nChannel;
    m_nBufferSize = nBufferSize;
    CMemoryStack* pStack = new CMemoryStack;
    if (pStack->Init("CNetworkFieldScratchData.m_MemoryStacks[ 0 ]", m_nBufferSize, 0x1000, 0x1000, 16)) {
        m_MemoryStacks.AddToTail(pStack);
    } else {
        UTL_ERROR(NETWORKSYSTEM_PATH "networkfieldscratchdata.h", 36, "CNetworkFieldScratchData::Init",
                  "CNetworkFieldScratchData::Init failed on buffer of %u bytes.", m_nBufferSize);
    }
}
