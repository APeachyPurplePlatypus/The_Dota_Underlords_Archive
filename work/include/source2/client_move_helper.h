#pragma once
// src: RTTI (.?AVCMoveHelperClient@@, .?AVIMoveHelper@@ in client.dll:0x866be0, 0x867290;
//      vtables 0xe8bb08, 0xe8c0c0; imp:tier0.dll!V_vsnprintf, g_pMemAlloc)
// Canonical Source 2 IMoveHelper / CMoveHelperClient header.

#include <stdarg.h>
#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "tier1_containers.h"
#include "tier1/utlvector.h"

class Vector; // mathlib/vector.h (entity headers must include it first, so it is not included here)

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);

class IMoveHelperDebugOverlay {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void Con_NPrintf(int idx, const char* fmt, ...); // slot 28 (+0xe0); CGameMovement::CheckStuck client.dll:0x85d7f3 passes format arguments
};

extern IMoveHelperDebugOverlay* g_pMoveHelperEngine; // src: client.dll:0x118e828

class IMoveHelper {
public:
    virtual const char* GetName(CBaseHandle handle) const = 0;   // slot 0 (+0x00)
    virtual void SetHost(void* pHost) = 0;                       // slot 1 (+0x08)
    virtual void ResetTouchList() = 0;                           // slot 2 (+0x10)
    virtual bool AddToTouched(const void* tr, const void* vel) = 0; // slot 3 (+0x18)
    virtual void SetGroundNormal(const Vector& vecNormal) = 0;   // slot 4 (+0x20) client.dll:0x866ff0 stores the vector; SetGroundEntity 0x85e2f9 passes the trace normal // guess: name
    virtual void v05() = 0;                                      // slot 5 (+0x28)
    virtual void Con_NPrintf(int idx, const char* fmt, ...) = 0; // slot 6 (+0x30)
    virtual void v07() = 0;                                      // slot 7 (+0x38)
    virtual bool PlayerFallingDamage() = 0;                      // slot 8 (+0x40) public SDK name; called by CGameMovement::CheckFalling client.dll:0x85f2d7
    virtual void PlayerSetAnimation(int playerAnim) = 0;         // slot 9 (+0x48) public SDK name; PLAYER_WALK at 0x85f308, PLAYER_JUMP at 0x85b4c4
    virtual bool IsWorldEntity(const CBaseHandle& handle) = 0;   // slot 10 (+0x50) public SDK name; called by CGameMovement::CheckStuck client.dll:0x85d825

    // public SDK imovehelper.h: the singleton and its accessors
    static IMoveHelper* GetSingleton() { return sm_pSingleton; }

protected:
    static void SetSingleton(IMoveHelper* pMoveHelper) { sm_pSingleton = pMoveHelper; }
    virtual ~IMoveHelper() {}                                    // slot 11 (+0x58)

private:
    static IMoveHelper* sm_pSingleton; // src: client.dll:0x118ea80
};
static_assert(sizeof(IMoveHelper) == 0x08, "IMoveHelper size");

#define IMPLEMENT_MOVEHELPER() IMoveHelper* IMoveHelper::sm_pSingleton = nullptr

inline IMoveHelper* MoveHelper() { return IMoveHelper::GetSingleton(); }

class CMoveHelperClient : public IMoveHelper {
public:
    virtual const char* GetName(CBaseHandle handle) const override { return nullptr; }
    virtual void SetHost(void* pHost) override {}
    virtual void ResetTouchList() override {}
    virtual bool AddToTouched(const void* tr, const void* vel) override { return false; }
    virtual void SetGroundNormal(const Vector& vecNormal) override; // src: client.dll:0x866ff0
    virtual void v05() override {}
    virtual void Con_NPrintf(int idx, const char* fmt, ...) override; // src: client.dll:0x867290
    virtual void v07() override {}
    virtual bool PlayerFallingDamage() override { return true; }
    virtual void PlayerSetAnimation(int playerAnim) override {}
    virtual bool IsWorldEntity(const CBaseHandle& handle) override;
    virtual ~CMoveHelperClient() override;                       // slot 11 (+0x58) src: client.dll:0x866be0 (scalar deleting destructor)

    CUtlVector<void*> m_TouchList;         // +0x08..+0x20
    void* m_pHostPlayer;                   // +0x20
    float m_vecAbsVelocity[3];             // +0x28..+0x34
    int32_t m_nSurfaceFlags;               // +0x34
    uint64_t m_nExtraState;                // +0x38
};
static_assert(offsetof(CMoveHelperClient, m_TouchList) == 0x08, "CMoveHelperClient::m_TouchList");
static_assert(offsetof(CMoveHelperClient, m_vecAbsVelocity) == 0x28, "CMoveHelperClient::m_vecAbsVelocity");
static_assert(sizeof(CMoveHelperClient) == 0x40, "CMoveHelperClient size");
