// src: str "%s:  FindOrAddRestoreLookupTable( %s )\n", "SV";
//      str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`.
// Authentic /GL LTCG unity group (COMMON.md LTCG rules 1-5):
//   - server.dll:0x728030 (472 B, 3 ch) CRestoreLookupManager::FindOrAddRestoreLookupTable
//   - server.dll:0x770880 (354 B, 1 ch) CUtlRBTree<..., int>::Insert(node, nMode = 0)

#include "include/saverestore_lookup.h"

// server.dll:0x728030 (472 B, 3 chunks)
CRestoreLookupTable* CRestoreLookupManager::FindOrAddRestoreLookupTable(const char* pName) {
    int idx = m_Tables.Find(pName);
    if (idx == m_Tables.InvalidIndex()) {
        if (LoggingSystem_IsChannelEnabled(LOG_SAVERESTORE, LS_MESSAGE)) {
            LoggingSystem_Log(
                LOG_SAVERESTORE,
                LS_MESSAGE,
                "%s:  FindOrAddRestoreLookupTable( %s )\n",
                "SV",
                pName);
        }
        CRestoreLookupTable* pTable = new CRestoreLookupTable();
        idx = m_Tables.Insert(pName, pTable);
    }
    return m_Tables.Element(idx);
}
