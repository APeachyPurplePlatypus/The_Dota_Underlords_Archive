// client.dll modellib sequence queries (public SDK animation.cpp forms on the Source 2 sequence interface).
// src: str "Bad sequence in GetSequenceActivityName() for model '%s'!\n" @ client.dll:0xcbd168,
//      str "Unknown" @ client.dll:0xd02b90; public SDK animation.cpp GetSequenceName / GetSequenceActivityName.
// The sequence argument is the 4-byte HSequence class passed by value (source2/studio_sequence.h).
#include "source2/navlib_p20.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg

// src: client.dll:0xaeffd0 (75 B)
// guess: name. Returns the event count of the sequence (ISequence slot 17), 0 for a bad model or handle.
int GetSequenceNumEvents(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence))
        return 0;
    return pstudiohdr->pSeqdesc(iSequence)->GetNumEvents();
}

// src: client.dll:0xaf0380 (103 B), public SDK animation.cpp GetSequenceActivityName
const char* GetSequenceActivityName(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence)) {
        if (pstudiohdr)
            Msg("Bad sequence in GetSequenceActivityName() for model '%s'!\n", pstudiohdr->pszName());
        return "Unknown";
    }
    return pstudiohdr->pSeqdesc(iSequence)->GetActivityName(0);
}

// src: client.dll:0xaf03f0 (77 B), public SDK animation.cpp GetSequenceName
const char* GetSequenceName(CStudioHdr* pstudiohdr, HSequence iSequence)
{
    if (!pstudiohdr || !pstudiohdr->IsValidSequence(iSequence))
        return "Unknown";
    return pstudiohdr->pSeqdesc(iSequence)->GetName();
}
