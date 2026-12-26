// src: RTTI CSaveRestoreDataMgr (vtable host.dll:0x33e990), ISaveRestoreDataMgr (0x33ea08)
//   CSaveRestoreDataMgr scalar deleting destructor   host.dll:0x1ed950 (157 B, slot 11, compiler generated)
//   atexit destructor of the global object           host.dll:0x2cc080 (137 B, object 0x39a910)
// Recipe: area engine (scalar deleting destructor), area tier1 (.text$yd atexit destructor).

#include "../../include/source2/appframework/tier_app_systems.h"

class CSaveRestoreData;

class ISaveRestoreDataMgr : public IAppSystem {
public:
    virtual ~ISaveRestoreDataMgr() {}                                   // slot 11, host.dll:0x1ed900
    virtual void SetSaveRestoreData(CSaveRestoreData* pSaveRestoreData) = 0; // slot 12, guess: name (0x1ed930 stores +0x28)
    virtual CSaveRestoreData* GetSaveRestoreData() = 0;                 // slot 13, guess: name (0x1ed940 returns +0x28)
};

class CSaveRestoreDataMgr : public CTier3AppSystem<ISaveRestoreDataMgr> {
public:
    virtual void SetSaveRestoreData(CSaveRestoreData* pSaveRestoreData);
    virtual CSaveRestoreData* GetSaveRestoreData();

private:
    CSaveRestoreData* m_pSaveRestoreData = nullptr; // +0x28, guess: name and type
};
static_assert(sizeof(CSaveRestoreDataMgr) == 0x30, "CSaveRestoreDataMgr size (scalar deleting destructor 0x1ed950)");

void CSaveRestoreDataMgr::SetSaveRestoreData(CSaveRestoreData* pSaveRestoreData) {
    m_pSaveRestoreData = pSaveRestoreData;
}

CSaveRestoreData* CSaveRestoreDataMgr::GetSaveRestoreData() {
    return m_pSaveRestoreData;
}

static CSaveRestoreDataMgr g_SaveRestoreDataMgr; // guess: name
