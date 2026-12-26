// src: RTTI (.?AVCFlexAnimationTrack@@, sizeof 0xc8); imp:tier0.dll!g_pMemAlloc;
//      disasm server.dll:0xb02de0 & client.dll:0xa37ca0 (236 B, 66 insns, 2-DLL twin = 472 B).
// Canonical recipe: area=engine (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/flex_animation_track.h"

CFlexAnimationTrack::CFlexAnimationTrack() = default;
