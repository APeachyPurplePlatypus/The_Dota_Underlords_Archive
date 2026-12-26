// server.dll modellib sequence queries (public SDK animation.cpp forms on the Source 2 sequence interface).
// src: str "Bad sequence in GetSequenceActivityName() for model '%s'!\n" @ server.dll:0xc788e0,
//      str "Unknown" @ server.dll:0xc8da90; public SDK animation.cpp GetSequenceName / GetSequenceActivityName.
// The sequence argument is the 4-byte HSequence class passed by value (source2/studio_sequence.h).
#include "source2/navlib_p20.h"
#include "source2/mathlib_types.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

// src: server.dll:0xba0ec0 (75 B)
// guess: name. Returns the event count of the sequence (ISequence slot 17), 0 for a bad model or handle.
int GetSequenceNumEvents(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence))
        return 0;
    return pstudiohdr->pSeqdesc(iSequence)->GetNumEvents();
}

// src: server.dll:0xba1270 (103 B), public SDK animation.cpp GetSequenceActivityName
const char* GetSequenceActivityName(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence)) {
        if (pstudiohdr)
            Msg("Bad sequence in GetSequenceActivityName() for model '%s'!\n", pstudiohdr->pszName());
        return "Unknown";
    }
    return pstudiohdr->pSeqdesc(iSequence)->GetActivityName(0);
}

// src: server.dll:0xba12e0 (134 B), public SDK animation.cpp GetSequenceLinearMotion
//      (`Studio_SeqMovement(pstudiohdr, iSequence, 0, 1.0, poseParameter, (*pVec), vecAngles)`; here the movement
//      query is slot 20 of the animation system's utility interface, server.dll:0x12542a8).
void GetSequenceLinearMotion(CStudioHdr* pstudiohdr, HSequence iSequence, const float poseParameter[], Vector* pVec)
{
    pVec->x = 0;
    pVec->y = 0;
    pVec->z = 0;
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence))
        return;
    QAngle vecAngles;
    g_pActivityList->SeqMovement(pstudiohdr, iSequence, 0, 1.0f, poseParameter, *pVec, vecAngles);
}

// src: server.dll:0xba1370 (77 B), public SDK animation.cpp GetSequenceName
const char* GetSequenceName(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence))
        return "Unknown";
    return pstudiohdr->pSeqdesc(iSequence)->GetName();
}
