// src: RTTI CStepSimulationManager : IStepSimulationManager. Built like CSimThinkManager (public SDK simthinkmanager): an
//      entity index -> list slot table filled with 0xffff, plus a list. Objects server.dll:0x11f42a0, client.dll:0x10abd48.
//   atexit destructor     server.dll:0xc3de80, client.dll:0xc73c10 (233 B, .text$yd)
//   dynamic initialiser   server.dll:0x57e70, client.dll:0x28750 (288 B; not matched: ours calls the constructor out of line)

#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/entity_common.h"
#include "../../include/source2/tier1/utlvector.h"

// The three slots of the shipped vtables (server.dll:0xe359e8, client.dll:0xd78b40) are only sketched: parameters left out.
class IStepSimulationManager {
public:
    virtual void BuildEntityList() = 0; // server.dll:0x40d1c0
    virtual void EntityChanged() = 0;   // server.dll:0x40d010, guess: name
    virtual void ListCopy() = 0;        // server.dll:0x4037c0, guess: name
};

const int NUM_ENT_ENTRIES = 0x8000;

class CStepSimulationManager : public IStepSimulationManager {
public:
    CStepSimulationManager() {
        m_entinfoIndex.SetCount(NUM_ENT_ENTRIES);
        Clear();
    }

    void Clear() {
        m_StepSimulationList.Purge();
        for (int i = 0; i < m_entinfoIndex.Count(); i++)
            m_entinfoIndex[i] = 0xFFFF;
    }

    void BuildEntityList() override;
    void EntityChanged() override;
    void ListCopy() override;

private:
    CUtlVector<unsigned short> m_entinfoIndex;     // +0x08
    CUtlVector<CEntityIndex> m_StepSimulationList; // +0x20 guess: name; server.dll:0x40d18a stores -1 into a new 4-byte entry
};
static_assert(sizeof(CStepSimulationManager) == 0x38, "CStepSimulationManager size");

static CStepSimulationManager g_StepSimulationManager; // guess: name
