// src: str "Breakable.MatGlass", "Breakable.MatWood", "Breakable.MatMetal", "Breakable.MatConcrete", "Breakable.Computer";
//      public Source SDK 2013 game/server/func_break.cpp CBreakable::DamageSound
#include "source2/server_breakable.h"
#include "source2/vstdlib_random.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/server_broadcast_recipient_filter.h"
#include "source2/server_sound_event_params.h"

// src: public Source SDK game/shared/shareddefs.h (func_breakable materials); the jump table server.dll:0x841fa0 has nine entries
enum Materials {
    matGlass = 0,
    matWood,
    matMetal,
    matFlesh,
    matCinderBlock,
    matCeilingTile,
    matComputer,
    matUnbreakableGlass,
    matRocks,
};

// Link-time build: the object build removes three stores (the resets of the value object on destruction, server.dll:0x841ef0); the shipped code
// keeps them, as does a link in which the addresses of the globals read here are taken.
// server.dll:0x841c80 (836 B)
void CBreakable::DamageSound()
{
    const char* pszSoundName = nullptr;
    int nMaterial = m_Material;
    float flVolume = random->RandomFloat(0.75f, 1.0f);

    if (nMaterial == matComputer && random->RandomInt(0, 1))
        nMaterial = matMetal;

    switch (nMaterial) {
        case matGlass:
        case matUnbreakableGlass:
            pszSoundName = "Breakable.MatGlass";
            break;
        case matWood:
            pszSoundName = "Breakable.MatWood";
            break;
        case matMetal:
            pszSoundName = "Breakable.MatMetal";
            break;
        case matRocks:
        case matCinderBlock:
            pszSoundName = "Breakable.MatConcrete";
            break;
        case matComputer:
            pszSoundName = "Breakable.Computer";
            break;
        default:
            break;
    }

    if (pszSoundName) {
        uint32_t nSoundEventHash = ServerSoundOpSystem()->LookupSoundEventHash(pszSoundName);
        if (ServerSoundOpSystem()->IsValidSoundEventHash(nSoundEventHash)) {
            CPASFilter filter(GetSoundEmissionOrigin());
            CEntityIndex nEntity = GetEntityIndex();
            SndOpEventGuid_t guid = g_pSoundOpGameSystem->StartSoundEventByHash(filter, nSoundEventHash, nEntity.Get());
            if (flVolume < 1.0f)
                g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "volume_atten", SoundEventFieldValue_t(flVolume), 0, false);
        }
    }
}

// The definitions of the globals the function reads, as in the shipped module (their addresses are taken there).
// Check of the table: python work/scripts/check_interface_regs.py
#include "include/interface_regs_server.h"
#include "source2/sound_op_game_system_factory.h"
