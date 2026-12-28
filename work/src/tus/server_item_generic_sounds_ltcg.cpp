// Link group: the sounds of CItemGeneric. The sound system function 0x952180 does not receive its unused `this`, so its callers match only
// in a link with its body. 0x952180 is a neighbour: its real body, which does not match yet, without a row.
// src: public Source SDK baseentity.cpp CBaseEntity::StartTouch, SoundEmitterSystem.cpp CBaseEntity::EmitSound; schema member names
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entity_index_lookup.h"
#include "source2/server_item_generic.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_broadcast_recipient_filter.h"
#include "source2/server_sound_event_params.h"
#include "source2/server_emit_sound.h"
#include "source2/interfaces/ihostutils.h"
#include "source2/interfaces/idebugoverlay.h"
#include "source2/tier0/vprof.h"
#include "source2/server_entity_handle_lookup.h"

// public Source SDK soundflags.h
enum { SOUND_FROM_WORLD = 0 };
const float VOL_NORM = 1.0f;

extern ConVar snd_new_visualize; // src: server.dll:0x128ccc0

bool Server_ItemGenericIsTriggeredBy(CItemGeneric* pItem, CBaseEntity* pOther); // src: server.dll:0x871520; guess: name
void Server_ItemGenericUpdateGlow(CItemGeneric* pItem);                         // src: server.dll:0x871ed0; guess: name

// server.dll:0x952180 (1369 B): a neighbour, it does not match yet (1356 B). The shipped code gives each of the three parameter values a
// stack slot of its own and keeps the stores of their destructors; ours shares one slot.
SndOpEventGuid_t CSoundEmitterSystem::EmitSound(IRecipientFilter& filter, CEntityIndex iEntIndex, const EmitSound_t& ep) {
    SndOpEventGuid_t guid(0, -1);
    if (!ep.m_nSoundEventGuid) {
        guid = g_pSoundOpGameSystem->StartSoundEvent(filter, ep.m_pSoundName, iEntIndex.Get(), ep.m_flSoundTime);
    } else {
        guid.m_nGuid = ep.m_nSoundEventGuid;
    }

    const Vector* pOrigin = ep.m_pOrigin;
    Vector vecOrigin;
    if (!pOrigin) {
        CBaseEntity* pEntity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, iEntIndex);
        if (pEntity) {
            vecOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();
            pOrigin = &vecOrigin;
        }
    }
    if (pOrigin) {
        g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "position", SoundEventFieldValue_t(*pOrigin));
        if (snd_new_visualize.GetInt()) {
            g_pDebugOverlay->AddTextOverlay(*pOrigin, 0.1f, "%s", ep.m_pSoundName);
        }
    }

    if (ep.m_nGender && g_pSoundOpSystem->HasSoundEventPublicField(ep.m_pSoundName, "gender")) {
        uint16_t nGender = g_pHostUtils->MapGenderToToken(ep.m_nGender);
        if (nGender != 0xffff) {
            g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "gender", SoundEventFieldValue_t(nGender));
        }
    }

    if (ep.m_flVolume != 1.0f) {
        g_pSoundOpGameSystem->SetSoundEventParam(filter, guid, "volume_atten", SoundEventFieldValue_t(ep.m_flVolume));
    }
    return guid;
}

// src: public Source SDK SoundEmitterSystem.cpp CBaseEntity::EmitSound(filter, iEntIndex, params)
inline SndOpEventGuid_t EmitSoundFromEntity(IRecipientFilter& filter, CEntityIndex iEntIndex, const EmitSound_t& params) {
    VPROF_BUDGET("CBaseEntity::EmitSound", "Sound");
    return g_SoundEmitterSystem.EmitSound(filter, iEntIndex, params);
}

// src: public Source SDK SoundEmitterSystem.cpp CBaseEntity::EmitSound(filter, iEntIndex, soundname)
inline SndOpEventGuid_t EmitSoundByName(IRecipientFilter& filter, CEntityIndex iEntIndex, const char* soundname) {
    EmitSound_t params;
    params.m_pSoundName = soundname;
    params.m_pOrigin = nullptr;
    return EmitSoundFromEntity(filter, iEntIndex, params);
}

// src: the overload with volume and origin; the volume is stored apart from the start values (server.dll:0x8713c1). guess: which parameters
inline SndOpEventGuid_t EmitSoundByName(IRecipientFilter& filter, CEntityIndex iEntIndex, const char* soundname, float flVolume, const Vector* pOrigin) {
    EmitSound_t params;
    params.m_pSoundName = soundname;
    params.m_flVolume = flVolume;
    params.m_pOrigin = pOrigin;
    return EmitSoundFromEntity(filter, iEntIndex, params);
}

// src: public Source SDK baseentity.h CBaseEntity::entindex
inline int32_t EntIndex(CBaseEntity* pEntity) {
    int32_t nEntIndex;
    pEntity->QueryEntIndex(&nEntIndex);
    return nEntIndex;
}

// src: public Source SDK CBaseEntity::GetMoveParent; the parent of the scene node
inline CBaseEntity* GetMoveParent(CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x3a4190 (36 B), recorded from work/src/server.dll/0x872340_CItemGenericTriggerHelper_EndTouch.cpp
void CBaseEntity::StartTouch(CBaseEntity* pOther) {
    // notify parent
    CBaseEntity* pMoveParent = GetMoveParent(this);
    if (pMoveParent)
        pMoveParent->StartTouch(pOther);
}

// server.dll:0x870e20 (598 B)
void CItemGeneric::OnTriggerHelperStartTouch(CBaseEntity* pOther) {
    CBaseEntity::StartTouch(pOther);
    if (!m_bHasTriggerRadius || !Server_ItemGenericIsTriggeredBy(this, pOther))
        return;

    m_OnTriggerStartTouch.FireOutput(pOther, this);
    if (m_pTriggerSoundEffect.m_pString) {
        CBroadcastRecipientFilter filter;
        EmitSoundByName(filter, EntIndex(this), m_pTriggerSoundEffect.String());
    }
    m_bPlayerInTriggerRadius = true;
    Server_ItemGenericUpdateGlow(this);
}

// server.dll:0x871350 (456 B)
void CItemGeneric::StartAmbientSound() {
    if (!m_pAmbientSoundEffect.m_pString)
        return;

    CBroadcastRecipientFilter filter;
    m_hAmbientSound = EmitSoundByName(filter, SOUND_FROM_WORLD, m_pAmbientSoundEffect.String(), VOL_NORM, &m_pGameSceneNode->GetAbsOrigin());
}
