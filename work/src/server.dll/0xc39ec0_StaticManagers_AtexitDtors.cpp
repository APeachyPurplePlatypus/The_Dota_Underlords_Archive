// Atexit destructors (`dynamic atexit destructor`, .text$yd) of the static manager objects of server.dll that own one or two
// CUtlVector members. Class names: RTTI of the vtable each static object holds in .data; base = the vtable left behind by
// the destructor. Member offsets: the vector fields the destructor resets. Object names and element types are guesses
// (the element type of a trivially destructible element does not change the code).
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/entity_common.h"
#include "../../include/source2/sim_think_manager.h"
#include "../../include/source2/tier1/utlvector.h"

// src: RTTI .?AVCDAC_AttackRecordManager@@ (vtable server.dll:0xd20b60)
class CDAC_AttackRecordManager : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 guess: name
    CUtlVector<void*> m_AttackRecords; // +0x18 guess: name
};
static_assert(offsetof(CDAC_AttackRecordManager, m_AttackRecords) == 0x18, "CDAC_AttackRecordManager::m_AttackRecords");
static CDAC_AttackRecordManager s_DACAttackRecordManager; // src: server.dll:0x11ef1c0, destructor 0xc39ec0 (name guess)

// src: RTTI .?AVCDAC_ProjectileManager@@ (vtable server.dll:0xdf77a0)
class CDAC_ProjectileManager : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 guess: name
    CUtlVector<void*> m_vecProjectiles; // +0x18 guess: name
    CUtlVector<void*> m_vecPending; // +0x30 guess: name
};
static_assert(offsetof(CDAC_ProjectileManager, m_vecProjectiles) == 0x18, "CDAC_ProjectileManager::m_vecProjectiles");
static_assert(offsetof(CDAC_ProjectileManager, m_vecPending) == 0x30, "CDAC_ProjectileManager::m_vecPending");
static CDAC_ProjectileManager s_DACProjectileManager; // src: server.dll:0x11f0cd0, destructor 0xc3be10 (name guess)

// src: RTTI .?AVCSoundControllerImp@@ (vtable server.dll:0xf7c1f8)
class CSoundControllerImp : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 guess: name
    CUtlVector<void*> m_CommandList; // +0x18 guess: name
    CUtlVector<void*> m_ActiveList; // +0x30 guess: name
};
static_assert(offsetof(CSoundControllerImp, m_CommandList) == 0x18, "CSoundControllerImp::m_CommandList");
static_assert(offsetof(CSoundControllerImp, m_ActiveList) == 0x30, "CSoundControllerImp::m_ActiveList");
static CSoundControllerImp s_SoundController; // src: server.dll:0x11fa6a8, destructor 0xc455c0 (name guess)

static CSimThinkManager s_SimThinkManager; // src: server.dll:0x11f4118, destructor 0xc3dd60 (name guess)
