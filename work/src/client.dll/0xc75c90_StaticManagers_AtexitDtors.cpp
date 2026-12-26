// Atexit destructors (`dynamic atexit destructor`, .text$yd) of the static manager objects of client.dll that own one or two
// CUtlVector members. Class names: RTTI of the vtable each static object holds in .data; base = the vtable left behind by
// the destructor. Member offsets: the vector fields the destructor resets. Object names and element types are guesses
// (the element type of a trivially destructible element does not change the code).
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/entity_common.h"
#include "../../include/source2/tier1/utlvector.h"

// src: RTTI .?AVC_DACWorldParticleManager@@ (vtable client.dll:0xe27de0)
class C_DACWorldParticleManager : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 guess: name
    CUtlVector<void*> m_vecParticles; // +0x18 guess: name
};
static_assert(offsetof(C_DACWorldParticleManager, m_vecParticles) == 0x18, "C_DACWorldParticleManager::m_vecParticles");
static C_DACWorldParticleManager s_DACWorldParticleManager; // src: client.dll:0x10ae898, destructor 0xc75c90 (name guess)

// src: RTTI .?AVCSoundControllerImp@@ (vtable client.dll:0xe9d5e0)
class CSoundControllerImp : public CAutoGameSystem {
public:
    void* m_pState; // +0x10 guess: name
    CUtlVector<void*> m_CommandList; // +0x18 guess: name
    CUtlVector<void*> m_ActiveList; // +0x30 guess: name
};
static_assert(offsetof(CSoundControllerImp, m_CommandList) == 0x18, "CSoundControllerImp::m_CommandList");
static_assert(offsetof(CSoundControllerImp, m_ActiveList) == 0x30, "CSoundControllerImp::m_ActiveList");
static CSoundControllerImp s_SoundController; // src: client.dll:0x10bf8c8, destructor 0xc81ff0 (name guess)
