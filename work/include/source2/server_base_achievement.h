#pragma once
// src: RTTI (.?AVCBaseAchievement@@, .?AVIAchievement@@, .?AVCGameEventListener@@ in server.dll, COL off=0x0 & off=0x10);
//      schema (work/schemas/server.dll.json: CBaseAchievement 0xc0 [28 fields], base CGameEventListener 0x10 + IAchievement 0x08);
//      imp (tier0.dll!V_stricmp_fast);
//      reads gameeventlistener.h read-only.
// Standalone Source 2 server CBaseAchievement header.

#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "gameeventlistener.h"

extern "C" __declspec(dllimport) int V_stricmp_fast(const char* s1, const char* s2);

class IAchievementInterface {
public:
    virtual int32_t GetAchievementID() const; // slot 0 (+0x00)
    virtual const char* GetName() const;      // slot 1 (+0x08)
    virtual int32_t GetFlags() const;         // slot 2 (+0x10)
    virtual int32_t GetGoal() const;          // slot 3 (+0x18)
    virtual int32_t GetCount() const;         // slot 4 (+0x20)
    virtual bool IsAchieved() const;          // slot 5 (+0x28)
    // src: server.dll secondary vftable 0xc8ca98, this = CBaseAchievement + 0x10.
    // Names from SDK 2013 and hl2sdk-dota-2023 public/iachievementmgr.h,
    // with slot order from this build. Slot 6 is a guess (0x951f0 returns true).
    virtual bool IsEnabled() const;             // slot 6
    virtual int32_t GetPointValue() const;      // slot 7, 0x951d0
    virtual bool ShouldSaveWithGame() const;    // slot 8, 0x95b50 tests ACH_SAVE_WITH_GAME
    virtual bool ShouldHideUntilAchieved() const; // slot 9, 0x951e0
    virtual bool ShouldShowOnHUD() const;       // slot 10, 0x95240
    virtual void SetShowOnHUD(bool bShow);      // slot 11, 0x95750
    virtual const char* GetIconPath() const;    // slot 12, 0x95270 returns null
    virtual int32_t GetDisplayOrder() const;    // slot 13, 0x95280
};
static_assert(sizeof(IAchievementInterface) == 0x08, "IAchievementInterface size");

class IAchievementMgrView {
public:
    virtual void Am0();  virtual void Am1();  virtual void Am2();  virtual void Am3();
    virtual void Am4();  virtual void Am5();
    virtual void AwardAchievement(int iAchievementID, int nUserSlot); // slot 6 (+0x30) SDK name
    virtual void Am7();
    virtual void Am8();  virtual void Am9();  virtual void Am10(); virtual void Am11();
    virtual void SetDirty(bool bDirty, int nUserSlot); // slot 12 (+0x60) SDK name
    virtual bool CheckAchievementsEnabled();  // slot 13 (+0x68)
    virtual const char* GetMapName();         // slot 14 (+0x70)
    virtual void Am15();
    virtual void StoreProgressInSteam(class CBaseAchievement* pAchievement); // slot 16 (+0x80) guess: name; called after a component when m_bStoreProgressInSteam is set
};

class IAchievementGameRules {
public:
    virtual void Gr0();  virtual void Gr1();  virtual void Gr2();  virtual void Gr3();
    virtual void Gr4();  virtual void Gr5();  virtual void Gr6();  virtual void Gr7();
    virtual void Gr8();  virtual void Gr9();  virtual void Gr10(); virtual void Gr11();
    virtual void Gr12(); virtual void Gr13(); virtual void Gr14(); virtual void Gr15();
    virtual void Gr16(); virtual void Gr17(); virtual void Gr18(); virtual void Gr19();
    virtual void Gr20(); virtual void Gr21(); virtual void Gr22(); virtual void Gr23();
    virtual void Gr24(); virtual void Gr25(); virtual void Gr26(); virtual void Gr27();
    virtual void Gr28(); virtual void Gr29(); virtual void Gr30(); virtual void Gr31();
    virtual void Gr32(); virtual void Gr33(); virtual void Gr34(); virtual void Gr35();
    virtual void Gr36(); virtual void Gr37(); virtual void Gr38(); virtual void Gr39();
    virtual void Gr40(); virtual void Gr41(); virtual void Gr42(); virtual void Gr43();
    virtual bool AllowAchievement(int32_t nAchievementID); // slot 44 (+0x160)
};

extern IAchievementGameRules* g_pAchievementGameRules; // src: server.dll:0x12b5fc0

// ---- CBaseAchievement (schema server.dll.json: sizeof 0xc0, 28 fields) ----
class CBaseEntity;
class CBaseAchievement
    : public CGameEventListener
    , public IAchievementInterface {
public:
    void FireGameEvent(IGameEvent* event) override;        // slot 1 (0x95350, 177 B)
    virtual void AchSlot2();  virtual void AchSlot3();  virtual void AchSlot4();
    virtual void Event_EntityKilled(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event); // slot 5 (+0x28) SDK name
    virtual void Event_EntityHurt(CBaseEntity* pVictim, CBaseEntity* pAttacker, CBaseEntity* pInflictor, IGameEvent* event);   // slot 6 (+0x30) guess: name
    virtual bool ShouldShowProgressNotification();         // slot 7 (+0x38) SDK name
    virtual void AchSlot8();
    virtual void PreRestoreSavedGame();                    // slot 9 (+0x48) SDK name
    virtual void PostRestoreSavedGame();                   // slot 10 (0x95ab0, 159 B) SDK name
    virtual bool IsActive();                               // slot 11 (0x95b90, 101 B)
    virtual void AwardAchievement(int32_t nUserSlot);      // slot 12 (+0x60) SDK name
    virtual void OnMapEvent(const char* pszEventName);     // slot 13 (0x95820, 66 B)
    virtual void AchSlot14();
    virtual void OnSteamUserStatsStored();                 // slot 15 (+0x78) SDK name
    virtual void AchSlot16();
    virtual void AchSlot17(); virtual void AchSlot18(); virtual void AchSlot19();
    virtual void AchSlot20(); virtual void AchSlot21();
    virtual bool LocalPlayerCanEarn();                     // slot 22 (0x95c50, 92 B)
    virtual void FireGameEvent_Internal(IGameEvent* event); // slot 23 (+0xb8) SDK name
    virtual void IncrementCount();                         // slot 24 (+0xc0)

    void EnsureComponentBitSetAndEvaluate(int iBitNumber); // 0x95870, 540 B SDK name
    void EvaluateNewAchievement();                         // SDK name; in server_achievement_steam.h
    // src: public Source SDK 2013 baseachievement.h; ACH_HAS_COMPONENTS
    bool HasComponents() const { return (m_iFlags & 0x0020) > 0; }
    void SetComponentBits(uint64_t iComponentBits);        // expanded in 0x95870, SDK name
    void ShowProgressNotification();                       // expanded in 0x95870, SDK name

    const char* m_pszName;                     // +0x18
    int32_t m_iAchievementID;                  // +0x20
    int32_t m_iFlags;                          // +0x24
    int32_t m_iGoal;                           // +0x28
    int32_t m_iProgressMsgIncrement;           // +0x2c
    int32_t m_iProgressMsgMinimum;             // +0x30
    int32_t m_iPointValue;                     // +0x34
    bool m_bHideUntilAchieved;                 // +0x38
    bool m_bStoreProgressInSteam;              // +0x39
    const char* m_pInflictorClassNameFilter;   // +0x40
    const char* m_pInflictorEntityNameFilter;  // +0x48
    const char* m_pVictimClassNameFilter;      // +0x50
    const char* m_pAttackerClassNameFilter;    // +0x58
    const char* m_pMapNameFilter;              // +0x60
    const char* m_pGameDirFilter;              // +0x68
    const char** m_pszComponentNames;          // +0x70
    const char** m_pszComponentDisplayNames;   // +0x78
    int32_t m_iNumComponents;                  // +0x80
    const char* m_pszComponentPrefix;          // +0x88
    int32_t m_iComponentPrefixLen;             // +0x90
    bool m_bAchieved;                          // +0x94
    int32_t m_iCount;                          // +0x98
    int32_t m_iProgressShown;                  // +0x9c
    uint64_t m_iComponentBits;                 // +0xa0
    IAchievementMgrView* m_pAchievementMgr;    // +0xa8
    int32_t m_nUserSlot;                       // +0xb0
    int32_t m_iDisplayOrder;                   // +0xb4
    uint32_t m_bShowOnHUD;                     // +0xb8
    int32_t m_iAssetAwardID;                   // +0xbc
};
static_assert(offsetof(CBaseAchievement, m_pszName) == 0x18, "CBaseAchievement::m_pszName");
static_assert(offsetof(CBaseAchievement, m_pMapNameFilter) == 0x60, "CBaseAchievement::m_pMapNameFilter");
static_assert(offsetof(CBaseAchievement, m_iCount) == 0x98, "CBaseAchievement::m_iCount");
static_assert(offsetof(CBaseAchievement, m_pAchievementMgr) == 0xa8, "CBaseAchievement::m_pAchievementMgr");
static_assert(offsetof(CBaseAchievement, m_iAssetAwardID) == 0xbc, "CBaseAchievement::m_iAssetAwardID");
static_assert(sizeof(CBaseAchievement) == 0xc0, "CBaseAchievement size");
