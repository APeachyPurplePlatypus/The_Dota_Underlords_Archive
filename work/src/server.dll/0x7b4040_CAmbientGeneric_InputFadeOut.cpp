// src: str "CAmbientGeneric" + "InputFadeOut" (CAmbientGeneric datadesc server.dll:0x7b33f0);
//      public Source SDK game/server/sound.cpp CAmbientGeneric::InputFadeOut.
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/entity_io.h"
#include "source2/server_entity_think.h"

// src: public Source SDK game/server/sound.cpp dynpitchvol_t (100 B, embedded at CAmbientGeneric::m_dpv +0x44c)
struct dynpitchvol_t {
    int preset;      // +0x00
    int pitchrun;    // +0x04
    int pitchstart;  // +0x08
    int spinup;      // +0x0c
    int spindown;    // +0x10
    int volrun;      // +0x14
    int volstart;    // +0x18
    int fadein;      // +0x1c (+0x468)
    int fadeout;     // +0x20 (+0x46c)
    int lfotype;     // +0x24
    int lforate;     // +0x28
    int lfomodpitch; // +0x2c
    int lfomodvol;   // +0x30
    int cspinup;     // +0x34
    int cspincount;  // +0x38
    int pitch;       // +0x3c
    int spinupsav;   // +0x40
    int spindownsav; // +0x44
    int pitchfrac;   // +0x48
    int vol;         // +0x4c
    int fadeinsav;   // +0x50
    int fadeoutsav;  // +0x54
    int volfrac;     // +0x58
    int lfofrac;     // +0x5c
    int lfomult;     // +0x60
};
static_assert(sizeof(dynpitchvol_t) == 100, "dynpitchvol_t size");

inline float ServerCurTime() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

// server.dll:0x7b4040 (182 B)
void AmbientGeneric_InputFadeOut(CAmbientGeneric* pSelf, inputdata_t& inputdata) {
    dynpitchvol_t& dpv = *reinterpret_cast<dynpitchvol_t*>(pSelf->m_dpv);
    dpv.fadein = 0;
    dpv.fadeout = static_cast<int>(InputValueFloat(inputdata.value));
    if (dpv.fadeout > 100) {
        dpv.fadeout = 100;
    } else if (dpv.fadeout < 0) {
        dpv.fadeout = 0;
    }

    if (dpv.fadeout > 0) {
        dpv.fadeout = (100 << 8) / (dpv.fadeout * 5);
    }

    Entity_SetNextThink(pSelf, ServerCurTime() + 0.1f, ThinkContextToken());
}
