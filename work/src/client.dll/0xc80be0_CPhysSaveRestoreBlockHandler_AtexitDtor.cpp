// Atexit destructor of the static CPhysSaveRestoreBlockHandler (client.dll:0x10beec0; class name: RTTI of the vtable 0xe921c8 the object
// holds in .data). It destroys the map at +0x28, then the vector at +0x08; there is no virtual destructor (no vtable store).
// Recipe: game area, 14.29.30148 valve /Ob3 /fp:fast (/d2OptimizeMagicStatics- omitted: .text$yd is outside link_domains).
#include <stddef.h>
#include "../../include/source2/tier1/utlorderedmap.h"
#include "../../include/source2/tier1/utlvector.h"

// src: public SDK physics_saverestore.cpp (queued restores and a model map)
class CPhysSaveRestoreBlockHandler {
public:
    virtual const char* GetBlockName(); // public SDK ISaveRestoreBlockHandler, first slot

    CUtlVector<void*> m_QueuedRestores;                  // +0x08 element type guess
    void* m_pfnReserved;                                 // +0x20 holds a code address (guess: name)
    CUtlOrderedMap<const char*, void*> m_PhysObjectModels; // +0x28 less function 0x25a730; 0x18-byte nodes
};
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_QueuedRestores) == 0x08, "m_QueuedRestores");
static_assert(offsetof(CPhysSaveRestoreBlockHandler, m_PhysObjectModels) == 0x28, "m_PhysObjectModels");

CPhysSaveRestoreBlockHandler g_PhysSaveRestoreBlockHandler; // src: client.dll:0x10beec0, destructor client.dll:0xc80be0
