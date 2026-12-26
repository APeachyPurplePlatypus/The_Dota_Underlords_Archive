// src: RTTI (.?AVCMoveHelperServer@@, vtable server.dll:0xf50c40); public Source SDK game/server/movehelper_server.cpp
//      (s_MoveHelperServer global instance initializing m_TouchList(0, 128), m_pHostPlayer = nullptr, and IMoveHelper::SetSingleton(this)).
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_gamemovement.h"

struct touchlist_t {
    Vector deltavelocity; // +0x00
    CGameTrace trace;     // +0x10
};
static_assert(sizeof(touchlist_t) == 0xc8, "touchlist_t size");

class IMoveHelper {
public:
    virtual ~IMoveHelper() {}
    static void SetSingleton(IMoveHelper* pMoveHelper) { sm_pSingleton = pMoveHelper; }
    static IMoveHelper* sm_pSingleton;
};

class CMoveHelperServer : public IMoveHelper {
public:
    CMoveHelperServer() : m_TouchList(0, 128) {
        m_pHostPlayer = nullptr;
        SetSingleton(this);
    }

    CBaseEntity* m_pHostPlayer;          // +0x08
    CUtlVector<touchlist_t> m_TouchList; // +0x10
};
static_assert(offsetof(CMoveHelperServer, m_pHostPlayer) == 0x08, "CMoveHelperServer::m_pHostPlayer");
static_assert(offsetof(CMoveHelperServer, m_TouchList) == 0x10, "CMoveHelperServer::m_TouchList");

// server.dll:0x076490 (89 B) — dynamic initializer for s_MoveHelperServer
static CMoveHelperServer s_MoveHelperServer;
