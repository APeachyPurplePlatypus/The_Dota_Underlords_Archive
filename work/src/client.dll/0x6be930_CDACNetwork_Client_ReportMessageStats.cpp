#include "source2/client_dac_network_client.h"
#include "source2/gcsdk_console_table.h"
#include "dac_gamemessages.pb.h"

// src: guess - client.dll:0x6bec10 calls this on GDACNetwork_Client().
void CDACNetwork_Client::ReportMessageStats() {
    for (unsigned direction = 0; direction < 2; ++direction) {
        const bool sent = direction == 0;
        GCSDK::CConsoleTable table;
        table.SetTitle(sent ? "SENT MESSAGES" : "RECEIVED MESSAGES");
        table.AddIntColumn("ID", 5, GCSDK::k_EConsoleTableUnit_None);
        table.AddStringColumn("Msg", 0);
        table.AddIntColumn("Msgs", 1, GCSDK::k_EConsoleTableUnit_None);
        table.AddIntColumn("Bytes", 1, GCSDK::k_EConsoleTableUnit_Kilobytes);
        table.AddIntColumn("Max", 2, GCSDK::k_EConsoleTableUnit_Kilobytes);

        const auto& messages = sent ? m_mapSent : m_mapReceived;
        FOR_EACH_MAP(messages, index) {
            const MsgStats_t& stats = messages[index];
            table.AddIntCell(static_cast<uint32_t>(messages.Key(index)), nullptr);
            table.AddStringCell(EDACGameMessages_Name(messages.Key(index)).c_str(), nullptr);
            table.AddIntCell(stats.m_nMessages, nullptr);
            table.AddIntCell(stats.m_nTotalBytes, nullptr);
            table.AddIntCell(stats.m_nMaxBytes, nullptr);
            table.EndRow();
        }

        table.SortByColumn(table.FindColumn("Bytes"));
        table.Print(0, true);
    }
}
