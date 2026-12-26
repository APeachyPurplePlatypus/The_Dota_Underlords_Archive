// src: client.dll:0x6be560 (called by CDACNetwork_Client::DisconnectFromServer and by the destructor of the one object, 0xc77f10)
#include "source2/client_dac_network_client.h"

// client.dll:0x6be560
void CDACNetwork_Client::ResetSession() {
    for (int i = m_mapNetBuffers.FirstHandle(); i != -1; i = m_mapNetBuffers.NextHandle(i))
        delete m_mapNetBuffers.m_table[i].m_KV.m_Data;
    m_mapNetBuffers.Purge();
}
