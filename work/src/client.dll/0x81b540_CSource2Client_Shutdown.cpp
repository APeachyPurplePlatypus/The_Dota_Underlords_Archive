// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28, slot 4); str "CSource2Client::Shutdown\n".
//      Body and order: public Source SDK 2013 cdll_client_int.cpp (CHLClient::Shutdown).
#define CLIENT_DLL
// The shipped code calls the global sized operator delete: the call at client.dll:0x81b7c3 goes to 0xacbeb0.
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_dac_input.h"
#include "source2/client_font_set.h"
#include "source2/client_gamemovement.h"
#include "source2/client_particle_mgr.h"
#include "source2/client_rendering_pipelines.h"
#include "source2/client_steam_context.h"
#include "source2/client_vieweffects.h"
#include "source2/client_viewrender.h"
#include "source2/clientmode_shared.h"
#include "source2/interfaces/ifontmanager.h"
#include "source2/phys_saverestore_handler.h"
#include "source2/resource_strong_handle.h"
#include "source2/saverestore_blockset.h"
#include "source2/tier0_memalloc.h"
#include "source2/tier1/keyvalues.h"
#include "source2/tier1/tier1_appinterfaces.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: client.dll:0xacbeb0

extern int LOG_CLIENT; // src: client.dll:0x115ac8c

extern CGameEventManager s_GameEventManager; // src: client.dll:0x10b3050
static IGameEventManager2* const gameeventmanager = &s_GameEventManager;

extern CDCGGameMovement g_GameMovement; // src: client.dll:0x10b38d0
static IGameMovement* const g_pGameMovement = &g_GameMovement;

// public SDK achievements_and_stats_interface.h; CGameClientExports (client.dll:0x818ac0..0x818b2f) forwards to slots 0..3 as there
class AchievementsAndStatsInterface {
public:
    virtual void CreatePanel(void* pParent);
    virtual void DisplayPanel();
    virtual void ReleasePanel();
    virtual int GetAchievementsPanelMinWidth() const;
};
extern AchievementsAndStatsInterface* g_pAchievementsAndStatsInterface; // src: client.dll:0x118e818

extern CSaveRestoreBlockSet g_SaveRestoreBlockSet; // src: client.dll:0x10b2ec0
static CSaveRestoreBlockSet* const g_pGameSaveRestoreBlockSet = &g_SaveRestoreBlockSet;

// The block handlers of the client; class names from the RTTI of their vtables, methods from the public SDK isaverestore.h.
class CGameInstructorSaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler { // vtable client.dll:0xe6d0a0
public:
    const char* GetBlockName() override;
    void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo) override;
    void Save(IPhysSaveRestoreWriter* pSave) override;
    void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) override;
    void PostSave() override;
    void PreRestore() override;
    void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) override;
    void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) override;
    void PostRestore() override;
};
extern CGameInstructorSaveRestoreBlockHandler g_GameInstructorSaveRestoreBlockHandler; // src: client.dll:0x10b96e0

class CDecalSaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler { // vtable client.dll:0xe86228
public:
    const char* GetBlockName() override;
    void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo) override;
    void Save(IPhysSaveRestoreWriter* pSave) override;
    void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) override;
    void PostSave() override;
    void PreRestore() override;
    void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) override;
    void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) override;
    void PostRestore() override;
};
extern CDecalSaveRestoreBlockHandler g_DecalSaveRestoreBlockHandler; // src: client.dll:0x1096238

class CViewEffectsSaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler { // vtable client.dll:0xe9ca50
public:
    const char* GetBlockName() override;
    void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo) override;
    void Save(IPhysSaveRestoreWriter* pSave) override;
    void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) override;
    void PostSave() override;
    void PreRestore() override;
    void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) override;
    void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) override;
    void PostRestore() override;
};
extern CViewEffectsSaveRestoreBlockHandler g_ViewEffectsSaveRestoreBlockHandler; // src: client.dll:0x10bf9d0

class CEntitySaveRestoreBlockHandler : public CDefSaveRestoreBlockHandler { // vtable client.dll:0xe51e40
public:
    const char* GetBlockName() override;
    void PreSave(CGameSaveRestoreInfo* pSaveRestoreInfo) override;
    void Save(IPhysSaveRestoreWriter* pSave) override;
    void WriteSaveHeaders(IPhysSaveRestoreWriter* pSave) override;
    void PostSave() override;
    void PreRestore() override;
    void ReadRestoreHeaders(IPhysSaveRestoreReader* pRestore) override;
    void Restore(IPhysSaveRestoreReader* pRestore, int nSpawnGroup, bool createPlayers) override;
    void PostRestore() override;
};
extern CEntitySaveRestoreBlockHandler g_EntitySaveRestoreBlockHandler; // src: client.dll:0x1081218

static CDACInput* const input = &g_DACInput; // public SDK name

class ICvar;
extern ICvar* g_pCVar;   // src: client.dll:0x111bb48
void ConVar_Unregister(); // src: client.dll:0xbf9e60

extern CStrongHandle<InfoForResourceTypeIMaterial2> g_hRopeShadowDepthMaterial; // src: client.dll:0x1159bc8 (name guess)

// client.dll:0x81b540 (991 B)
void CSource2Client::Shutdown() {
    if (LoggingSystem_IsChannelEnabled(LOG_CLIENT, LS_WARNING)) {
        LoggingSystem_Log(LOG_CLIENT, LS_WARNING, "CSource2Client::Shutdown\n");
    }

    gameeventmanager->Reset();
    g_pGameMovement->Unk_02();
    if (g_pAchievementsAndStatsInterface) {
        g_pAchievementsAndStatsInterface->ReleasePanel();
    }

    g_pGameSaveRestoreBlockSet->RemoveBlockHandler(&g_GameInstructorSaveRestoreBlockHandler);
    g_pGameSaveRestoreBlockSet->RemoveBlockHandler(&g_DecalSaveRestoreBlockHandler);
    g_pGameSaveRestoreBlockSet->RemoveBlockHandler(&g_ViewEffectsSaveRestoreBlockHandler);
    g_pGameSaveRestoreBlockSet->RemoveBlockHandler(&g_PhysSaveRestoreBlockHandler);
    g_pGameSaveRestoreBlockSet->RemoveBlockHandler(&g_EntitySaveRestoreBlockHandler);

    input->Shutdown();
    GetViewEffects()->Shutdown();
    view->Shutdown();
    UnregisterAllGameInterfaceNodesB();
    UnregisterAllGameInterfaceNodesA();
    for (int i = 0; i < g_ClientFontSets.Count(); ++i) {
        CClientFontSet* pFontSet = g_ClientFontSets[i];
        g_pFontManager->LoadFontFile(pFontSet->m_strFontFile.Get()); // the slot gets the name of the file
        if (pFontSet->m_pKeyValues) {
            pFontSet->m_pKeyValues->deleteThis();
            pFontSet->m_pKeyValues = nullptr;
        }
        delete g_ClientFontSets[i];
    }
    g_ClientFontSets.RemoveAll();
    ParticleMgr()->Shutdown();
    ClearKeyValuesCache();
    g_ClientSteamContext.Shutdown();
    g_hRopeShadowDepthMaterial.Release();

    for (IRenderingPipelineFactory* pFactory = g_pRenderingPipelineFactories; pFactory; pFactory = pFactory->m_pNext) {
        pFactory->Shutdown();
    }
    if (g_pCVar) {
        ConVar_Unregister();
    }
}
