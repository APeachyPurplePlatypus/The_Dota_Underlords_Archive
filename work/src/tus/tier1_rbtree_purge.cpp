// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            shipped unsigned-short CUtlRBTree / CUtlMap instantiations in host.dll, server.dll, client.dll;
//            imp:tier0.dll!g_pMemAlloc)
// Canonical recipe: area=tier1 (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`).
// Explicit instantiations covering all 22 verified open exact-refs CUtlRBTree<T, uint16_t>
// Purge() and ~CUtlRBTree() bodies across host.dll (1), server.dll (9), and client.dll (12).

#define UTLORDEREDMAP_DEFINE_OUT_OF_LINE
#include "source2/tier1/utlorderedmap.h"

// src: str (client.dll .rdata: CUtlMap<UnderlordID_t, CDAC_DB_Page_Challenge_World_Map::ChallengeCount_t, unsigned short>)
struct CDACChallengeCountEntry_t {
    uint32_t m_nCompleted;
    uint32_t m_nTotal;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<uint32_t, CDACChallengeCountEntry_t>, uint16_t>) == 20, "20B node");

// src: str (server.dll & client.dll .rdata: CUtlMap<int, Entity2Networkable_t, unsigned short>)
struct CEntity2NetworkableEntry_t {
    void* m_pEntity;
    uint64_t m_nNetworkHandle;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<int32_t, CEntity2NetworkableEntry_t>, uint16_t>) == 32, "32B node");

// src: str (server.dll & client.dll .rdata: CUtlMap<CUtlStringToken, CPhysicsGameSystem::PhysicsWorld_t, unsigned short>)
struct CPhysicsTokenKey_t {
    uint32_t m_nHashCode;
    const char* m_pDebugName;
};
struct CPhysicsWorldEntry_t {
    void* m_pWorld;
    uint64_t m_nWorldFlags;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<CPhysicsTokenKey_t, CPhysicsWorldEntry_t>, uint16_t>) == 40, "40B node");

// src: str (server.dll .rdata: CUtlMap<const char*, BasicGameStatsRecord_t, unsigned short>)
struct CBasicGameStatsEntry_t {
    int32_t m_nKills;
    int32_t m_nDeaths;
    int32_t m_nDamageDealt;
    int32_t m_nDamageTaken;
    float m_flDuration;
    float m_flAvgLatency;
    uint64_t m_nTimestamp;
    uint64_t m_nSessionId;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<const char*, CBasicGameStatsEntry_t>, uint16_t>) == 56, "56B node");

// src: str (client.dll .rdata: CUtlMap<unsigned int, SNotificationInfo, unsigned short>)
struct CNotificationInfoEntry_t {
    void* m_pNotification;
    const char* m_pszTitle;
    const char* m_pszMessage;
    float m_flStartTime;
    float m_flDuration;
    uint64_t m_nFlags;
    uint64_t m_nUserData;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<uint32_t, CNotificationInfoEntry_t>, uint16_t>) == 64, "64B node");

// src: str (client.dll .rdata: CUtlMap<unsigned int, CBaseWorldPanel::basepanel_percontext_data_t, unsigned short>)
struct CWorldPanelContextEntry_t {
    void* m_pRenderContext;
    void* m_pSceneWorld;
    void* m_pSceneObject;
    void* m_pPanelRoot;
    float m_flOriginX;
    float m_flOriginY;
    float m_flOriginZ;
    float m_flScale;
    uint64_t m_nRenderFlags;
    uint64_t m_nLastFrame;
};
static_assert(sizeof(UtlRBTreeNode_t<UtlOrderedMapPair_t<uint32_t, CWorldPanelContextEntry_t>, uint16_t>) == 80, "80B node");

// 12B node: server:0x8cd980 (CLagCompensationManager), client:0x869040, client:0x851b30
template class CUtlOrderedSet<uint32_t, uint16_t>;

// 16B node: host:0x1c5100, server:0x3a2f50, server:0x71cc60, client:0x0ba530, client:0x190940
template class CUtlOrderedSet<UtlOrderedMapPair_t<int32_t, int32_t>, uint16_t>;

// 20B node: client:0x18ef10 (CDAC_UI_Leaderboard_Duos)
template class CUtlOrderedSet<UtlOrderedMapPair_t<uint32_t, CDACChallengeCountEntry_t>, uint16_t>;

// 24B node: server:0x09a1e0, server:0x09a860, client:0x1b60d0 (CParticleMgr::~CParticleMgr), client:0x2d2850
template class CUtlOrderedSet<UtlOrderedMapPair_t<const char*, void*>, uint16_t>;

// 32B node: server:0x3d46c0, client:0x087430 (CResourcePrecacherGameSystem)
template class CUtlOrderedSet<UtlOrderedMapPair_t<int32_t, CEntity2NetworkableEntry_t>, uint16_t>;

// 40B node: server:0xb522c0, client:0x3178e0 (CPredictionCopyPackedData)
template class CUtlOrderedSet<UtlOrderedMapPair_t<CPhysicsTokenKey_t, CPhysicsWorldEntry_t>, uint16_t>;

// 56B node: server:0x868e20, client:0x0876a0
template class CUtlOrderedSet<UtlOrderedMapPair_t<const char*, CBasicGameStatsEntry_t>, uint16_t>;

// 64B node: client:0x0ba7a0
template class CUtlOrderedSet<UtlOrderedMapPair_t<uint32_t, CNotificationInfoEntry_t>, uint16_t>;

// 80B node: server:0x76cb70, client:0x71f320
template class CUtlOrderedSet<UtlOrderedMapPair_t<uint32_t, CWorldPanelContextEntry_t>, uint16_t>;
