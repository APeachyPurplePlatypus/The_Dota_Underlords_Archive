// src: RTTI .?AVC_GlobalLight@@ slots 7 and 10; str "Too many 3d skyboxes! Cannot find a slot for skybox %s!\n"
// Real neighbours that do NOT match yet, without a row from here: 0x5cb5c0 SpawnFromKeyValues (test of the skybox name), 0x5d6b50
// InsertRebalance (the shipped function calls the first rotation, this link expands it), 0x5d6230 NewNode (LeafCodeInfo_t arguments).
// 0x5d5420 CUtlDict::Insert matches in this link too; its row waits until the area of a template comes from the group's caller.
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/client_global_light.h"
#include "../../include/source2/client_entity_handle_lookup.h"
#include "../../include/source2/client_info_visibility_box.h" // the key value lookup
#include "../../include/source2/client_spawngroup_mgr.h"
#include "../../include/source2/client_think_list.h"
#include "../../include/source2/interfaces/istringtokensystem.h"
#include "include/utlrbtree_insert_body.h"

__declspec(dllimport) void Warning(const char* pMsg, ...);
extern void EntityInstance_Spawn(CEntityInstance* pEntity, CEntityKeyValues* pKeyValues);              // client.dll:0xa69540; guess: name
extern void BaseEntity_SetNextClientThink(C_BaseEntity* pEnt, int32_t nMode, int32_t nContext); // client.dll:0x7cdb40
extern void GlobalLight_ClientThinkThunk();                                                     // client.dll:0x08fbfc

enum { MAX_SKYBOX_SLOTS = 5 }; // client.dll:0x5cb8ee; guess: name

// guess: names. The light of each 3d skybox and the token of the skybox's name; slot 0 is the main world.
static C_GlobalLight* g_pSkyboxLights[MAX_SKYBOX_SLOTS]; // client.dll:0x118c168
static CUtlStringToken g_SkyboxNames[MAX_SKYBOX_SLOTS];  // client.dll:0x1151d08

static CUtlVector<C_GlobalLight*> g_SecondaryWorldLights; // client.dll:0x1151da8; guess: name
CUtlDict<C_GlobalLight*, int> g_NamedGlobalLights;        // client.dll:0x10ae5e0; guess: name

// guess: name
inline const char* GetEntityKeyValueString(CEntityKeyValues* pKeyValues, uint32_t nKeyHash, const char* pszDefault) {
    const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKeyValues, nKeyHash);
    return value.m_nType == 0x1e ? *reinterpret_cast<const char* const*>(&value) : pszDefault;
}

// guess: name. The slot of a skybox; a new skybox takes the first free one. -1 when all are in use.
inline int FindOrAddSkyboxSlot(CUtlStringToken skyboxName) {
    int nFreeSlot = -1;
    for (int i = 1; i < MAX_SKYBOX_SLOTS; ++i) {
        if (skyboxName.m_nHashCode == g_SkyboxNames[i].m_nHashCode)
            return i;
        if (nFreeSlot == -1 && g_SkyboxNames[i].m_nHashCode == 0)
            nFreeSlot = i;
    }
    if (nFreeSlot >= 1) {
        g_SkyboxNames[nFreeSlot] = skyboxName;
        return nFreeSlot;
    }
    return -1;
}

// client.dll:0x5cb5c0 (1144 B)
void C_GlobalLight::SpawnFromKeyValues(CEntityKeyValues* pKeyValues) {
    InitFromKeyValues(pKeyValues);
    EntityInstance_Spawn(this, pKeyValues);
    Spawn(pKeyValues);

    WorldGroupId_t worldGroupId = g_pSpawnGroupMgr->GetWorldGroupId(m_pEntity ? m_pEntity->m_nFlagsHigh : 0);
    if (worldGroupId.m_nHashCode != 0) {
        m_strName.Set(GetEntityKeyValueString(pKeyValues, 0xb11825a1, ""));
        if (m_strName.m_pString && *m_strName.m_pString)
            g_NamedGlobalLights.Insert(m_strName.m_pString, this);
        g_SecondaryWorldLights.AddToTail(this);
        g_ClientThinkList.SetNextClientThink(GetEntityHandle(), CUtlStringToken(), &GlobalLight_ClientThinkThunk, -1293.0f);
    } else {
        m_strSkyboxName.Set(GetEntityKeyValueString(pKeyValues, 0xb2f4b599, ""));
        const char* pszSkyboxName = m_strSkyboxName.Get();
        CUtlStringToken skyboxName = *pszSkyboxName ? MakeStringToken(pszSkyboxName) : CUtlStringToken();
        if (skyboxName.m_nHashCode != 0) {
            m_nSkyboxSlot = FindOrAddSkyboxSlot(skyboxName);
            if (m_nSkyboxSlot == -1) {
                Warning("Too many 3d skyboxes! Cannot find a slot for skybox %s!\n", m_strSkyboxName.Get());
                m_nSkyboxSlot = 0;
            }
        } else {
            m_nSkyboxSlot = 0;
        }
        g_pSkyboxLights[m_nSkyboxSlot] = this;
    }

    InitRainFx(pKeyValues);

    m_bOldEnableShadows = m_bEnableShadows;
    m_vecLastPosition = Vector(99999.0f, 99999.0f, 99999.0f);
    m_pUnk238 = nullptr;
    m_pUnk240 = nullptr;
    m_flUnk1ec = 1.0f;
    m_bUnk234 = true;
    m_bUnk205 = false;
    m_flUnk210 = 8.0f;
    m_flUnk214 = 0.005f;
    m_nUnk200 = 0;
    m_nUnk224 = 1;
    m_flSunDistance = 1000.0f;
    m_bEnabled = !m_bStartDisabled;
    memset(m_flUnk3bc, 0, sizeof(m_flUnk3bc));
    BaseEntity_SetNextClientThink(this, 2, 0);
}

// client.dll:0x5cb1c0 (775 B)
void C_GlobalLight::UpdateOnRemove() {
    for (int i = 0; i < MAX_SKYBOX_SLOTS; ++i) {
        if (g_pSkyboxLights[i] == this) {
            g_pSkyboxLights[i] = nullptr;
            g_SkyboxNames[i] = CUtlStringToken();
        }
    }

    for (int i = g_SecondaryWorldLights.Count() - 1; i >= 0; --i) {
        if (g_SecondaryWorldLights[i] == this)
            g_SecondaryWorldLights.Remove(i);
    }

    for (int i = g_NamedGlobalLights.First(); i != g_NamedGlobalLights.InvalidIndex(); i = g_NamedGlobalLights.Next(i)) {
        if (g_NamedGlobalLights[i] == this) {
            g_NamedGlobalLights.RemoveAt(i);
            break;
        }
    }

    if (C_BaseEntity* pEnvSky = ClientEntityFromHandle(m_hEnvSky))
        UTIL_Remove(pEnvSky);
    if (C_BaseEntity* pEnvWind = ClientEntityFromHandle(m_hEnvWind))
        UTIL_Remove(pEnvWind);

    C_BaseEntity::UpdateOnRemove();
}
