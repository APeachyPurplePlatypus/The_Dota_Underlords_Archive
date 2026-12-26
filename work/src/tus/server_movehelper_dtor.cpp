// game/server/movehelper_server.cpp
// src: RTTI (.?AVCMoveHelperServer@@ vtable server.dll:0xf50c40, .?AVIMoveHelper@@ vtable server.dll:0xf51368);
//      imp:tier0.dll!g_pMemAlloc; global singleton server.dll:0x12b8b50;
//      public Source SDK 2013 CMoveHelperServer::~CMoveHelperServer (SetSingleton(nullptr)).
// Compiled with canonical /GL LTCG (14.29.30148, --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include)
// so MSVC schedules the m_TouchList.m_Memory.m_nGrowSize load ahead of the singleton clear (server.dll:0x89705d..0x89706a).
#include <stddef.h>
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/tier1/utlvector.h"

class CBasePlayer;

class IMoveHelper {
public:
    virtual const char* GetName(uint32_t handle) const = 0;
    virtual void SetHost(CBasePlayer* host) = 0;
    virtual void ResetTouchList() = 0;
    virtual bool AddToTouched(const void* tr, const Vector& impactvelocity) = 0;
    virtual void SetGroundNormal(const Vector& normal) = 0; // src: guess - stores Vector at +0x34
    virtual void ProcessImpacts() = 0;
    virtual void Con_NPrintf(int idx, const char* fmt, ...) = 0;
    virtual void StartSound(const Vector& origin, const char* soundname) = 0;
    virtual bool PlayerFallingDamage() = 0;
    virtual void PlayerSetAnimation(int playerAnim) = 0;
    virtual bool IsWorldEntity(const void* handle) = 0;

protected:
    static void SetSingleton(IMoveHelper* pMoveHelper) { sm_pSingleton = pMoveHelper; }
    virtual ~IMoveHelper() {}

private:
    static IMoveHelper* sm_pSingleton; // src: server.dll:0x12b8b50
};
static_assert(sizeof(IMoveHelper) == 0x08, "IMoveHelper size");

class CMoveHelperServer : public IMoveHelper {
public:
    CMoveHelperServer();
    ~CMoveHelperServer() override; // src: server.dll:0x897040 (174 B, scalar deleting dtor, vtable slot 11)

    CBasePlayer* m_pHost;             // +0x08
    CUtlVector<int32_t> m_TouchList;  // +0x10 (m_TouchList; POD element type)
    Vector m_vecTouchNormalSum;       // +0x28 src: guess - accumulated touch normal sum
    Vector m_vecGroundNormal;         // +0x34 src: guess - ground normal
};
static_assert(offsetof(CMoveHelperServer, m_TouchList) == 0x10, "CMoveHelperServer::m_TouchList");
static_assert(offsetof(CMoveHelperServer, m_vecTouchNormalSum) == 0x28, "CMoveHelperServer::m_vecTouchNormalSum");
static_assert(sizeof(CMoveHelperServer) == 0x40, "CMoveHelperServer size");

// server.dll:0x897040 (174 B, scalar deleting dtor)
CMoveHelperServer::~CMoveHelperServer() {
    SetSingleton(nullptr);
}
