// src: RTTI .?AVCGameConfiguration@@ (vtable client.dll:0xd6e628 / server.dll:0xe26d08, slot 22)
// The delete below also makes the compiler emit KeyValues' scalar deleting destructor, client.dll:0x292320 /
// server.dll:0x298990 (78 B).
#include "source2/game_configuration.h"
#include "source2/tier1/keyvalues.h"

// client.dll:0x293160 / server.dll:0x3d7080 (76 B)
void CGameConfiguration::ReleaseBaseKeyValues() {
    delete m_pBaseKeyValues;
    m_pBaseKeyValues = nullptr;
}
