// src: RTTI (.?AVCSoundControllerImp@@, server.dll vtable 0xf7c1f8 CAutoGameSystem at +8 slot 32 -> 0x959a30;
//      client.dll twin 0x89b3f0); schema (CSoundPatch::m_isPlaying +0x54); public Source SDK 2013
//      game/shared/soundenvelope.cpp CSoundControllerImp::OnRestore.
// Canonical recipe: game/engine (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
#include "source2/server_sound_patch.h"

// server.dll:0x959a30 (73 B), client.dll:0x89b3f0 (73 B)
// CAutoGameSystem slot 32 (OnRestore): resume active sound patches after restore.
void CSoundControllerImp::v32() {
    CUtlVector<CSoundPatch*>& soundList = m_soundList;
    for (int i = soundList.Count() - 1; i >= 0; --i) {
        CSoundPatch* patch = soundList[i];
        if (patch && patch->m_isPlaying) {
            patch->ResumeSound();
        }
    }
}
