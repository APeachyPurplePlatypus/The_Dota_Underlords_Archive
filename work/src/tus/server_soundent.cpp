// The sound list of the server and ai_sound, with the two functions they need from other files.
// src: public Source SDK game/server/soundent.cpp (InsertSound, IAllocSound, FindOrAllocateSound, FreeSound, OnRestore, the inputs of
//      CAISound), props.cpp (CBreakableProp::Ignite), debugoverlay_shared.cpp (NDebugOverlay::Sphere); str "Could not AllocSound() for
//      InsertSound() (Game DLL)\n", "Attempted to free unknown sound %d!\n"; schema CSoundEnt, CSound, CAISound; data description 0x955e70.
//
// Recorded from this link (server_soundent.group.json):
//      0x9562f0 CAISound::InputInsertSound (355 B), 0x9566f0 CAISound::InputStopAISound (338 B), 0x709790 CBreakableProp::Ignite (392 B).
// Real neighbours without a row from this link, each with its cause:
//      0x955770 CSoundEnt::InsertSound (1,064 B) and 0x8158f0 NDebugOverlay::Sphere (1,452 B): the link removes arguments of Sphere that are
//          the same in all its callers here; the shipped code passes them all. Both wait for a real caller of Sphere with g not 0.
//      0x956460 CAISound::InputEmitAISound (651 B): the shipped code reads the duration before it stores volume and place.
//      0x9540f0 CSoundEnt::OnRestore (51 B): recorded as a plain object. It is here because it writes g_pSoundEnt.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <float.h>
#include <math.h>

#include "source2/server_soundent.h"
#include "source2/client_entities.h"
#include "source2/entity_handle_parts.h"
#include "source2/entity_io.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_curtime.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_entity_name_search.h"

__declspec(dllimport) void DevMsg(const char* pMsg, ...); // src: imp:tier0.dll!?DevMsg@@YAXPEBDZZ
__declspec(dllimport) void DevWarning(const char* pMsg, ...); // src: imp:tier0.dll!?DevWarning@@YAXPEBDZZ
extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // src: imp:tier0.dll!Msg
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // src: imp:tier0.dll!Warning

static CSoundEnt* g_pSoundEnt = nullptr; // server.dll:0x12ba960; static in the public soundent.cpp

extern ConVar developer;        // src: server.dll:0x127dff0
extern ConVar displaysoundlist; // src: server.dll:0x12823c0; public Source SDK soundent.cpp

namespace NDebugOverlay { // public Source SDK debugoverlay_shared.h
void Sphere(const Vector& center, float radius, int r, int g, int b, bool noDepthTest, float flDuration); // src: server.dll:0x8158f0
}

// guess: name. The test against FLT_MAX with both stores is expanded in server.dll:0x955770 (InsertSound, from 0x955851) and
// at 0x956641 (InputEmitAISound); both are neighbours here, no recorded function uses it.
inline void CSound::SetDuration(float flDuration)
{
    if (flDuration != FLT_MAX) {
        m_flExpireTime = CurTime() + flDuration;
        m_bNoExpirationTime = false;
    } else {
        m_flExpireTime = SOUND_NEVER_EXPIRE;
        m_bNoExpirationTime = true;
    }
}

// src: public Source SDK variant_t.h variant_t::Int
static inline int VariantInt(const CVariant& value)
{
    if (value.m_type == FIELD_FLOAT32)
        return (int)value.m_flValue;
    if (value.m_type == FIELD_FLOAT64)
        return (int)value.m_dValue;
    return value.m_nValue;
}

//=========================================================
// CSoundEnt - AllocSound - moves a sound from the Free list to the
// Active list returns the index of the alloc'd sound
//=========================================================
inline int CSoundEnt::IAllocSound()
{
    int iNewSound;

    if (m_iFreeSound == SOUNDLIST_EMPTY) {
        // no free sound!
        if (developer.GetInt() >= 2)
            Msg("Free Sound List is full!\n");

        return SOUNDLIST_EMPTY;
    }

    // there is at least one sound available, so move it to the
    // Active sound list, and return its SoundPool index.

    iNewSound = m_iFreeSound; // copy the index of the next free sound

    m_iFreeSound = m_SoundPool[m_iFreeSound].m_iNext; // move the index down into the free list.

    m_SoundPool[iNewSound].m_iNext = m_iActiveSound; // point the new sound at the top of the active list.

    m_iActiveSound = iNewSound; // now make the new sound the top of the active list. You're done.

    return iNewSound;
}

// src: public Source SDK soundent.cpp CSoundEnt::FindOrAllocateSound
inline int CSoundEnt::FindOrAllocateSound(CBaseEntity* pOwner, int soundChannelIndex)
{
    int iSound = m_iActiveSound;

    while (iSound != SOUNDLIST_EMPTY) {
        CSound& sound = m_SoundPool[iSound];

        if (sound.m_ownerChannelIndex == soundChannelIndex && EntityInstanceFromHandle(g_pEntityList, sound.m_hOwner) == pOwner) {
            return iSound;
        }

        iSound = sound.m_iNext;
    }

    return IAllocSound();
}

//=========================================================
// CSoundEnt - InsertSound - Allocates a free sound and fills
// it with sound info.
//=========================================================
// server.dll:0x955770 (1,064 B)
int CSoundEnt::InsertSound(int iType, const Vector& vecOrigin, int iVolume, float flDuration, CBaseEntity* pOwner, int soundChannelIndex,
                           CBaseEntity* pSoundTarget)
{
    int iThisSound;

    if (!g_pSoundEnt) {
        // no sound ent!
        return SOUNDLIST_EMPTY;
    }

    if (soundChannelIndex == SOUNDENT_CHANNEL_UNSPECIFIED) {
        // No channel is specified. Allocate a sound from the free list.
        iThisSound = g_pSoundEnt->IAllocSound();
    } else {
        // If this entity has already got a sound in the soundlist that's on this
        // channel, update that sound. Otherwise add a new one.
        iThisSound = g_pSoundEnt->FindOrAllocateSound(pOwner, soundChannelIndex);
    }

    if (iThisSound == SOUNDLIST_EMPTY) {
        DevMsg("Could not AllocSound() for InsertSound() (Game DLL)\n");
        return SOUNDLIST_EMPTY;
    }

    CSound* pSound;

    pSound = &g_pSoundEnt->m_SoundPool[iThisSound];

    pSound->SetSoundOrigin(vecOrigin);
    pSound->m_iType = iType;
    pSound->m_iVolume = iVolume;
    pSound->m_flOcclusionScale = 0.5;

    pSound->SetDuration(flDuration);

    SetHandlePartsFromEntity(pSound->m_hOwner, pOwner);
    SetHandlePartsFromEntity(pSound->m_hTarget, pSoundTarget);
    pSound->m_ownerChannelIndex = soundChannelIndex;

    // Keep track of whether this sound had an owner when it was made. If the sound has a long duration,
    // the owner could disappear by the time someone hears this sound, so we have to look at this boolean
    // and throw out sounds who have a NULL owner but this field set to true. (sjb) 12/2/2005
    if (pOwner) {
        pSound->m_bHasOwner = true;
    } else {
        pSound->m_bHasOwner = false;
    }

    if (displaysoundlist.GetInt() == 1) {
        Msg("  Added Sound! Type:%d  Duration:%f (Time:%f)\n", pSound->SoundType(), flDuration, CurTime());
    }
    if (displaysoundlist.GetInt() == 2 && (iType & SOUND_DANGER)) {
        Msg("  Added Danger Sound! Duration:%f (Time:%f)\n", flDuration, CurTime());
        NDebugOverlay::Sphere(vecOrigin, iVolume, 255, 0, 0, false, flDuration);
    }

    return iThisSound;
}

// server.dll:0x9562f0 (355 B)
void CAISound::InputInsertSound(inputdata_t& inputdata)
{
    int iVolume;

    iVolume = VariantInt(inputdata.value);

    Vector vecLocation = m_pGameSceneNode->GetAbsOrigin();

    if (m_iszProxyEntityName.m_pString) {
        CBaseEntity* pProxy = FindEntityByName(nullptr, m_iszProxyEntityName, this, static_cast<CBaseEntity*>(inputdata.pActivator), static_cast<CBaseEntity*>(inputdata.pCaller));

        if (pProxy) {
            vecLocation = pProxy->m_pGameSceneNode->GetAbsOrigin();
        } else {
            DevWarning("Warning- ai_sound cannot find proxy entity named '%s'. Using self.\n", m_iszProxyEntityName.String());
        }
    }

    g_pSoundEnt->InsertSound(m_iSoundType, vecLocation, iVolume, m_flDuration, this);
}

// guess: name. The same walk over the active list is expanded in two functions: server.dll:0x956581 (InputEmitAISound) and
// 0x956740 (InputStopAISound)
inline int CSoundEnt::FindSoundOfOwner(CBaseEntity* pOwner)
{
    int iSound = m_iActiveSound;

    while (iSound != SOUNDLIST_EMPTY) {
        CSound& sound = m_SoundPool[iSound];

        if (EntityInstanceFromHandle(g_pEntityList, sound.m_hOwner) == pOwner) {
            return iSound;
        }

        iSound = sound.m_iNext;
    }

    return SOUNDLIST_EMPTY;
}

// server.dll:0x956460 (651 B)
void CAISound::InputEmitAISound(inputdata_t& inputdata)
{
    Vector vecLocation = m_pGameSceneNode->GetAbsOrigin();

    if (m_iszProxyEntityName.m_pString) {
        CBaseEntity* pProxy = FindEntityByName(nullptr, m_iszProxyEntityName, this, static_cast<CBaseEntity*>(inputdata.pActivator), static_cast<CBaseEntity*>(inputdata.pCaller));

        if (pProxy) {
            vecLocation = pProxy->m_pGameSceneNode->GetAbsOrigin();
        } else {
            DevWarning("Warning- ai_sound cannot find proxy entity named '%s'. Using self.\n", m_iszProxyEntityName.String());
        }
    }

    if (m_iSoundIndex == SOUNDLIST_EMPTY || g_pSoundEnt->FindSoundOfOwner(this) != m_iSoundIndex) {
        m_iSoundIndex = g_pSoundEnt->InsertSound(m_iSoundType | m_iSoundContext, vecLocation, m_iVolume, m_flDuration, this);
    } else {
        CSound* pSound = &g_pSoundEnt->m_SoundPool[m_iSoundIndex];
        pSound->m_iVolume = m_iVolume;
        pSound->SetSoundOrigin(vecLocation);
        pSound->SetDuration(m_flDuration);
    }
}

//=========================================================
// CSoundEnt - FreeSound - clears the passed active sound and
// moves it to the top of the free list. TAKE CARE to only
// call this function for sounds in the Active list!!
//=========================================================
inline void CSoundEnt::FreeSound(int iSound, int iPrevious)
{
    if (iPrevious != SOUNDLIST_EMPTY) {
        // iSound is not the head of the active list, so
        // must fix the index for the Previous sound
        g_pSoundEnt->m_SoundPool[iPrevious].m_iNext = g_pSoundEnt->m_SoundPool[iSound].m_iNext;
    } else {
        // the sound we're freeing IS the head of the active list.
        g_pSoundEnt->m_iActiveSound = g_pSoundEnt->m_SoundPool[iSound].m_iNext;
    }

    // make iSound the head of the Free list.
    g_pSoundEnt->m_SoundPool[iSound].m_iNext = g_pSoundEnt->m_iFreeSound;
    g_pSoundEnt->m_iFreeSound = iSound;
}

// server.dll:0x9566f0 (338 B)
void CAISound::InputStopAISound(inputdata_t& inputdata)
{
    if (m_iSoundIndex == SOUNDLIST_EMPTY) {
        return;
    }

    int iSound = g_pSoundEnt->FindSoundOfOwner(this);
    if (iSound != m_iSoundIndex || iSound == SOUNDLIST_EMPTY) {
        return;
    }

    int iPrevious = SOUNDLIST_EMPTY;
    int iActive = g_pSoundEnt->m_iActiveSound;
    while (iActive != SOUNDLIST_EMPTY) {
        if (iActive == iSound) {
            g_pSoundEnt->FreeSound(iSound, iPrevious);
            return;
        }

        iPrevious = iActive;
        iActive = g_pSoundEnt->m_SoundPool[iActive].m_iNext;
    }

    Warning("Attempted to free unknown sound %d!\n", iSound);
}

// server.dll:0x9540f0 (recorded as a plain object)
void CSoundEnt::OnRestore()
{
    CPointEntity::OnRestore();

    // Make sure the singleton points to the restored version of this.
    if (g_pSoundEnt) {
        FUN_00b2b7e0(g_pGameEntitySystem, g_pSoundEnt);
    }
    g_pSoundEnt = this;
}

// ---- props.cpp ----
enum { FL_ONFIRE = 1 << 27 };                                                       // public Source SDK const.h, one bit lower here
enum { EF_DIMLIGHT = 0x004 };                                                       // public Source SDK const.h
enum { PROPINTER_FIRE_FLAMMABLE = 12 };                                             // public Source SDK props_shared.h, the value from 0x7097b9
enum { SOUNDENT_CHANNEL_REPEATED_DANGER = 2 }; // public Source SDK soundent.h


// src: public Source SDK baseentity.h
static inline bool IsOnFire(const CBaseEntity* pEntity) { return (pEntity->m_fFlags & FL_ONFIRE) != 0; }

inline void CBaseAnimating::Ignite(float flFlameLifetime, bool bNPCOnly, float flSize, bool bCalledByLevelDesigner)
{
    if (IsOnFire(this)) {
        return;
    }

    // Right now this prevents stuff we don't want to catch on fire from catching on fire
    if (bNPCOnly && !m_bIsNPC) {
        return;
    }

    m_OnIgnite.FireOutput(this, this);
}

// server.dll:0x709790 (392 B)
void CBreakableProp::Ignite(float flFlameLifetime, bool bNPCOnly, float flSize, bool bCalledByLevelDesigner)
{
    if (IsOnFire(this)) {
        return;
    }

    if (!HasInteraction(PROPINTER_FIRE_FLAMMABLE)) {
        return;
    }

    CBaseAnimating::Ignite(flFlameLifetime, bNPCOnly, flSize, bCalledByLevelDesigner);

    if (g_pGameRules->ShouldBurningPropsEmitLight()) {
        AddEffects(EntitySystemInstance(EntitySystemHandle(m_hEffectEntity)), EF_DIMLIGHT);
    }

    // Frighten AIs, just in case this is an exploding thing
    CSoundEnt::InsertSound(SOUND_DANGER, m_pGameSceneNode->GetAbsOrigin(), 128, 1.0f, this, SOUNDENT_CHANNEL_REPEATED_DANGER);
}

// ---- debugoverlay_shared.cpp (public Source SDK game/shared/debugoverlay_shared.cpp) ----
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace NDebugOverlay {

// name, parameters and the last call: public Source SDK debugoverlay_shared.cpp NDebugOverlay::Line. The public body first
// drops lines that are far from or behind the local player; the shipped Sphere (server.dll:0x8158f0) has no such test.
inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, float duration)
{
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, duration);
    }
}

// server.dll:0x8158f0 (1,452 B)
void Sphere(const Vector& center, float radius, int r, int g, int b, bool noDepthTest, float flDuration)
{
    Vector edge, lastEdge;

    float axisSize = radius;
    Line(center + Vector(0, 0, -axisSize), center + Vector(0, 0, axisSize), r, g, b, noDepthTest, flDuration);
    Line(center + Vector(0, -axisSize, 0), center + Vector(0, axisSize, 0), r, g, b, noDepthTest, flDuration);
    Line(center + Vector(-axisSize, 0, 0), center + Vector(axisSize, 0, 0), r, g, b, noDepthTest, flDuration);

    lastEdge = Vector(radius + center.x, center.y, center.z);
    float angle;
    for (angle = 0.0f; angle <= 360.0f; angle += 22.5f) {
        edge.x = radius * cosf(angle / 180.0f * M_PI) + center.x;
        edge.y = center.y;
        edge.z = radius * sinf(angle / 180.0f * M_PI) + center.z;

        Line(edge, lastEdge, r, g, b, noDepthTest, flDuration);

        lastEdge = edge;
    }

    lastEdge = Vector(center.x, radius + center.y, center.z);
    for (angle = 0.0f; angle <= 360.0f; angle += 22.5f) {
        edge.x = center.x;
        edge.y = radius * cosf(angle / 180.0f * M_PI) + center.y;
        edge.z = radius * sinf(angle / 180.0f * M_PI) + center.z;

        Line(edge, lastEdge, r, g, b, noDepthTest, flDuration);

        lastEdge = edge;
    }

    lastEdge = Vector(center.x, radius + center.y, center.z);
    for (angle = 0.0f; angle <= 360.0f; angle += 22.5f) {
        edge.x = radius * cosf(angle / 180.0f * M_PI) + center.x;
        edge.y = radius * sinf(angle / 180.0f * M_PI) + center.y;
        edge.z = center.z;

        Line(edge, lastEdge, r, g, b, noDepthTest, flDuration);

        lastEdge = edge;
    }
}

}
