// src: client.dll:0x6be7a0
#include "source2/client_dac_network_client.h"
#include "source2/tier1/utlrbtree_insert.h"

// src: public SDK tier1/utlmap.h, key-only insertion as in the server message stats map.
template <>
int CDACNetwork_Client::MessageStatsMap_t::Insert(const EDACGameMessages& key) {
    return m_Tree.InsertAllowDuplicates(Node_t(key));
}

void CDACNetwork_Client::RecordMessageStats(EDACGameMessages messageID, bool sent, size_t bytes) {
    auto& messages = sent ? m_mapSent : m_mapReceived;
    int index = messages.Find(messageID);
    if (index == messages.InvalidIndex())
        index = messages.Insert(messageID);

    MsgStats_t& stats = messages[index];
    ++stats.m_nMessages;
    const auto messageBytes = static_cast<uint32_t>(bytes);
    stats.m_nTotalBytes += messageBytes;
    stats.m_nMaxBytes = stats.m_nMaxBytes > messageBytes ? stats.m_nMaxBytes : messageBytes;
}
