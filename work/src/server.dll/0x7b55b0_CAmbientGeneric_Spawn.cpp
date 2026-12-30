// src: RTTI (.?AVCAmbientGeneric@@ slot 7, server.dll:0x7b55b0, 2287 B);
//      public Source SDK game/server/sound.cpp CAmbientGeneric::Spawn;
//      str "Warning! Can't specify mins/maxs for point entities! (%s)\n",
//          "Empty %s (%s) at %.2f, %.2f, %.2f\n";
//      globals: g_NullEntityKeyValue (0x12be988), g_pSoundSystem (0x1254430),
//               snd_foliage_db_loss (0x127e4a0), g_pGameEntitySystem (0x12538a0).
#define GAME_DLL
#include <math.h>
#include <string.h>
#include "source2/server_entities.h"
#include "source2/server_entity_key_values.h"
#include "source2/server_entity_motion.h"
#include "source2/server_entity_think.h"
#include "source2/interfaces/isoundsystem.h"

extern "C" {
__declspec(dllimport) void Warning(const char* pszFmt, ...); // src: imp:tier0.dll!Warning
}

extern bool EntityKeyValueToInt(const CEntityKeyValues::KeyValueInfo_t* pValue, int32_t* pOut); // src: server.dll:0x22dc00
extern void Server_EntityKVRemoveKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                 // src: server.dll:0xb38390
extern const char* EntityIdentityGetDebugName(CEntityIdentity* pIdentity);                      // src: server.dll:0xb155d0
extern ConVar snd_foliage_db_loss;                                                              // src: server.dll:0x127e4a0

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

static inline int32_t GetEntityKeyValueInt(const CEntityKeyValues* pKV, uint32_t nKeyHash, int32_t nDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(const_cast<CEntityKeyValues*>(pKV), nKeyHash);
    int32_t nResult = nDefault;
    EntityKeyValueToInt(&value, &nResult);
    return nResult;
}

// server.dll:0x7b55b0 (2287 B)
void CAmbientGeneric::Spawn(const CEntityKeyValues* pKeyValues) {
    if (pKeyValues->HasKey(0xb20e433du)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_EntityKVRemoveKey(const_cast<CEntityKeyValues*>(pKeyValues), 0xb20e433du);
    }
    if (pKeyValues->HasKey(0x158de25fu)) {
        const char* pszName = m_pEntity->m_designerName;
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszName ? pszName : "");
        Server_EntityKVRemoveKey(const_cast<CEntityKeyValues*>(pKeyValues), 0x158de25fu);
    }
    CBaseEntity::Spawn(pKeyValues);

    dynpitchvol_t& dpv = *reinterpret_cast<dynpitchvol_t*>(m_dpv);

    if (dpv.pitchrun > 255) {
        dpv.pitchrun = 255;
    } else if (dpv.pitchrun < 0) {
        dpv.pitchrun = 0;
    }

    if (dpv.pitchstart > 255) {
        dpv.pitchstart = 255;
    } else if (dpv.pitchstart < 0) {
        dpv.pitchstart = 0;
    }

    if (dpv.spinup > 100) {
        dpv.spinup = 100;
    } else if (dpv.spinup < 0) {
        dpv.spinup = 0;
    }
    if (dpv.spinup > 0) {
        dpv.spinup = (101 - dpv.spinup) * 64;
    }
    dpv.spinupsav = dpv.spinup;

    if (dpv.spindown > 100) {
        dpv.spindown = 100;
    } else if (dpv.spindown < 0) {
        dpv.spindown = 0;
    }
    if (dpv.spindown > 0) {
        dpv.spindown = (101 - dpv.spindown) * 64;
    }
    dpv.spindownsav = dpv.spindown;

    if (dpv.volstart > 10) {
        dpv.volstart = 10;
    } else if (dpv.volstart < 0) {
        dpv.volstart = 0;
    }
    dpv.volstart *= 10;

    if (pKeyValues->HasKey(0xd46cd1b2u)) {
        dpv.fadein = GetEntityKeyValueInt(pKeyValues, 0xd46cd1b2u, 0);
        if (dpv.fadein > 100) {
            dpv.fadein = 100;
        } else if (dpv.fadein < 0) {
            dpv.fadein = 0;
        }
        if (dpv.fadein > 0) {
            dpv.fadein = (101 - dpv.fadein) * 64;
        }
        dpv.fadeinsav = dpv.fadein;
    } else if (pKeyValues->HasKey(0x887596beu)) {
        dpv.fadein = GetEntityKeyValueInt(pKeyValues, 0x887596beu, 0);
        if (dpv.fadein > 100) {
            dpv.fadein = 100;
        } else if (dpv.fadein < 0) {
            dpv.fadein = 0;
        }
        if (dpv.fadein > 0) {
            dpv.fadein = (100 << 8) / (dpv.fadein * 5);
        }
        dpv.fadeinsav = dpv.fadein;
    }

    if (pKeyValues->HasKey(0x276085fbu)) {
        dpv.fadeout = GetEntityKeyValueInt(pKeyValues, 0x276085fbu, 0);
        if (dpv.fadeout > 100) {
            dpv.fadeout = 100;
        } else if (dpv.fadeout < 0) {
            dpv.fadeout = 0;
        }
        if (dpv.fadeout > 0) {
            dpv.fadeout = (101 - dpv.fadeout) * 64;
        }
        dpv.fadeoutsav = dpv.fadeout;
    } else if (pKeyValues->HasKey(0x106ab364u)) {
        dpv.fadeout = GetEntityKeyValueInt(pKeyValues, 0x106ab364u, 0);
        if (dpv.fadeout > 100) {
            dpv.fadeout = 100;
        } else if (dpv.fadeout < 0) {
            dpv.fadeout = 0;
        }
        if (dpv.fadeout > 0) {
            dpv.fadeout = (100 << 8) / (dpv.fadeout * 5);
        }
        dpv.fadeoutsav = dpv.fadeout;
    }

    if (dpv.lfotype > 4) {
        dpv.lfotype = 2;
    }

    if (dpv.lforate > 1000) {
        dpv.lforate = 1000;
    } else if (dpv.lforate < 0) {
        dpv.lforate = 0;
    }
    dpv.lforate *= 256;

    if (dpv.lfomodpitch > 100) {
        dpv.lfomodpitch = 100;
    } else if (dpv.lfomodpitch < 0) {
        dpv.lfomodpitch = 0;
    }

    if (dpv.lfomodvol > 100) {
        dpv.lfomodvol = 100;
    } else if (dpv.lfomodvol < 0) {
        dpv.lfomodvol = 0;
    }

    if (dpv.cspinup > 100) {
        dpv.cspinup = 100;
    } else if (dpv.cspinup < 0) {
        dpv.cspinup = 0;
    }

    int32_t nSoundLevel = 0;
    if (m_radius > 0.0f && !(m_spawnflags & 1)) {
        nSoundLevel = static_cast<int>(40.0f + static_cast<float>(20.0 * log10(m_radius / 36.0f)));
    }
    m_iSoundLevel = nSoundLevel;

    if (m_iSoundLevel == 0 || m_radius == 0.0f) {
        m_flMaxRadius = -1.0f;
    } else if (g_pSoundSystem->GetDistGainFromSoundLevel(m_iSoundLevel, m_radius, snd_foliage_db_loss.GetFloat()) <= 0.00101) {
        m_flMaxRadius = m_radius;
    } else {
        float flMinDist = m_radius;
        float flMaxDist = flMinDist * 2.0f;
        bool bExceeded = false;
        while (g_pSoundSystem->GetDistGainFromSoundLevel(m_iSoundLevel, flMaxDist, snd_foliage_db_loss.GetFloat()) > 0.00101) {
            if (flMaxDist > 100000.0f) {
                bExceeded = true;
                break;
            }
            flMinDist = flMaxDist;
            flMaxDist *= 2.0f;
        }
        if (bExceeded) {
            m_flMaxRadius = -1.0f;
        } else {
            for (int i = 3; i >= 0; --i) {
                float flMid = (flMinDist + flMaxDist) * 0.5f;
                if (g_pSoundSystem->GetDistGainFromSoundLevel(m_iSoundLevel, flMid, snd_foliage_db_loss.GetFloat()) <= 0.00101) {
                    flMaxDist = flMid;
                } else {
                    flMinDist = flMid;
                }
            }
            m_flMaxRadius = flMaxDist;
        }
    }

    const char* pszSound = m_iszSound.m_pString;
    if (!pszSound || static_cast<int>(strlen(pszSound)) < 1) {
        const Vector& vecOriginZ = m_pGameSceneNode->GetAbsOrigin();
        const Vector& vecOriginY = m_pGameSceneNode->GetAbsOrigin();
        const Vector& vecOriginX = m_pGameSceneNode->GetAbsOrigin();
        const char* pszDebugName = EntityIdentityGetDebugName(m_pEntity);
        const char* pszClassname = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning(
            "Empty %s (%s) at %.2f, %.2f, %.2f\n",
            pszClassname,
            pszDebugName,
            vecOriginX.x,
            vecOriginY.y,
            vecOriginZ.z);
        Server_RemoveEntity(g_pGameEntitySystem, this);
        return;
    }

    EntitySetMoveType(this, 0, 0);
    Entity_SetThink(this, static_cast<BASEPTR>(&CAmbientGeneric::RampThink), 0.0f, ThinkContextToken(), nullptr);
    Entity_SetNextThink(this, TICK_NEVER_THINK, ThinkContextToken());

    m_fActive = 0;
    if (m_spawnflags & 0x20) {
        m_fLooping = false;
    } else {
        m_fLooping = true;
    }
    m_hSoundSource = CBaseHandle();
    m_nSoundSourceEntIndex = -1;
    if (!(m_spawnflags & 0x10) && m_fLooping) {
        m_fActive = 1;
    }
    InitModulationParms();
}
