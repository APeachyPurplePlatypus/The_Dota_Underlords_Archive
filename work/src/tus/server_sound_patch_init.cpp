// src: str "CSoundPatch::Init called with NULL pEnt, playing from world instead\n"; public Source SDK 2013 game/shared/soundenvelope.cpp
#include "source2/entity_handle_parts.h"
#include "source2/mathlib_types.h"
#include "source2/server_sound_patch.h"

extern int LOG_SOUND_PATCH;                    // guess: name; src: server.dll:0x127ebec
class CGameEntitySystem : public CEntitySystem {};
extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0

// severity 2 (the shared LoggingSeverity_t has no name for it that fits; public Source 2 SDK: LS_WARNING). guess: name
static const LoggingSeverity_t SOUND_LOG_WARNING = static_cast<LoggingSeverity_t>(2);

// The sound system interface has a second base at +8. guess: names; only the called slot is known
class ISoundSystemHead {
public:
    virtual void ShSlot0() = 0;
};
class ISoundEventNames {
public:
    virtual void SnSlot0() = 0; virtual void SnSlot1() = 0; virtual void SnSlot2() = 0;
    virtual bool IsValidSoundEvent(const char* pszName) = 0; // slot 3 (+0x18)
};
class ISoundSystemWithNames : public ISoundSystemHead, public ISoundEventNames {};
extern ISoundSystemWithNames* g_pSoundSystem; // src: server.dll:0x1254440

class CBaseEntity : public CEntityInstance {};

inline void CSoundEnvelope::SetValue(float value) {
    if (m_target != value) {
        m_forceupdate = true;
    }
    m_current = m_target = value;
    m_rate = 0;
}

// server.dll:0x957020 (381 B)
// Link-time build: the object build puts the entity index at [rsp+0x20] and the pooled string at [rsp+0x28]; the shipped code has the
// string at [rsp+0x20] and the index in the home slot of the unread sixth argument, which both shipped callers leave out.
bool CSoundPatch::Init(IRecipientFilter* pFilter, CBaseEntity* pEnt, const char* pSoundName, const Vector* pSoundOrigin,
                       float /*flReserved*/) {
    if (!g_pSoundSystem->IsValidSoundEvent(pSoundName))
        return false;

    SetHandlePartsFromEntity(reinterpret_cast<CEntityHandle&>(m_hEnt), pEnt);
    if (pEnt) {
        CEntityIndex nIndex = pEnt->GetEntityIndex();
        m_soundEntityIndex = nIndex.Get();
    } else {
        static int s_nWarnings = 0;
        if (s_nWarnings < 1) {
            s_nWarnings++;
            if (LoggingSystem_IsChannelEnabled(LOG_SOUND_PATCH, SOUND_LOG_WARNING))
                LoggingSystem_Log(LOG_SOUND_PATCH, SOUND_LOG_WARNING, "CSoundPatch::Init called with NULL pEnt, playing from world instead\n");
        }
        m_soundEntityIndex = 0;
    }

    CUtlSymbolLarge iszSoundName = g_pGameEntitySystem->AllocPooledString(pSoundName);
    m_iszSoundScriptName = iszSoundName.m_pString;
    m_volume.SetValue(0);
    m_pitch.SetValue(0);
    m_isPlaying = false;
    m_bUpdatedSoundOrigin = false;
    m_shutdownTime = 0;
    m_flLastTime = 0;
    m_Filter.Init(pFilter);
    if (pSoundOrigin) {
        m_soundOrigin[0] = pSoundOrigin->x;
        m_soundOrigin[1] = pSoundOrigin->y;
        m_soundOrigin[2] = pSoundOrigin->z;
    }
    return true;
}
