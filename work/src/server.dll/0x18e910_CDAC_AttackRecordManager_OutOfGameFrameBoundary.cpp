// src: RTTI .?AVCDAC_AttackRecordManager@@ (vtable server.dll:0xd20b60, slot 11)
// server.dll 0x18e910 (179 B): the manager's slot-11 game-system hook (slot name of the shared IGameSystem
// declaration) deletes every live attack record, frees the vector's memory and restarts the record numbering.
// The record's destruction (its CUtlReferenceList member clearing every reference to it) is inline in the loop;
// the delete is the sized global one (server.dll:0xb7f090, 0x90 bytes).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_dac_attack_records.h"

void CDAC_AttackRecordManager::GameDeactivate(const EventGameDeactivate_t& msg)
{
    m_AttackRecords.PurgeAndDeleteElements();
    m_iNextRecord = 0;
}
