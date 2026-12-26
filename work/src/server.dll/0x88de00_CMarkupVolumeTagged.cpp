// src: RTTI (.?AVCMarkupVolumeTagged@@ in server.dll, COL off=0x0);
//      schema (work/schemas/server.dll.json: CMarkupVolumeTagged 0x678 [5 fields]);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CMarkupVolumeTagged::UpdateOnRemove (server.dll:0x88de00, 30 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_markup_volume_tagged.h"

// server.dll:0x88de00 (30 B)
void CMarkupVolumeTagged::UpdateOnRemove() {
    MarkupVolumeTaggedDetail::UnregisterMarkupVolume(this, this);
    MarkupVolumeTaggedDetail::BaseEntityUpdateOnRemove(this);
}
