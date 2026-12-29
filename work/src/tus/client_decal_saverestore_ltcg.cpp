// game/client/decalgamesystem.cpp
// src: RTTI .?AVCDecalSaveRestoreBlockHandler@@; str "%s:  %d decals saved \n", "CL";
//      datamap CDecalInfo::m_DataMap (client.dll:0x1096f18, initializer client.dll:0x843f10)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/csave_block_ops.h"
#include "source2/client_decal_game_system.h"
#include "source2/client_decal_info.h"

struct datamap_t;
extern int LOG_SAVE_RESTORE;       // src: client.dll:0x11617e8
extern datamap_t g_CDecalInfoMap;  // src: client.dll:0x1096f18 (CDecalInfo::m_DataMap)

// src: RTTI .?AVCDecalSaveRestoreBlockHandler@@ (client.dll:0x8444a0)
class CDecalSaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName();
    virtual void PreSave(void* pSaveRestoreData);
    virtual void Save(ISaveFull* pSave); // slot 2, client.dll:0x8444a0

    void GatherDecalsToSave(CUtlVector<CDecalInfo*>& outDecals); // src: guess - client.dll:0x842c40
};

// client.dll:0x842c40 (1057 B)
void CDecalSaveRestoreBlockHandler::GatherDecalsToSave(CUtlVector<CDecalInfo*>& outDecals) {
    CDecalGameSystem* pSystem = g_pDecalGameSystem;
    for (CDecalInfo* pDecal = pSystem->m_WorldDecals.m_pHead; pDecal; pDecal = pDecal->m_pNext) {
        if (!pDecal->m_decalEvent.is_adjacent()) {
            outDecals.AddToTail(pDecal);
        }
    }
    for (UtlHashHandle_t h = pSystem->m_UnskinnedDecals.GetFirstHandle();
         h != pSystem->m_UnskinnedDecals.InvalidHandle();
         h = pSystem->m_UnskinnedDecals.GetNextHandle(h)) {
        for (CDecalInfo* pDecal = pSystem->m_UnskinnedDecals[h].m_Decals.m_pHead; pDecal; pDecal = pDecal->m_pNext) {
            if (!pDecal->m_decalEvent.is_adjacent()) {
                outDecals.AddToTail(pDecal);
            }
        }
    }
    for (UtlHashHandle_t h = pSystem->m_BoneDecals.GetFirstHandle();
         h != pSystem->m_BoneDecals.InvalidHandle();
         h = pSystem->m_BoneDecals.GetNextHandle(h)) {
        for (CDecalInfo* pDecal = pSystem->m_BoneDecals[h].m_Decals.m_pHead; pDecal; pDecal = pDecal->m_pNext) {
            if (!pDecal->m_decalEvent.is_adjacent()) {
                outDecals.AddToTail(pDecal);
            }
        }
    }
}

// client.dll:0x8444a0 (259 B, 5 unwind chunks)
void CDecalSaveRestoreBlockHandler::Save(ISaveFull* pSave) {
    CUtlVector<CDecalInfo*> decals;
    GatherDecalsToSave(decals);

    int nCount = decals.Count();
    pSave->WriteIntData(&nCount, 1);
    if (LoggingSystem_IsChannelEnabled(LOG_SAVE_RESTORE, LS_MESSAGE)) {
        LoggingSystem_Log(LOG_SAVE_RESTORE, LS_MESSAGE, "%s:  %d decals saved \n", "CL", nCount);
    }

    for (int i = 0; i < decals.Count(); ++i) {
        pSave->WriteAll(decals[i], &g_CDecalInfoMap);
    }
}
