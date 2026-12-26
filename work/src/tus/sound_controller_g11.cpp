// src: RTTI (.?AVCSoundControllerImp@@, .?AVCSoundPatch@@ in server.dll & client.dll);
//      disasm server.dll:0x9599c0 (PlaySoundAtOrigin, 30 B, exact-refs),
//             server.dll:0x958b90 / client.dll:0x89a4a0 (CommandAdd, 164 B / 3ch x 2 = 6 open rows).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/sound_controller_g11.h"

void CSoundControllerImp::PlaySoundAtOrigin(void* a1, void* a2, const SoundVec3_t& origin) {
    uint64_t xy;
    uint32_t z;
    memcpy(&xy, &origin, sizeof(xy));
    memcpy(&z, &origin.z, sizeof(z));
    PlaySoundDirect(a1, a2, xy, z);
}

void CSoundControllerImp::CommandAdd(CSoundPatch* pPatch, float flDelay, int32_t nCmd, float flParam1, float flParam2) {
    if (!pPatch) {
        return;
    }
    void* pMem = g_SoundEnvelopePool.Alloc();
    CSoundEnvelopeCmd* pCmd = pMem
        ? ::new (pMem) CSoundEnvelopeCmd(
            pPatch,
            static_cast<ISoundTimeSource*>(&g_SoundTimeSource)->GetCurrentTime() + flDelay,
            nCmd,
            flParam1,
            flParam2)
        : nullptr;
    AddEnvelopeCmd(pCmd);
}
