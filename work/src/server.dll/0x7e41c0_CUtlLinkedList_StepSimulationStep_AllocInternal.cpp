// src: RTTI CUtlLinkedList<StepSimulationStep,unsigned short,0,unsigned short,CUtlMemory<UtlLinkedListElem_t<StepSimulationStep,unsigned short>,unsigned short> >::AllocInternal
// server.dll 0x7e41c0 (chained; head 110 B + chunks, 0x7e42cc tail 384 B total). MATCHED on --toolset 14.29.30037, no extra flags.
// Instantiated from the shared tier1 header set (include/source2/tier1/utllinkedlist.h -> utlmemory.h); no per-instance code.
#include "../../include/source2/tier1/utllinkedlist.h"

// guess: StepSimulationStep layout unknown beyond sizeof == 36; plain 32-bit words stand in until the schema is read.
struct StepSimulationStep { uint32_t unk00[9]; };

template unsigned short CUtlLinkedList<StepSimulationStep, unsigned short>::AllocInternal(bool);
