// src: str "r_printdecalinfo" in the constructor client.dll:0x83d1e0, whose member command calls this function; the strings below
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/client_decal_game_system.h"
#include "source2/client_decal_info.h"

extern int LOG_DECALS; // src: client.dll:0x115c558 guess: name

// The leaf-less form of the public SDK's logging macros
#define LogDecals(severity, ...) \
    do { \
        if (LoggingSystem_IsChannelEnabled(LOG_DECALS, severity)) \
            LoggingSystem_Log(LOG_DECALS, severity, __VA_ARGS__); \
    } while (0)

static inline int CountDecals(const CDecalList& decals) { // guess: name
    const CDecalInfo* pDecal = decals.m_pHead;
    int nCount = 0;
    while (pDecal) {
        pDecal = pDecal->m_pNext;
        nCount++;
    }
    return nCount;
}

// client.dll:0x843070 (1043 B)
void CDecalGameSystem::PrintDecalInfoCommand(const CCommandContext& context, const CCommand& args) {
    LogDecals(LS_WARNING, "Client decals\n");
    LogDecals(LS_WARNING, "---------------\n");

    int nWorldDecals = CountDecals(m_WorldDecals);
    int nRigidDecals = 0;
    int nSkinnedDecals = 0;
    for (UtlHashHandle_t h = m_UnskinnedDecals.GetFirstHandle(); h != m_UnskinnedDecals.InvalidHandle(); h = m_UnskinnedDecals.GetNextHandle(h))
        nRigidDecals += CountDecals(m_UnskinnedDecals[h].m_Decals);
    for (UtlHashHandle_t h = m_BoneDecals.GetFirstHandle(); h != m_BoneDecals.InvalidHandle(); h = m_BoneDecals.GetNextHandle(h))
        nSkinnedDecals += CountDecals(m_BoneDecals[h].m_Decals);
    LogDecals(LS_WARNING, "World Decals: %d\n", nWorldDecals);
    LogDecals(LS_WARNING, "Rigid Entity Decals: %d\n", nRigidDecals);
    LogDecals(LS_WARNING, "Skinned Entity Decals: %d\n", nSkinnedDecals);

    int nStaticSlots = m_VBSlots[DECAL_VB_WORLD].Count();
    int nDynamicSlots = m_VBSlots[DECAL_VB_ENTITY].Count();
    int nTranslucentSlots = m_VBSlots[DECAL_VB_TRANSLUCENT].Count();
    int nStaticUsed = 0;
    int nDynamicUsed = 0;
    int nTranslucentUsed = 0;
    for (int i = 0; i < nStaticSlots; i++) {
        if (m_VBSlots[DECAL_VB_WORLD][i])
            nStaticUsed++;
    }
    for (int i = 0; i < nDynamicSlots; i++) {
        if (m_VBSlots[DECAL_VB_ENTITY][i])
            nDynamicUsed++;
    }
    for (int i = 0; i < nTranslucentSlots; i++) {
        if (m_VBSlots[DECAL_VB_TRANSLUCENT][i])
            nTranslucentUsed++;
    }
    LogDecals(LS_WARNING, "Static Decal VB Slots Used: %d out of %d\n", nStaticUsed, nStaticSlots);
    LogDecals(LS_WARNING, "Dynamic Decal VB Slots Used: %d out of %d\n", nDynamicUsed, nDynamicSlots);
    LogDecals(LS_WARNING, "Translucent Decal VB Slots Used: %d out of %d\n", nTranslucentUsed, nTranslucentSlots);
}
