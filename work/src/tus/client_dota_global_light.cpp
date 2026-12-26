// src: RTTI .?AVC_DOTA_LightInfo@@ (vtable client.dll:0xecd808, slots 7 and 10), .?AVCDOTA_GlobalLight@@; the game system factory record client.dll:0x10ca1d8
//      names CDOTA_GlobalLight and holds the address of its global object pointer
// Link-time (/GL) group: the light entities and the game system that lists them. Every caller of AddLight and RemoveLight passes
// g_pDOTAGlobalLight, so the link drops the argument and the two methods load the global themselves.
// Real neighbours that do NOT match yet, without a row: 0x98a250 RemoveLight (6 forms, rbp and r14 swapped) and
// 0x988f20 SpawnFromKeyValues (5 forms, block order around the read of the string key).
#include "source2/client_entity_handle_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/client_info_visibility_box.h" // GetEntityKeyValue
#include "source2/client_light_info_base.h"
#include "source2/interfaces/istringtokensystem.h"
#include "../client.dll/0x2caba0_CSpawnGroupMgrGameSystem_GetWorldGroupId.cpp"

extern "C" __declspec(dllimport) void Warning(const char* pszFormat, ...); // imp:tier0.dll!Warning (client.dll:0xc89ca0)

class C_DOTA_LightInfo : public C_BaseEntity, public CLightInfoBase { // schema work/schemas/client.dll.json
public:
    void SpawnFromKeyValues(CEntityKeyValues* pKV) override; // slot 7: client.dll:0x988f20
    void UpdateOnRemove() override; // slot 10: client.dll:0x9890d0
};
static_assert(offsetof(C_DOTA_LightInfo, m_nSkyboxSlot) == 0x774, "C_DOTA_LightInfo::m_nSkyboxSlot");
static_assert(sizeof(C_DOTA_LightInfo) == 0x8d0, "C_DOTA_LightInfo size");

class C_GlobalLight : public C_BaseEntity { // schema work/schemas/client.dll.json; CGlobalLightBase follows at +0x4d8
public:
    uint8_t m_Opaque4D8[0x538]; // +0x4d8..+0xa10 // RULE-EXCEPTION: filler-member, members of CGlobalLightBase that are not used here
    CUtlVector<C_DOTA_LightInfo*> m_vecLightInfos; // +0xa10 guess: name (inside the last schema range of CGlobalLightBase)
};
static_assert(offsetof(C_GlobalLight, m_vecLightInfos) == 0xa10, "C_GlobalLight::m_vecLightInfos");

enum { MAX_SKYBOX_SLOTS = 5 }; // guess: name; slot 0 is the world

extern C_GlobalLight* g_pSkyboxGlobalLights[MAX_SKYBOX_SLOTS];  // src: client.dll:0x118c168; guess: name
extern CUtlStringToken g_SkyboxNames[MAX_SKYBOX_SLOTS];         // src: client.dll:0x1151d08; guess: name
extern CUtlVector<C_GlobalLight*> g_GlobalLights;               // src: client.dll:0x1151da8; guess: name

class CDOTA_GlobalLight : public CAutoGameSystem { // vtable client.dll:0xecdfb8
public:
    void AddLight(C_DOTA_LightInfo* pLight);    // client.dll:0x98a130; guess: name
    void RemoveLight(C_DOTA_LightInfo* pLight); // client.dll:0x98a250; guess: name

    uint64_t m_nUnreferenced10;                        // +0x10 use not known
    CUtlVector<CHandle<C_DOTA_LightInfo>> m_vecLights; // +0x18 guess: name
};
static_assert(offsetof(CDOTA_GlobalLight, m_vecLights) == 0x18, "CDOTA_GlobalLight::m_vecLights");

extern CDOTA_GlobalLight* g_pDOTAGlobalLight; // src: client.dll:0x11435e8; guess: name

// src: public Source SDK ehandle.h: two handles are equal when they give the same entity (server form: server_entity_handle_list.h)
template <class T>
inline bool operator==(const CHandle<T>& hLeft, const CHandle<T>& hRight) {
    return ClientEntityFromHandle(hLeft) == ClientEntityFromHandle(hRight);
}

static inline uint32_t SpawnGroupOf(const CEntityInstance* pEntity) { // guess: name; +0x34 of the identity
    return pEntity->m_pEntity ? pEntity->m_pEntity->m_nFlagsHigh : 0;
}

static inline C_GlobalLight* FindGlobalLight(uint32_t hSpawnGroup) { // guess: name
    for (int i = 0; i < g_GlobalLights.Count(); ++i) {
        C_GlobalLight* pGlobalLight = g_GlobalLights[i];
        if (SpawnGroupOf(pGlobalLight) == hSpawnGroup)
            return pGlobalLight;
    }
    return nullptr;
}

// The slot of a 3d skybox; its name takes a free slot the first time. 0 for no name, -1 when all are taken. guess: name
static inline int FindOrAddSkyboxSlot(CUtlStringToken name) {
    if (!name.m_nHashCode)
        return 0;
    int nFreeSlot = -1;
    for (int i = 1; i < MAX_SKYBOX_SLOTS; ++i) {
        if (name.m_nHashCode == g_SkyboxNames[i].m_nHashCode)
            return i;
        if (nFreeSlot == -1 && !g_SkyboxNames[i].m_nHashCode)
            nFreeSlot = i;
    }
    if (nFreeSlot < 1)
        return -1;
    g_SkyboxNames[nFreeSlot] = name;
    return nFreeSlot;
}

static inline int SkyboxSlotFromName(const char* pszSkybox) { // guess: name
    int nSlot = FindOrAddSkyboxSlot(MakeStringToken(pszSkybox));
    if (nSlot == -1) {
        Warning("Too many 3d skyboxes! Cannot find a slot for skybox %s!\n", pszSkybox);
        nSlot = 0;
    }
    return nSlot;
}

static inline const char* GetEntityKeyValueString(CEntityKeyValues* pKV, uint32_t nKeyHash, const char* pszDefault) { // guess: name
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, nKeyHash);
    const char* pszValue = pszDefault;
    if (value.m_nType == FIELD_CSTRING)
        pszValue = static_cast<const char*>(value.m_pValue);
    return pszValue;
}

static const uint32_t KEY_HASH_SKYBOX = 0xb2f4b599; // guess: name; the key's text is not known

// client.dll:0x988f20 (417 B), does not match yet
void C_DOTA_LightInfo::SpawnFromKeyValues(CEntityKeyValues* pKV) {
    ReadKeyValues(pKV, true);
    C_BaseEntity::SpawnFromKeyValues(pKV);
    Spawn(pKV);
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(SpawnGroupOf(this));
    if (worldGroupId.m_nHashCode == 0) {
        m_nSkyboxSlot = SkyboxSlotFromName(GetEntityKeyValueString(pKV, KEY_HASH_SKYBOX, ""));
    }
    g_pDOTAGlobalLight->AddLight(this);
}

// client.dll:0x9890d0 (27 B): UpdateOnRemove
void C_DOTA_LightInfo::UpdateOnRemove() {
    C_BaseEntity::UpdateOnRemove();
    g_pDOTAGlobalLight->RemoveLight(this);
}

// client.dll:0x98a130 (282 B)
void CDOTA_GlobalLight::AddLight(C_DOTA_LightInfo* pLight) {
    m_vecLights.AddToTail(CHandle<C_DOTA_LightInfo>(HandleFromEntity(pLight)));
}

// client.dll:0x98a250 (580 B), does not match yet
void CDOTA_GlobalLight::RemoveLight(C_DOTA_LightInfo* pLight) {
    m_vecLights.FindAndFastRemove(CHandle<C_DOTA_LightInfo>(HandleFromEntity(pLight)));
    C_GlobalLight* pGlobalLight;
    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(SpawnGroupOf(pLight));
    if (worldGroupId.m_nHashCode != 0)
        pGlobalLight = FindGlobalLight(SpawnGroupOf(pLight));
    else
        pGlobalLight = g_pSkyboxGlobalLights[pLight->m_nSkyboxSlot];
    if (pGlobalLight)
        pGlobalLight->m_vecLightInfos.FindAndFastRemove(pLight);
}
