#include "source2/client_dac_network_client.h"
#include "source2/gcsdk_console_table.h"
#include "dac_gamemessages.pb.h"

// src: guess - client.dll:0x6bec30, called on GDACNetwork_Client() by the command at 0x6beee0.
void CDACNetwork_Client::ReportNetBuffers() {
    GCSDK::CConsoleTable table;
    table.AddStringColumn("Type", 0);
    table.AddIntColumn("ID", 5, GCSDK::k_EConsoleTableUnit_None);
    table.AddIntColumn("Updates", 1, GCSDK::k_EConsoleTableUnit_None);
    table.AddIntColumn("Bytes", 1, GCSDK::k_EConsoleTableUnit_Kilobytes);
    table.AddIntColumn("Size", 1, GCSDK::k_EConsoleTableUnit_Kilobytes);
    table.AddIntColumn("Uncompressed", 1, GCSDK::k_EConsoleTableUnit_Kilobytes);
    table.AddIntColumn("MaxSize", 2, GCSDK::k_EConsoleTableUnit_Kilobytes);

    for (int handle = m_mapNetBuffers.FirstHandle(); handle != -1; handle = m_mapNetBuffers.NextHandle(handle)) {
        const CClientNetBuffer& buffer = *m_mapNetBuffers.m_table[handle].m_KV.m_Data;
        const auto type = static_cast<EDACNetBuffer>(buffer.m_key.m_nType);
        table.AddStringCell(EDACNetBuffer_Name(type).c_str(), nullptr);
        table.AddIntCell(buffer.m_key.m_nID, nullptr);
        table.AddIntCell(buffer.m_nUpdates, nullptr);
        table.AddIntCell(buffer.m_nBytes, nullptr);
        table.AddIntCell(buffer.m_vecData.Count(), nullptr);
        table.AddIntCell(buffer.m_bCompressed ? buffer.m_vecUncompressed.Count() : buffer.m_vecData.Count(), nullptr);
        table.AddIntCell(buffer.m_nMaxSize, nullptr);
        table.EndRow();
    }

    table.SortByColumn(table.FindColumn("Size|Accounts"));
    table.Print(0, true);
}
