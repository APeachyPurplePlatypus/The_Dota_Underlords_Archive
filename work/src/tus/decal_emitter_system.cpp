// src: RTTI (.?AVCDecalEmitterSystem@@);
//      disasm server.dll:0x816c40 (20 B) / 0x817280 (89 B), client.dll:0x8454f0 / 0x845bd0.
// Canonical recipe: area=unattributed (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/decal_emitter_system.h"

// src: server.dll:0x11f8618, client.dll:0x10bde08. Its exit function (server.dll:0xc427e0, client.dll:0xc7f840) and the class's implicit destructor (server.dll:0x816a00,
//      client.dll:0x8452b0) follow from the members. Its constructor (server.dll:0x6a970) enters it in the list of the
//      automatic game systems under the name "DecalEmitterSystem"; CAutoGameSystem does not have that constructor yet.
static CDecalEmitterSystem g_DecalEmitterSystem;

bool CDecalEmitterSystem::Init() {
    LoadDecalsFromScript();
    return true;
}

void CDecalEmitterSystem::Shutdown() {
    m_DecalFileNames.RemoveAll();
    m_Decals.RemoveAll();
    m_AllDecals.Purge();
}
