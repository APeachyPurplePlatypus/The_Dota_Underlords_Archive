// src: RTTI (`??_7CInfoSpawnGroupLoadUnload@@6B@`); schema (`work/schemas/server.dll.json`:
//      `CBaseEntity::m_pGameSceneNode` @ +0x1a0, `CInfoSpawnGroupLoadUnload` 0x540,
//      `m_iszSpawnGroupName` @ +0x4e0, `m_sFixedSpawnGroupName` @ +0x4f8,
//      `m_flTimeoutInterval` @ +0x500);
//      str (`"info_spawngroup_load_unload w/o specifying map name, removing entity!!!\n"`,
//           `"SV:  InputActivateSpawnGroup called with invalid spawn group, ignoring!!!\n"`,
//           `"SV:  InputActivateSpawnGroup called while request is still pending, ignoring!!!\n"`,
//           `"Warning! Can't specify mins/maxs for point entities! (%s)\n"`);
//      imp:tier0.dll!V_FixSlashes, imp:tier0.dll!Warning, imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!LoggingSystem_Log.
// Area: game | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CInfoSpawnGroupLoadUnload translation unit (info_spawngroup_load_unload.cpp).

#include "../../include/source2/server_entities.h"

extern "C" {
__declspec(dllimport) void V_FixSlashes(char* pszName, char cSeparator);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

extern int LOG_SPAWNGROUP; // server.dll:0x127ebec
extern char g_szVariantScratchBuf[512]; // server.dll:0x125e370

class ISpawnGroupManager {
public:
    virtual void SgSlot0(); virtual void SgSlot1(); virtual void SgSlot2(); virtual void SgSlot3();
    virtual void SgSlot4(); virtual void SgSlot5(); virtual void SgSlot6();
    virtual void ActivateSpawnGroup(uint32_t hSpawnGroup); // slot 7 (+0x38)

    uint32_t FindSpawnGroupByName(const char* pszName); // server.dll:0x40a760
};
extern ISpawnGroupManager* g_pSpawnGroupMgr; // server.dll:0x12a9778

class IServerEngineSpawnGroup {
public:
    virtual void EngSlot0(); virtual void EngSlot1(); virtual void EngSlot2(); virtual void EngSlot3();
    virtual void EngSlot4(); virtual void EngSlot5(); virtual void EngSlot6(); virtual void EngSlot7();
    virtual void EngSlot8(); virtual void EngSlot9(); virtual void EngSlot10(); virtual void EngSlot11();
    virtual void EngSlot12(); virtual void EngSlot13(); virtual void EngSlot14(); virtual void EngSlot15();
    virtual void EngSlot16(); virtual void EngSlot17(); virtual void EngSlot18(); virtual void EngSlot19();
    virtual void EngSlot20(); virtual void EngSlot21(); virtual void EngSlot22(); virtual void EngSlot23();
    virtual void EngSlot24(); virtual void EngSlot25(); virtual void EngSlot26(); virtual void EngSlot27();
    virtual void EngSlot28(); virtual void EngSlot29(); virtual void EngSlot30(); virtual void EngSlot31();
    virtual void EngSlot32(); virtual void EngSlot33(); virtual void EngSlot34(); virtual void EngSlot35();
    virtual void EngSlot36(); virtual void EngSlot37(); virtual void EngSlot38(); virtual void EngSlot39();
    virtual void EngSlot40(); virtual void EngSlot41(); virtual void EngSlot42(); virtual void EngSlot43();
    virtual void EngSlot44(); virtual void EngSlot45(); virtual void EngSlot46(); virtual void EngSlot47();
    virtual void EngSlot48(); virtual void EngSlot49(); virtual void EngSlot50(); virtual void EngSlot51();
    virtual void EngSlot52(); virtual void EngSlot53(); virtual void EngSlot54(); virtual void EngSlot55();
    virtual void EngSlot56(); virtual void EngSlot57(); virtual void EngSlot58();
    virtual bool CanActivateSpawnGroup(uint32_t hSpawnGroup); // slot 59 (+0x1d8)
    virtual bool IsSpawnGroupPending(uint32_t hSpawnGroup);   // slot 60 (+0x1e0)
};
extern IServerEngineSpawnGroup* g_pEngineServerSG; // server.dll:0x12b5fb8

// src: server.dll:0xb299e0 (game string pool; the result comes back through the hidden pointer)
CUtlSymbolLarge AllocPooledString(const char* pszString);

struct CSpawnGroupHelpers {
    static void RemoveEntity(CEntitySystem* pSys, CBaseEntity* pEnt);                        // server.dll:0xb2b7e0
    static char* GetStringForModify(CUtlString* pStr);                                       // server.dll:0xbdd3a0
    static void CopyToUtlString(CUtlString* pStr, const char* pszSrc);                       // server.dll:0xbdc7b0
    static void RemoveKVKey(CEntityKeyValues* pKV, uint32_t nKeyHash);                       // server.dll:0xb38390
};

// server.dll:0xa6bb90 (298 B)
void CInfoSpawnGroupLoadUnload::PostSpawn(CEntityKeyValues* pKV) {
    const char* pszGroup = m_iszSpawnGroupName.m_pString ? m_iszSpawnGroupName.m_pString : "";
    CSpawnGroupHelpers::CopyToUtlString(&m_sFixedSpawnGroupName, pszGroup);
    V_FixSlashes(CSpawnGroupHelpers::GetStringForModify(&m_sFixedSpawnGroupName), '\\');
    const char* pszFixed = m_sFixedSpawnGroupName.m_pString ? m_sFixedSpawnGroupName.m_pString : "";
    m_iszSpawnGroupName = AllocPooledString(pszFixed);

    if (pKV->HasKey(0xb20e433du)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        CSpawnGroupHelpers::RemoveKVKey(pKV, 0xb20e433du);
    }
    if (pKV->HasKey(0x158de25fu)) {
        const char* pszClass = m_pEntity->m_designerName ? m_pEntity->m_designerName : "";
        Warning("Warning! Can't specify mins/maxs for point entities! (%s)\n", pszClass);
        CSpawnGroupHelpers::RemoveKVKey(pKV, 0x158de25fu);
    }
    CBaseEntity::Spawn(pKV);
    if (m_flTimeoutInterval <= 0.0f) {
        m_flTimeoutInterval = 30.0f;
    }
}

// server.dll:0xa6bcc0 (132 B)
void CInfoSpawnGroupLoadUnload::Spawn() {
    BaseSpawn();
    const char* pszName = m_iszSpawnGroupName.m_pString ? m_iszSpawnGroupName.m_pString : "";
    if (static_cast<int>(strlen(pszName)) <= 0) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP, LS_ASSERT, "info_spawngroup_load_unload w/o specifying map name, removing entity!!!\n");
        }
        CSpawnGroupHelpers::RemoveEntity(g_pEntitySystem, this);
    }
}

// server.dll:0xa6bd50 (112 B)
void CInfoSpawnGroupLoadUnload::InputSetSpawnGroupName(inputdata_t& inputdata) {
    const char* pszValue;
    if (inputdata.value.m_type == 0x1e) {
        pszValue = inputdata.value.m_pszString;
    } else if (inputdata.value.m_type == 2) {
        const char* pszRaw = inputdata.value.m_pszString;
        pszValue = pszRaw ? pszRaw : "";
    } else {
        inputdata.value.ToString(g_szVariantScratchBuf, 512);
        pszValue = g_szVariantScratchBuf;
    }
    m_iszSpawnGroupName = AllocPooledString(pszValue);
}

// server.dll:0xa6bfa0 (195 B)
void CInfoSpawnGroupLoadUnload::InputActivateSpawnGroup() {
    const char* pszName = m_iszSpawnGroupName.m_pString ? m_iszSpawnGroupName.m_pString : "";
    uint32_t hSpawnGroup = g_pSpawnGroupMgr->FindSpawnGroupByName(pszName);
    if (!hSpawnGroup) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP, LS_ASSERT, "SV:  InputActivateSpawnGroup called with invalid spawn group, ignoring!!!\n");
        }
        return;
    }
    if (g_pEngineServerSG->IsSpawnGroupPending(hSpawnGroup)) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP, LS_ASSERT, "SV:  InputActivateSpawnGroup called while request is still pending, ignoring!!!\n");
        }
        return;
    }
    if (g_pEngineServerSG->CanActivateSpawnGroup(hSpawnGroup)) {
        g_pSpawnGroupMgr->ActivateSpawnGroup(hSpawnGroup);
    }
}
