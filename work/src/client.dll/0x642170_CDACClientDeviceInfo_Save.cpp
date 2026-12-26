// src: str "client_device_info.soc", "DEFAULT_WRITE_PATH"
#include "dac_gcmessages_client.pb.h"
#include "source2/client_device_info.h"
#include "source2/filesystem.h"
#include "source2/tier1/utlbuffer.h"

// client.dll:0x642170
void CDACClientDeviceInfo::Save() {
    if (!m_bLoaded)
        return;
    const std::string strInfo = m_Info.SerializeAsString();
    CUtlBuffer buf;
    buf.SetExternalBuffer((void*)strInfo.data(), (int)strInfo.size(), (int)strInfo.size());
    filesystem->WriteFile("client_device_info.soc", "DEFAULT_WRITE_PATH", buf);
}
