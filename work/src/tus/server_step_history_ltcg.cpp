// src: caller 0x7deba0 (the step simulation think); RTTI CUtlLinkedList<StepSimulationStep> (AllocInternal, 0x7e41c0)
#include "source2/server_entities.h"
#include "source2/server_step_simulation.h"
#include "source2/tier0_memalloc.h" // the global operator new of the game modules
#include "source2/tier1/callqueue.h"

// server.dll:0x79b40 (308 B), its construction: a second shipped caller of the LeafCodeInfo_t constructor (0x9bb70), with another file
// name. When all calls in a link pass the same name, the linker drops that argument, and AllocInternal differs.
CCallQueue g_ServerCallQueue; // src: server.dll:0x1288af0 guess: name

// Adds a step at the end; a step with the same tick is overwritten.
// server.dll:0x7df050 (424 B). The object build passes a second argument to AllocInternal, which 0x7e41c0 does not read; the
// shipped code and the link do not pass it.
void StepSimulationData::AddToHistory(const StepSimulationStep& step)
{
    for (unsigned short i = m_History.Tail(); i != m_History.InvalidIndex(); i = m_History.Previous(i)) {
        if (m_History[i].m_nTick < step.m_nTick)
            break;
        if (m_History[i].m_nTick == step.m_nTick) {
            m_History[i] = step;
            return;
        }
    }
    m_History.AddToTail(step);
}
