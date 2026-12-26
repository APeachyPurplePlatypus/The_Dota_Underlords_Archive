// src: RTTI .?AVC_PropHMDAvatar@@; schema C_BaseEntity::m_hOwnerEntity (+0x3a8)
//      client.dll:0x886f60 (291 B). Uses frozen include/w193_entity_lookup.h read-only.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"
#include "source2/client_gamemovement.h"

extern ConVar* g_pHMDAvatarForceDraw;   // src: client.dll:0x1175e98 (ConVar::m_pParent, +0x58 int)
extern ConVar* g_pHMDAvatarSuppress;    // src: client.dll:0x1175f28 (ConVar::m_pParent, +0x58 int)
extern C_BasePlayer* g_pLocalPlayer;    // src: client.dll:0x11622d8

class C_BaseEntity_AvatarOwner : public C_BaseEntity {
public:
    bool ShouldDrawOwner() {
        typedef bool (*Fn)(C_BaseEntity_AvatarOwner*);
        return (*reinterpret_cast<Fn* const*>(this))[0x290 / 8](this);
    }
};

class C_PropHMDAvatar_Draw : public C_BaseEntity {
public:
    C_BaseEntity_AvatarOwner* GetOwnerEntityLocal() const {
        return static_cast<C_BaseEntity_AvatarOwner*>(GameEntityFromHandle(m_hOwnerEntity));
    }
    // src: guess - checks avatar draw cvars, owner ShouldDraw (vtbl+0x290), and local player (client.dll:0x886f60, 291 B)
    bool ShouldDrawAvatar();
};

// client.dll:0x886f60 (291 B)
bool C_PropHMDAvatar_Draw::ShouldDrawAvatar() {
    if (g_pHMDAvatarForceDraw->m_nValue != 0) {
        return true;
    }
    if (g_pHMDAvatarSuppress->m_nValue != 0) {
        return false;
    }
    C_BaseEntity_AvatarOwner* pOwner = GetOwnerEntityLocal();
    if (pOwner && !pOwner->ShouldDrawOwner()) {
        return false;
    }
    return static_cast<C_BaseEntity*>(GetOwnerEntityLocal()) != g_pLocalPlayer;
}