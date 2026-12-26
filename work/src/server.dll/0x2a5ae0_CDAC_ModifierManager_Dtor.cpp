// src: RTTI (`.?AVCDAC_ModifierManager@@`) - CDAC_ModifierManager destructor freeing modifiers, unregistering from global list, and destroying sub-container at +0x28 (5 chunks, 347 B)
//   server.dll @ 0x2a5ae0 (12B) + 0x2a5aec (25B) + 0x2a5b05 (51B) + 0x2a5b38 (174B) + 0x2a5be6 (85B)
#include "source2/tier1/utlvector.h"

class IModifier {
public:
    virtual void Slot0() = 0;
    virtual ~IModifier() = 0; // +0x08
};

struct ModifierSub_t {
    uint8_t m_state[0x118];
    ~ModifierSub_t();
};

class CDAC_ModifierManager;

struct ModifierSystem_t {
    uint64_t m_u00[3];
    CUtlVector<CDAC_ModifierManager*> m_vecManagers; // +0x18
};

extern ModifierSystem_t* g_pModifierSystem;

class CDAC_ModifierManager {
public:
    virtual ~CDAC_ModifierManager();

    uint64_t m_u08;                     // +0x08
    CUtlVector<IModifier*> m_vecMods;   // +0x10
    ModifierSub_t m_sub;                // +0x28
};

CDAC_ModifierManager::~CDAC_ModifierManager() {
    m_vecMods.PurgeAndDeleteElements();
    g_pModifierSystem->m_vecManagers.FindAndRemove(this);
}

static_assert(sizeof(CDAC_ModifierManager) == 0x140, "CDAC_ModifierManager size");
static_assert(offsetof(CDAC_ModifierManager, m_vecMods) == 0x10, "m_vecMods offset");
static_assert(offsetof(CDAC_ModifierManager, m_sub) == 0x28, "m_sub offset");
